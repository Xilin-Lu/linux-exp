/**
 * @file sysinfo.c
 * @brief Linux 系统硬件信息与运行状态采集模块实现
 *
 * 本模块对应交互菜单的 A~E 五大核心查询功能：
 *   - A: CPU 硬件架构、核数、型号、虚拟化与各级缓存（lscpu）
 *   - B: 系统总进程数及按 CPU 占用率降序排列的 Top 15 进程（ps）
 *   - C: 内存硬件摘要（lsmem）+ 内存使用概览（free -h）+ /proc/meminfo 关键指标
 *   - D: 存储设备拓扑与物理硬件标识（lsblk + /sys/block）+ 磁盘空间占用（df -hT）
 *   - E: 内核与主机信息（uname -a）+ 发行版信息（/etc/os-release）+ 内核编译信息（/proc/version）
 *
 * 所有采集方案均可在普通非 root 用户权限下正常运行，并将结果安全写入调用方缓冲区。
 */

#define _POSIX_C_SOURCE 200809L /* 启用 POSIX.1-2008 标准特性（确保 dirent、popen 等接口声明可见） */

#include "sysinfo.h"  /* 本模块对外暴露的五项查询接口声明 */
#include "cmd_util.h" /* 引入 append_text、run_command_append、read_first_line 工具函数 */
#include "common.h"   /* 引入项目公共常量定义 */

#include <dirent.h>   /* 引入 opendir、readdir、closedir 用于遍历 /sys/block 目录 */
#include <stdio.h>    /* 引入 snprintf 格式化路径字符串 */
#include <string.h>   /* 引入 strlen 计算字符串长度 */

/**
 * @brief 选项 A：采集 CPU 硬件信息
 *
 * 调用 lscpu 获取详尽的处理器硬件属性，并通过 grep -Ev 过滤掉冗长的指令集标志位
 * （Flags:）与安全漏洞缓解状态（Vulnerability ），保留架构、位宽、核心/线程拓扑、
 * 型号名称、虚拟化支持及 L1/L2/L3 缓存等最核心的信息，兼顾信息完整度与可读性。
 *
 * @param buf      输出缓冲区
 * @param buf_size 缓冲区总容量（字节数）
 * @return int     成功返回 0；参数无效返回 -1
 */
int query_cpu_info(char *buf, size_t buf_size) {
    /* 防御性参数校验，防止空指针解引用或零长度写入 */
    if (buf == NULL || buf_size == 0) {
        return -1;
    }
    /* 清空缓冲区起始位置，确保本次查询从头拼接 */
    buf[0] = '\0';

    append_text(buf, buf_size, "[CPU 硬件信息]\n");
    run_command_append(
        "lscpu 2>/dev/null | grep -Ev '^(Flags:|Vulnerability )'",
        buf,
        buf_size
    );
    return 0;
}

/**
 * @brief 选项 B：采集系统进程运行信息
 *
 * 分两部分采集：
 *   1. 通过 `ps -e --no-headers | wc -l` 统计当前系统全部运行/休眠进程总数；
 *   2. 通过 `ps -eo pid,ppid,user,%cpu,%mem,stat,comm --sort=-%cpu | head -n 16`
 *      列出表头（1 行）及按 CPU 使用率降序排列的前 15 个进程，避免全量进程刷屏。
 *
 * @param buf      输出缓冲区
 * @param buf_size 缓冲区总容量（字节数）
 * @return int     成功返回 0；参数无效返回 -1
 */
int query_process_info(char *buf, size_t buf_size) {
    if (buf == NULL || buf_size == 0) {
        return -1;
    }
    buf[0] = '\0';

    append_text(buf, buf_size, "[进程运行信息]\n");

    /* 先单独捕获系统进程总数，再去除命令输出末尾附带的换行符/回车符 */
    char count_buf[64] = "";
    run_command_append("ps -e --no-headers | wc -l", count_buf, sizeof(count_buf));
    size_t len = strlen(count_buf);
    while (len > 0 && (count_buf[len - 1] == '\n' || count_buf[len - 1] == '\r')) {
        count_buf[--len] = '\0';
    }

    /* 拼接进程总数与 Top 15 高 CPU 占用进程明细表 */
    append_text(buf, buf_size, "当前系统进程总数: %s\n", count_buf);
    append_text(buf, buf_size, "按 CPU 占用排序的前 15 个进程:\n");
    run_command_append(
        "ps -eo pid,ppid,user,%cpu,%mem,stat,comm --sort=-%cpu | head -n 16",
        buf,
        buf_size
    );
    return 0;
}

/**
 * @brief 选项 C：采集内存硬件信息与内存使用信息
 *
 * 结合三种互补数据源，兼顾硬件规格与实时内存消耗：
 *   1. `lsmem --summary`：无需 root 权限即可查看内存块大小与在线/离线总物理内存；
 *   2. `free -h`：以人类可读单位（Gi/Mi）展示物理内存与 Swap 的总量、已用、空闲与缓存；
 *   3. `/proc/meminfo`：直接提取内核导出的精确 kB 级关键内存统计字段。
 *
 * @param buf      输出缓冲区
 * @param buf_size 缓冲区总容量（字节数）
 * @return int     成功返回 0；参数无效返回 -1
 */
int query_memory_info(char *buf, size_t buf_size) {
    if (buf == NULL || buf_size == 0) {
        return -1;
    }
    buf[0] = '\0';

    /* 1. 内存硬件摘要信息 */
    append_text(buf, buf_size, "[内存硬件信息 (lsmem)]\n");
    run_command_append("lsmem --summary 2>/dev/null", buf, buf_size);

    /* 2. 人类可读的内存与交换分区使用概况 */
    append_text(buf, buf_size, "\n[内存使用信息 (free -h)]\n");
    run_command_append("free -h", buf, buf_size);

    /* 3. 内核虚拟文件 /proc/meminfo 中的精确核心指标 */
    append_text(buf, buf_size, "\n[核心内存指标 (/proc/meminfo)]\n");
    run_command_append(
        "grep -E '^(MemTotal|MemFree|MemAvailable|Buffers|Cached|SwapTotal|SwapFree):' /proc/meminfo",
        buf,
        buf_size
    );
    return 0;
}

/**
 * @brief 内部辅助函数：扫描 /sys/block 目录补充块设备硬件型号/名称标识
 *
 * 遍历 Linux sysfs 中的 /sys/block 下的每个块设备子目录，依次尝试读取：
 *   - /sys/block/<dev>/device/model（SCSI/SATA/NVMe 等物理磁盘型号）
 *   - /sys/block/<dev>/device/name （部分虚拟化或嵌入式块设备名称）
 * 若至少发现一个有效硬件标识，则自动追加标题与逐条型号信息到结果缓冲区中。
 *
 * @param buf      输出缓冲区
 * @param buf_size 缓冲区总容量（字节数）
 */
static void append_block_hw_models(char *buf, size_t buf_size) {
    /* 打开内核 sysfs 块设备目录，若当前环境无该目录或无权限则静默返回 */
    DIR *dir = opendir("/sys/block");
    if (dir == NULL) {
        return;
    }

    int found = 0;         /* 标记是否已打印区块标题，避免无任何设备型号时输出空标题 */
    struct dirent *entry;  /* 目录项迭代指针 */

    while ((entry = readdir(dir)) != NULL) {
        /* 跳过当前目录 "."、上级目录 ".." 以及其他隐藏条目 */
        if (entry->d_name[0] == '.') {
            continue;
        }

        char model_path[320]; /* 构造 sysfs 属性文件完整路径 */
        char model_val[128];  /* 存放读取到的设备型号或名称字符串 */

        /* 优先尝试读取 device/model；若不存在或为空，则回退尝试 device/name */
        snprintf(model_path, sizeof(model_path), "/sys/block/%s/device/model", entry->d_name);
        if (read_first_line(model_path, model_val, sizeof(model_val)) != 0) {
            snprintf(model_path, sizeof(model_path), "/sys/block/%s/device/name", entry->d_name);
            if (read_first_line(model_path, model_val, sizeof(model_val)) != 0) {
                /* 虚拟盘（如 loop、ram 等）通常无上述硬件属性文件，直接跳过 */
                continue;
            }
        }

        /* 首次命中有效硬件型号时追加小节标题 */
        if (!found) {
            append_text(buf, buf_size, "\n[块设备硬件标识 (/sys/block)]\n");
            found = 1;
        }
        append_text(buf, buf_size, "  %-12s 型号/标识: %s\n", entry->d_name, model_val);
    }

    /* 释放目录流句柄，防止文件描述符泄漏 */
    closedir(dir);
}

/**
 * @brief 选项 D：采集存储设备硬件信息与存储空间使用信息
 *
 * 分两部分展示：
 *   1. 存储设备硬件信息：使用 `lsblk -o NAME,SIZE,TYPE,TRAN,ROTA,MODEL` 查看块设备
 *      层级、容量、类型、传输总线、是否机械盘及型号，并由 append_block_hw_models() 补充 sysfs 型号；
 *   2. 存储设备使用信息：使用 `df -hT` 排除伪文件系统（tmpfs/devtmpfs/squashfs），
 *      并通过 awk `!seen[$1]++` 按设备名去重，清晰呈现真实磁盘分区容量与使用率。
 *
 * @param buf      输出缓冲区
 * @param buf_size 缓冲区总容量（字节数）
 * @return int     成功返回 0；参数无效返回 -1
 */
int query_storage_info(char *buf, size_t buf_size) {
    if (buf == NULL || buf_size == 0) {
        return -1;
    }
    buf[0] = '\0';

    /* 1. 块设备拓扑与硬件型号信息 */
    append_text(buf, buf_size, "[存储设备硬件信息 (lsblk)]\n");
    run_command_append("lsblk -o NAME,SIZE,TYPE,TRAN,ROTA,MODEL", buf, buf_size);
    append_block_hw_models(buf, buf_size);

    /* 2. 真实挂载分区的空间使用率信息 */
    append_text(buf, buf_size, "\n[存储设备使用信息 (df -hT)]\n");
    run_command_append(
        "df -hT -x tmpfs -x devtmpfs -x squashfs 2>/dev/null | awk 'NR==1 || !seen[$1]++'",
        buf,
        buf_size
    );
    return 0;
}

/**
 * @brief 选项 E：采集操作系统发行版与内核版本信息
 *
 * 组合三个权威来源输出系统版本全貌：
 *   1. `uname -a`：内核名称、主机名、内核发行号、构建时间与 CPU 架构；
 *   2. `/etc/os-release`：筛选标准发行版标识字段（如 openEuler 22.03 LTS）；
 *   3. `/proc/version`：直接读取内核编译时的 GCC/Binutils 工具链与构建主机信息。
 *
 * @param buf      输出缓冲区
 * @param buf_size 缓冲区总容量（字节数）
 * @return int     成功返回 0；参数无效返回 -1
 */
int query_system_version(char *buf, size_t buf_size) {
    if (buf == NULL || buf_size == 0) {
        return -1;
    }
    buf[0] = '\0';

    /* 1. 内核运行版本与主机体系结构 */
    append_text(buf, buf_size, "[内核与主机信息 (uname -a)]\n");
    run_command_append("uname -a", buf, buf_size);

    /* 2. Linux 发行版标准化版本描述 */
    append_text(buf, buf_size, "\n[操作系统发行版 (/etc/os-release)]\n");
    run_command_append(
        "grep -E '^(NAME|PRETTY_NAME|ID|VERSION|BUILD_ID)=' /etc/os-release 2>/dev/null",
        buf,
        buf_size
    );

    /* 3. 内核编译环境及版本详情 */
    char proc_ver[512];
    if (read_first_line("/proc/version", proc_ver, sizeof(proc_ver)) == 0) {
        append_text(buf, buf_size, "\n[内核编译版本 (/proc/version)]\n%s\n", proc_ver);
    }
    return 0;
}
