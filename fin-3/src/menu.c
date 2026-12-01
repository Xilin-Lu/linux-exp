#include "menu.h"
#include "common.h"
#include "logger.h"
#include "sysinfo.h"

#include <ctype.h>
#include <stdio.h>
#include <string.h>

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

int read_user_input(char *raw_buf, size_t buf_size, char *normalized_choice) {
    char line[INPUT_BUF_SIZE];
    if (fgets(line, sizeof(line), stdin) == NULL) {
        return 0;
    }

    /* Strip leading and trailing whitespace */
    char *start = line;
    while (*start != '\0' && isspace((unsigned char)*start)) {
        start++;
    }
    size_t len = strlen(start);
    while (len > 0 && isspace((unsigned char)start[len - 1])) {
        start[--len] = '\0';
    }

    snprintf(raw_buf, buf_size, "%s", start);

    if (len == 1) {
        *normalized_choice = (char)toupper((unsigned char)start[0]);
    } else {
        *normalized_choice = '?';
    }
    return 1;
}

int handle_menu_choice(const char *raw_input, char choice, int *running) {
    char output_buf[INFO_BUF_SIZE];
    output_buf[0] = '\0';
    const char *action_name = "无效选项";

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
            if (running != NULL) {
                *running = 0;
            }
            break;
        default:
            action_name = "无效选项";
            snprintf(
                output_buf,
                sizeof(output_buf),
                "无效的输入选项 \"%s\"，请输入 A-F 之间的选项。\n",
                (raw_input != NULL && raw_input[0] != '\0') ? raw_input : "<空输入>"
            );
            break;
    }

    printf("\n%s\n", output_buf);
    return log_interaction(raw_input, action_name, output_buf);
}
