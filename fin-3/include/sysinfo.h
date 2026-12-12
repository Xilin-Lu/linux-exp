/**
 * @file sysinfo.h
 * @brief Linux 系统硬件与运行状态信息查询模块接口声明
 *
 * 本模块封装菜单选项 A~E 对应的五大核心信息采集函数，所有查询结果均不直接打印，
 * 而是格式化写入调用方提供的定长缓冲区 buf 中，由上层菜单模块统一输出并落盘至
 * log.txt，从而保证屏幕显示内容与日志记录内容完全一致。
 */

#ifndef SYSINFO_H
#define SYSINFO_H

#include <stddef.h> /* 提供 size_t 无符号长度类型定义 */

/**
 * @brief 选项 A：查询并采集 CPU 硬件信息
 *
 * 调用 lscpu 并过滤冗长的 Flags 与 Vulnerability 条目，获取架构、位宽、
 * 核数/线程数、型号、虚拟化类型及各级缓存等关键硬件参数。
 *
 * @param buf      用于存放查询结果的字符串缓冲区
 * @param buf_size 缓冲区总容量（字节数）
 * @return int     成功返回 0；缓冲区指针为空或容量为 0 返回 -1
 */
int query_cpu_info(char *buf, size_t buf_size);

/**
 * @brief 选项 B：查询并采集系统进程运行信息
 *
 * 统计当前系统总进程数，并按 CPU 占用率降序采集前 15 个活跃进程的
 * PID、PPID、所属用户、CPU/内存占比、运行状态及命令名称。
 *
 * @param buf      用于存放查询结果的字符串缓冲区
 * @param buf_size 缓冲区总容量（字节数）
 * @return int     成功返回 0；缓冲区指针为空或容量为 0 返回 -1
 */
int query_process_info(char *buf, size_t buf_size);

/**
 * @brief 选项 C：查询并采集内存硬件信息与内存使用信息
 *
 * 硬件层面通过 lsmem --summary 获取内存块大小与在线/离线总内存；
 * 使用层面结合 free -h 与 /proc/meminfo 关键字段展示内存和交换分区占用情况。
 *
 * @param buf      用于存放查询结果的字符串缓冲区
 * @param buf_size 缓冲区总容量（字节数）
 * @return int     成功返回 0；缓冲区指针为空或容量为 0 返回 -1
 */
int query_memory_info(char *buf, size_t buf_size);

/**
 * @brief 选项 D：查询并采集存储设备硬件信息与磁盘空间使用信息
 *
 * 硬件层面结合 lsblk 块设备拓扑与 /sys/block 设备型号/名称属性展示磁盘信息；
 * 使用层面通过 df -hT（排除 tmpfs/devtmpfs/squashfs 并按设备去重）展示真实分区容量占用。
 *
 * @param buf      用于存放查询结果的字符串缓冲区
 * @param buf_size 缓冲区总容量（字节数）
 * @return int     成功返回 0；缓冲区指针为空或容量为 0 返回 -1
 */
int query_storage_info(char *buf, size_t buf_size);

/**
 * @brief 选项 E：查询并采集操作系统与内核版本信息
 *
 * 组合 uname -a（内核与主机信息）、/etc/os-release（发行版名称与版本号）
 * 以及 /proc/version（内核编译环境与构建时间）生成完整版本摘要。
 *
 * @param buf      用于存放查询结果的字符串缓冲区
 * @param buf_size 缓冲区总容量（字节数）
 * @return int     成功返回 0；缓冲区指针为空或容量为 0 返回 -1
 */
int query_system_version(char *buf, size_t buf_size);

#endif /* SYSINFO_H */
