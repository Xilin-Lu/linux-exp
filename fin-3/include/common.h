/**
 * @file common.h
 * @brief 项目全局公共配置与常量定义头文件
 *
 * 本文件集中声明命令行交互菜单系统各模块共用的宏常量，包括：
 *   - 交互日志文件的默认输出路径
 *   - 系统信息查询结果的统一缓冲区容量
 *   - 用户单行输入读取缓冲区容量
 * 通过集中管理公共常量，避免在多个源文件中出现硬编码魔法数字，
 * 便于统一调整缓冲规模与日志文件名。
 */

#ifndef COMMON_H
#define COMMON_H

/**
 * @def LOG_FILE_PATH
 * @brief 交互日志文件路径
 *
 * 每次用户执行菜单选项（包含合法选项 A-F 与非法输入）后，
 * 日志模块都会将执行时间、用户输入与完整显示信息追加写入该文件。
 */
#define LOG_FILE_PATH "log.txt"

/**
 * @def INFO_BUF_SIZE
 * @brief 系统信息查询结果缓冲区大小（单位：字节，16 KiB）
 *
 * 用于承载单次菜单查询（如 lscpu、ps、lsmem/free、lsblk/df、uname 等）
 * 汇总后的完整输出文本，保证终端打印内容与写入 log.txt 的内容完全一致。
 */
#define INFO_BUF_SIZE 16384

/**
 * @def INPUT_BUF_SIZE
 * @brief 用户标准输入行缓冲区大小（单位：字节）
 *
 * 配合 fgets() 整行读取用户输入，足够容纳正常选项字符以及多余空白或误输入文本，
 * 防止残留换行符干扰下一轮交互。
 */
#define INPUT_BUF_SIZE 128

#endif /* COMMON_H */
