/**
 * @file cmd_util.h
 * @brief 底层命令输出捕获、安全文本拼接与内核文件读取工具接口声明
 *
 * 本模块位于项目依赖层次的最底层，不依赖其他业务模块，专门负责：
 *   1. 安全地向定长字符串缓冲区格式化追加文本，防止缓冲区溢出；
 *   2. 通过 POSIX popen() 管道执行 Linux 系统命令并捕获标准输出；
 *   3. 读取 /proc 或 /sys 等内核虚拟文件系统中的首行文本信息。
 */

#ifndef CMD_UTIL_H
#define CMD_UTIL_H

#include <stddef.h> /* 提供 size_t 无符号长度类型定义 */

/**
 * @brief 向定长字符串缓冲区末尾安全地追加格式化文本（类似 printf 语法）
 *
 * 内部先计算缓冲区当前已使用长度，再调用 vsnprintf() 将格式化结果写入剩余空间，
 * 确保写入字节数不会越界，且结果始终以 '\0' 结尾。
 *
 * @param buf      目标字符串缓冲区指针（调用前必须为合法的以 '\0' 结尾的字符串）
 * @param buf_size 目标缓冲区总容量（字节数）
 * @param fmt      printf 风格的格式化控制字符串
 * @param ...      与 fmt 对应的可变参数列表
 * @return int     成功返回 0；参数非法、缓冲区已满或格式化失败返回 -1
 */
int append_text(char *buf, size_t buf_size, const char *fmt, ...);

/**
 * @brief 执行指定的 Shell 命令，并将其标准输出逐行追加至目标缓冲区
 *
 * 通过 popen(cmd, "r") 建立只读管道，循环使用 fgets() 读取命令输出并调用
 * append_text() 拼接到 buf 中；若缓冲区写满则提前停止读取并安全关闭管道。
 * 相比直接调用 system()，该方式能够同步捕获文本，供屏幕打印与日志落盘复用。
 *
 * @param cmd      待执行的 Shell 命令字符串
 * @param buf      用于接收命令输出的目标缓冲区
 * @param buf_size 目标缓冲区总容量（字节数）
 * @return int     管道正常执行并关闭返回 0；参数非法、popen 失败或 pclose 异常返回 -1
 */
int run_command_append(const char *cmd, char *buf, size_t buf_size);

/**
 * @brief 读取指定文本文件的第一行内容，并去除末尾换行符与尾随空格
 *
 * 常用于直接读取 Linux 内核伪文件系统（如 /proc/version、/sys/block/<dev>/device/model）
 * 中的单行属性字符串，避免不必要的外部进程开销。
 *
 * @param path     待读取的文件路径
 * @param out      存放读取结果的输出缓冲区
 * @param out_size 输出缓冲区总容量（字节数）
 * @return int     成功读到非空内容返回 0；文件无法打开、为空或读取失败返回 -1
 */
int read_first_line(const char *path, char *out, size_t out_size);

#endif /* CMD_UTIL_H */
