/**
 * @file cmd_util.c
 * @brief 底层文本安全拼接、外部命令输出捕获与单行内核文件读取工具实现
 *
 * 本模块为上层 sysinfo 模块提供三项基础能力：
 *   1. append_text()        : 基于 vsnprintf() 的定长缓冲区防溢出格式化拼接；
 *   2. run_command_append() : 基于 popen()/fgets()/pclose() 的命令标准输出捕获；
 *   3. read_first_line()    : 基于 fopen()/fgets() 的轻量化单行文件读取与去空白。
 */

#define _POSIX_C_SOURCE 200809L /* 启用 POSIX.1-2008 标准，确保 popen() 与 pclose() 声明可见 */

#include "cmd_util.h" /* 本模块对外暴露的工具函数声明 */

#include <stdarg.h>   /* 引入 va_list、va_start、va_end 支持可变参数格式化 */
#include <stdio.h>    /* 引入 vsnprintf、popen、pclose、fopen、fgets、fclose */
#include <string.h>   /* 引入 strlen 计算缓冲区当前已用字节数 */

/**
 * @brief 向定长字符串缓冲区末尾安全地追加格式化文本
 *
 * 实现原理：先用 strlen(buf) 定位当前字符串结束符 '\0' 的偏移量 used，
 * 再将剩余可用空间 (buf_size - used) 传给 vsnprintf()，确保无论格式化结果多长
 * 都不会越界写入，且目标缓冲区始终以 '\0' 正确终止。
 *
 * @param buf      目标字符串缓冲区（调用前需保证内容合法且以 '\0' 结尾）
 * @param buf_size 目标缓冲区总容量（字节数）
 * @param fmt      printf 风格的格式控制字符串
 * @param ...      对应格式占位符的可变参数
 * @return int     追加成功返回 0；参数无效、缓冲区已无剩余空间或格式化出错返回 -1
 */
int append_text(char *buf, size_t buf_size, const char *fmt, ...) {
    /* 参数合法性检查 */
    if (buf == NULL || buf_size == 0 || fmt == NULL) {
        return -1;
    }

    /* 检查缓冲区是否已满（至少需要保留 1 字节存放结束符 '\0'） */
    size_t used = strlen(buf);
    if (used >= buf_size - 1) {
        return -1;
    }

    /* 使用可变参数列表向 buf + used 位置安全格式化写入 */
    va_list args;
    va_start(args, fmt);
    int written = vsnprintf(buf + used, buf_size - used, fmt, args);
    va_end(args);

    /* vsnprintf 返回负值表示编码或格式化错误 */
    if (written < 0) {
        return -1;
    }
    return 0;
}

/**
 * @brief 通过只读管道执行 Linux Shell 命令，并将其标准输出逐行追加至缓冲区
 *
 * 相比 system() 直接输出到终端，使用 popen(cmd, "r") 可以将外部命令（如 lscpu、
 * ps、free、lsblk、df 等）的输出捕获到内存缓冲区，从而供终端显示与 log.txt 写入共享。
 *
 * @param cmd      待执行的 Shell 命令字符串
 * @param buf      接收输出文本的目标缓冲区
 * @param buf_size 目标缓冲区总容量（字节数）
 * @return int     命令管道正常完成返回 0；参数无效、popen 失败或 pclose 异常返回 -1
 */
int run_command_append(const char *cmd, char *buf, size_t buf_size) {
    if (cmd == NULL || buf == NULL || buf_size == 0) {
        return -1;
    }

    /* 启动子 Shell 执行命令并建立读取其标准输出的管道 */
    FILE *fp = popen(cmd, "r");
    if (fp == NULL) {
        append_text(buf, buf_size, "[错误] 无法执行命令: %s\n", cmd);
        return -1;
    }

    /* 按行循环读取命令输出并安全拼接到目标缓冲区；若缓冲区写满则提前跳出循环 */
    char line[512];
    while (fgets(line, sizeof(line), fp) != NULL) {
        if (append_text(buf, buf_size, "%s", line) != 0) {
            break;
        }
    }

    /* 关闭管道并回收子进程退出状态，避免产生僵尸进程 */
    int status = pclose(fp);
    return (status == -1) ? -1 : 0;
}

/**
 * @brief 读取指定文本文件的第一行内容，并裁剪末尾换行符、回车符及尾随空格
 *
 * 主要用于读取 Linux /proc 与 /sys 内核虚拟文件（例如 /proc/version、
 * /sys/block/<dev>/device/model），这类文件末尾常带有 '\n' 或补齐空格。
 *
 * @param path     待读取的文件路径
 * @param out      存放读取结果的缓冲区
 * @param out_size 输出缓冲区总容量（字节数）
 * @return int     成功读取到非空文本返回 0；打开失败、读到空行或参数非法返回 -1
 */
int read_first_line(const char *path, char *out, size_t out_size) {
    if (path == NULL || out == NULL || out_size == 0) {
        return -1;
    }

    /* 以只读文本模式打开目标文件 */
    FILE *fp = fopen(path, "r");
    if (fp == NULL) {
        return -1;
    }

    /* 仅读取文件的第一行内容，读取完毕后立即关闭文件释放句柄 */
    if (fgets(out, (int)out_size, fp) == NULL) {
        fclose(fp);
        return -1;
    }
    fclose(fp);

    /* 去除字符串末尾的 '\n'、'\r' 以及 sysfs 型号字段常见的尾随空格 */
    size_t len = strlen(out);
    while (len > 0 && (out[len - 1] == '\n' || out[len - 1] == '\r' || out[len - 1] == ' ')) {
        out[--len] = '\0';
    }

    /* 仅当裁剪后仍包含有效内容时返回成功（0），否则返回 -1 */
    return (len > 0) ? 0 : -1;
}
