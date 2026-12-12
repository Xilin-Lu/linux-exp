/**
 * @file logger.h
 * @brief 交互日志记录模块接口声明
 *
 * 本模块负责将每一次菜单交互的详细信息（包括精确到秒的本地执行时间、
 * 用户原始输入选项、对应的功能中文名称以及终端实际展示的完整输出内容）
 * 以统一格式追加写入 LOG_FILE_PATH（即 log.txt）中，满足实验可追溯要求。
 */

#ifndef LOGGER_H
#define LOGGER_H

/**
 * @brief 将单次菜单交互记录追加写入日志文件 log.txt
 *
 * 写入格式包含上下分隔线、本地时间戳（YYYY-MM-DD HH:MM:SS）、用户输入选项与
 * 功能说明，以及完整的显示文本。即使传入指针为 NULL 或空字符串，内部也会做
 * 安全兜底替换，不会引发空指针解引用。
 *
 * @param raw_input      用户输入的原始字符串（已去除首尾空白；若为空则记为 "<空输入>"）
 * @param action_name    与该选项对应的功能描述名称（如 "查看CPU硬件信息"、"无效选项"）
 * @param display_output 本次操作输出到终端的完整信息字符串
 * @return int           日志写入并关闭成功返回 0；无法打开日志文件时返回 -1
 */
int log_interaction(const char *raw_input, const char *action_name, const char *display_output);

#endif /* LOGGER_H */
