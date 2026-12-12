/**
 * @file logger.c
 * @brief 交互日志持久化记录模块实现
 *
 * 本模块负责满足实验要求“将用户输入选项、执行时间与显示信息写入 log.txt”：
 *   - 以追加模式（"a"）打开日志文件，保留多次运行的全部历史记录；
 *   - 使用线程安全的 POSIX 函数 localtime_r() 与 strftime() 生成精确到秒的本地时间戳；
 *   - 按结构化分隔块格式写入执行时间、用户输入、功能名及完整屏幕显示文本。
 */

#define _POSIX_C_SOURCE 200809L /* 启用 POSIX.1-2008 特性，确保 localtime_r() 函数声明可用 */

#include "logger.h" /* 本模块对外暴露的日志记录接口 */
#include "common.h" /* 引入日志文件默认路径宏 LOG_FILE_PATH ("log.txt") */

#include <stdio.h>  /* 引入 fopen、fprintf、fclose、perror 标准文件 I/O 函数 */
#include <string.h> /* 引入 strlen 用于检测输出末尾是否已带换行符 */
#include <time.h>   /* 引入 time、localtime_r、strftime、struct tm 时间处理接口 */

/**
 * @brief 将单次菜单交互的时间、选项与完整显示信息追加写入 log.txt
 *
 * 每次调用独立完成“打开 -> 格式化写入 -> 关闭”流程，保证即便程序后续意外中断，
 * 已发生的交互日志也已即时刷盘保存，不会丢失在用户态缓冲区中。
 *
 * @param raw_input      用户清洗后的原始输入字符串（为空或 NULL 时记录为 "<空输入>"）
 * @param action_name    操作对应的中文功能说明（为 NULL 时记录为 "未知操作"）
 * @param display_output 终端实际展示的完整输出内容（为 NULL 时记录为空串）
 * @return int           日志写入成功返回 0；打开日志文件失败返回 -1
 */
int log_interaction(const char *raw_input, const char *action_name, const char *display_output) {
    /* 以追加模式打开 log.txt（文件不存在时自动创建，已存在时写入到文件末尾） */
    FILE *fp = fopen(LOG_FILE_PATH, "a");
    if (fp == NULL) {
        perror("打开日志文件失败");
        return -1;
    }

    /* 获取当前 Unix 时间戳，并通过线程安全的 localtime_r() 转换为本地日历时间 */
    time_t now = time(NULL);
    struct tm tm_info;
    char time_buf[64] = "unknown"; /* 时间转换异常时的安全默认值 */
    if (localtime_r(&now, &tm_info) != NULL) {
        /* 按 "YYYY-MM-DD HH:MM:SS" 精确到秒格式化执行时间 */
        strftime(time_buf, sizeof(time_buf), "%Y-%m-%d %H:%M:%S", &tm_info);
    }

    /* 对输入参数进行空指针/空字符串兜底保护，防止 fprintf 出现未定义行为 */
    const char *input_str = (raw_input != NULL && raw_input[0] != '\0') ? raw_input : "<空输入>";
    const char *action_str = (action_name != NULL) ? action_name : "未知操作";
    const char *output_str = (display_output != NULL) ? display_output : "";

    /* 按清晰统一的块格式写入本次交互的完整记录 */
    fprintf(fp, "============================================================\n");
    fprintf(fp, "执行时间: %s\n", time_buf);
    fprintf(fp, "用户输入选项: %s (%s)\n", input_str, action_str);
    fprintf(fp, "显示信息:\n%s", output_str);

    /* 若显示内容为空或末尾不以换行符结尾，则补写一个换行符，避免底部分隔线黏连在同行 */
    size_t len = strlen(output_str);
    if (len == 0 || output_str[len - 1] != '\n') {
        fprintf(fp, "\n");
    }
    fprintf(fp, "============================================================\n\n");

    /* 及时关闭文件流，触发内核缓冲刷新并释放文件描述符 */
    fclose(fp);
    return 0;
}
