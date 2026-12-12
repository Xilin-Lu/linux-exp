/**
 * @file menu.h
 * @brief 命令行交互菜单展示、用户输入解析与功能分发模块接口声明
 *
 * 本模块充当系统的“交互调度层”，向上为 main.c 提供简洁的菜单渲染、
 * 输入读取与选项处理接口，向下协同 sysinfo 模块采集系统状态、调用
 * logger 模块持久化交互日志，实现界面控制与具体业务逻辑的解耦。
 */

#ifndef MENU_H
#define MENU_H

#include <stddef.h> /* 提供 size_t 无符号长度类型定义 */

/**
 * @brief 向标准输出打印符合实验格式要求的命令行交互主菜单
 *
 * 依次展示标题栏“C 交互菜单”及选项 A~F 的功能说明与上下分隔线。
 */
void print_menu(void);

/**
 * @brief 从标准输入读取一行用户选择，并完成空白裁剪与大小写标准化
 *
 * 使用 fgets() 整行读取，避免 scanf() 残留换行符的问题：
 *   - 去除首尾所有空白字符后，将清洗后的原始输入存入 raw_buf；
 *   - 若有效长度恰好为 1 个字符，则将其转换为大写字母写入 *normalized_choice；
 *   - 若为空行或多字符输入，则将 *normalized_choice 置为 '?' 交由上层按无效选项处理。
 *
 * @param raw_buf           存放去空白后原始输入的缓冲区
 * @param buf_size          raw_buf 缓冲区总容量（字节数）
 * @param normalized_choice 输出参数，存放标准化后的单字符选项（如 'A'~'F' 或 '?'）
 * @return int              成功读取一行返回 1；遇到文件结束符（EOF / Ctrl+D）或读取错误返回 0
 */
int read_user_input(char *raw_buf, size_t buf_size, char *normalized_choice);

/**
 * @brief 根据标准化后的菜单选项调度对应查询功能、打印结果并记录日志
 *
 * 通过 switch-case 分发 A~F 及默认非法选项：
 *   - A~E 调用 sysinfo 模块对应查询函数将结果写入统一缓冲区；
 *   - F 写入告别信息并将 *running 置为 0，通知主循环正常结束；
 *   - 其他输入生成友好的错误提示信息；
 * 最终将缓冲区内容输出到屏幕，并原样传递给 log_interaction() 写入 log.txt。
 *
 * @param raw_input 用户清洗后的原始输入文本（用于错误提示和日志记录）
 * @param choice    经 read_user_input() 标准化后的单字符选项
 * @param running   指向主循环运行标志位的指针；当用户选择 'F' 时将其置为 0
 * @return int      返回底层 log_interaction() 的执行结果（0 表示日志写入成功，-1 表示失败）
 */
int handle_menu_choice(const char *raw_input, char choice, int *running);

#endif /* MENU_H */
