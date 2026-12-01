#define _POSIX_C_SOURCE 200809L

#include "sysinfo.h"
#include "cmd_util.h"
#include "common.h"

#include <dirent.h>
#include <stdio.h>
#include <string.h>

int query_cpu_info(char *buf, size_t buf_size) {
    if (buf == NULL || buf_size == 0) {
        return -1;
    }
    buf[0] = '\0';

    append_text(buf, buf_size, "[CPU 硬件信息]\n");
    run_command_append(
        "lscpu 2>/dev/null | grep -Ev '^(Flags:|Vulnerability )'",
        buf,
        buf_size
    );
    return 0;
}

int query_process_info(char *buf, size_t buf_size) {
    if (buf == NULL || buf_size == 0) {
        return -1;
    }
    buf[0] = '\0';

    append_text(buf, buf_size, "[进程运行信息]\n");

    char count_buf[64] = "";
    run_command_append("ps -e --no-headers | wc -l", count_buf, sizeof(count_buf));
    size_t len = strlen(count_buf);
    while (len > 0 && (count_buf[len - 1] == '\n' || count_buf[len - 1] == '\r')) {
        count_buf[--len] = '\0';
    }
    append_text(buf, buf_size, "当前系统进程总数: %s\n", count_buf);
    append_text(buf, buf_size, "按 CPU 占用排序的前 15 个进程:\n");
    run_command_append(
        "ps -eo pid,ppid,user,%cpu,%mem,stat,comm --sort=-%cpu | head -n 16",
        buf,
        buf_size
    );
    return 0;
}

int query_memory_info(char *buf, size_t buf_size) {
    if (buf == NULL || buf_size == 0) {
        return -1;
    }
    buf[0] = '\0';

    append_text(buf, buf_size, "[内存硬件信息 (lsmem)]\n");
    run_command_append("lsmem --summary 2>/dev/null", buf, buf_size);

    append_text(buf, buf_size, "\n[内存使用信息 (free -h)]\n");
    run_command_append("free -h", buf, buf_size);

    append_text(buf, buf_size, "\n[核心内存指标 (/proc/meminfo)]\n");
    run_command_append(
        "grep -E '^(MemTotal|MemFree|MemAvailable|Buffers|Cached|SwapTotal|SwapFree):' /proc/meminfo",
        buf,
        buf_size
    );
    return 0;
}

static void append_block_hw_models(char *buf, size_t buf_size) {
    DIR *dir = opendir("/sys/block");
    if (dir == NULL) {
        return;
    }

    int found = 0;
    struct dirent *entry;
    while ((entry = readdir(dir)) != NULL) {
        if (entry->d_name[0] == '.') {
            continue;
        }

        char model_path[320];
        char model_val[128];
        snprintf(model_path, sizeof(model_path), "/sys/block/%s/device/model", entry->d_name);
        if (read_first_line(model_path, model_val, sizeof(model_val)) != 0) {
            snprintf(model_path, sizeof(model_path), "/sys/block/%s/device/name", entry->d_name);
            if (read_first_line(model_path, model_val, sizeof(model_val)) != 0) {
                continue;
            }
        }

        if (!found) {
            append_text(buf, buf_size, "\n[块设备硬件标识 (/sys/block)]\n");
            found = 1;
        }
        append_text(buf, buf_size, "  %-12s 型号/标识: %s\n", entry->d_name, model_val);
    }
    closedir(dir);
}

int query_storage_info(char *buf, size_t buf_size) {
    if (buf == NULL || buf_size == 0) {
        return -1;
    }
    buf[0] = '\0';

    append_text(buf, buf_size, "[存储设备硬件信息 (lsblk)]\n");
    run_command_append("lsblk -o NAME,SIZE,TYPE,TRAN,ROTA,MODEL", buf, buf_size);
    append_block_hw_models(buf, buf_size);

    append_text(buf, buf_size, "\n[存储设备使用信息 (df -hT)]\n");
    run_command_append(
        "df -hT -x tmpfs -x devtmpfs -x squashfs 2>/dev/null | awk 'NR==1 || !seen[$1]++'",
        buf,
        buf_size
    );
    return 0;
}

int query_system_version(char *buf, size_t buf_size) {
    if (buf == NULL || buf_size == 0) {
        return -1;
    }
    buf[0] = '\0';

    append_text(buf, buf_size, "[内核与主机信息 (uname -a)]\n");
    run_command_append("uname -a", buf, buf_size);

    append_text(buf, buf_size, "\n[操作系统发行版 (/etc/os-release)]\n");
    run_command_append(
        "grep -E '^(NAME|PRETTY_NAME|ID|VERSION|BUILD_ID)=' /etc/os-release 2>/dev/null",
        buf,
        buf_size
    );

    char proc_ver[512];
    if (read_first_line("/proc/version", proc_ver, sizeof(proc_ver)) == 0) {
        append_text(buf, buf_size, "\n[内核编译版本 (/proc/version)]\n%s\n", proc_ver);
    }
    return 0;
}
