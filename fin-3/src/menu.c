/**
 * @file menu.c
 * @brief 命令行交互菜单渲染、用户输入清洗与功能分发模块实现
 *
 * 本模块是整个程序的交互调度中枢，主要职责包括：
 *   1. 按题目规范排版输出命令行菜单；
 *   2. 安全读取整行用户输入，去除首尾空白并实现大小写不敏感匹配；
 *   3. 根据选项 A~F 调度 sysinfo 模块采集信息或结束循环，并兜底处理非法输入；
 *   4. 将同一份输出缓冲区同时展示给终端用户和写入 log.txt，确保屏显与日志严格一致。
 */

#include "menu.h"    /* 本模块对外声明的菜单接口 */
#include "common.h"  /* 引入 INFO_BUF_SIZE、INPUT_BUF_SIZE 常量 */
#include "logger.h"  /* 引入 log_interaction 日志写入接口 */
#include "sysinfo.h" /* 引入 A~E 五项系统信息查询接口 */

#include <ctype.h>   /* 引入 isspace、toupper 字符判断与大小写转换函数 */
#include <stdio.h>   /* 引入 printf、fgets、snprintf、stdin 标准 I/O 接口 */
#include <string.h>  /* 引入 strlen 字符串长度计算函数 */

/**
 * @brief 打印命令行交互主菜单
 *
 * 菜单标题与 A~F 各功能项严格按照实验题目要求的格式排版输出。
 */
void print_menu(void) {
    printf("-------------------\n");
    printf("C         交互菜单\n");
    printf("-------------------\n");
    printf("A:查看CPU硬件信息\n");
    printf("B:查看进程运行信息\n");
    printf("C:查看内存硬件信息、内存使用信息\n");
    printf("D:查看存储设备硬件信息、存储设备使用信息\n");
    printf("E:查看系统版本信息\n");
    printf("F:退出\n");
    printf("-------------------\n");
}

/**
 * @brief 整行读取用户输入，并进行首尾空白裁剪与单字符大写归一化
 *
 * 设计要点：
 *   - 使用 fgets() 而非 scanf("%c")，避免输入缓冲区中残留 '\n' 导致下一次读取被直接跳过；
 *   - 将字符强制转换为 unsigned char 后再传入 isspace()/toupper()，避免中文或负值 char
 *     在部分平台上触发未定义行为；
 *   - 仅当裁剪空白后恰好剩 1 个字符时才视为候选选项，防止 "AB" 这类多字符输入被误判为 'A'。
 *
 * @param raw_buf           输出参数，保存裁剪首尾空白后的用户原始输入字符串
 * @param buf_size          raw_buf 缓冲区总容量（字节数）
 * @param normalized_choice 输出参数，保存归一化后的单字符选项（'A'~'Z' 等，非法长度时为 '?'）
 * @return int              成功读入一行返回 1；到达 EOF 或读取异常返回 0
 */
int read_user_input(char *raw_buf, size_t buf_size, char *normalized_choice) {
    /* 临时行缓冲区，用于接收标准输入的一整行内容（包含末尾换行符） */
    char line[INPUT_BUF_SIZE];

    /* 从 stdin 读取一行；返回 NULL 表示到达文件末尾（EOF）或发生读取错误 */
    if (fgets(line, sizeof(line), stdin) == NULL) {
        return 0;
    }

    /* 跳过字符串开头的所有空白字符（空格、制表符、回车、换行等） */
    char *start = line;
    while (*start != '\0' && isspace((unsigned char)*start)) {
        start++;
    }

    /* 从末尾反向裁剪所有尾随空白字符（包括 fgets 保留的 '\n' 和 Windows 下的 '\r'） */
    size_t len = strlen(start);
    while (len > 0 && isspace((unsigned char)start[len - 1])) {
        start[--len] = '\0';
    }

    /* 安全拷贝清洗后的原始输入到调用方缓冲区，便于后续日志记录与错误提示 */
    snprintf(raw_buf, buf_size, "%s", start);

    /* 仅当有效输入为单个字符时转为大写（实现 a/A 等大小写兼容）；否则标记为非法 '?' */
    if (len == 1) {
        *normalized_choice = (char)toupper((unsigned char)start[0]);
    } else {
        *normalized_choice = '?';
    }
    return 1;
}

/**
 * @brief 分发处理用户选择的菜单项，打印查询结果并追加写入日志
 *
 * 所有选项的输出均先汇聚到局部缓冲区 output_buf 中，再统一执行一次 printf()
 * 和一次 log_interaction()，既避免了重复采集，也保证了屏幕内容与 log.txt 完全一致。
 *
 * @param raw_input 用户清洗后的原始输入字符串
 * @param choice    经 read_user_input() 标准化后的单字符选项
 * @param running   指向主循环控制标志的指针（选择 'F' 时修改为 0 以结束程序）
 * @return int      返回 log_interaction() 的状态码（0 表示成功，-1 表示写日志失败）
 */
int handle_menu_choice(const char *raw_input, char choice, int *running) {
    /* 统一结果缓冲区：用于承载本次查询或提示的全部文本内容 */
    char output_buf[INFO_BUF_SIZE];
    output_buf[0] = '\0'; /* 初始化为空字符串，供后续 append_text() 安全拼接 */

    /* 记录本次操作对应的中文功能描述，默认归类为“无效选项” */
    const char *action_name = "无效选项";

    /* 根据标准化后的大写选项字母分发至对应业务处理分支 */
    switch (choice) {
        case 'A':
            action_name = "查看CPU硬件信息";
            query_cpu_info(output_buf, sizeof(output_buf));
            break;
        case 'B':
            action_name = "查看进程运行信息";
            query_process_info(output_buf, sizeof(output_buf));
            break;
        case 'C':
            action_name = "查看内存硬件信息、内存使用信息";
            query_memory_info(output_buf, sizeof(output_buf));
            break;
        case 'D':
            action_name = "查看存储设备硬件信息、存储设备使用信息";
            query_storage_info(output_buf, sizeof(output_buf));
            break;
        case 'E':
            action_name = "查看系统版本信息";
            query_system_version(output_buf, sizeof(output_buf));
            break;
        case 'F':
            action_name = "退出";
            snprintf(output_buf, sizeof(output_buf), "已退出系统信息交互菜单，再见！\n");
            /* 安全检查指针非空后，通知 main() 中的 while 循环正常退出 */
            if (running != NULL) {
                *running = 0;
            }
            break;
        default:
            /* 兜底处理：涵盖空输入、多字符输入或非 A~F 字母等所有非法情况 */
            action_name = "无效选项";
            snprintf(
                output_buf,
                sizeof(output_buf),
                "无效的输入选项 \"%s\"，请输入 A-F 之间的选项。\n",
                (raw_input != NULL && raw_input[0] != '\0') ? raw_input : "<空输入>"
            );
            break;
    }

    /* 将完整结果打印至终端屏幕（前后各空一行增强可读性） */
    printf("\n%s\n", output_buf);

    /* 将本次输入、功能名与完整屏幕输出同步写入 log.txt */
    return log_interaction(raw_input, action_name, output_buf);
}
