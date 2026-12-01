#define _POSIX_C_SOURCE 200809L

#include "logger.h"
#include "common.h"

#include <stdio.h>
#include <string.h>
#include <time.h>

int log_interaction(const char *raw_input, const char *action_name, const char *display_output) {
    FILE *fp = fopen(LOG_FILE_PATH, "a");
    if (fp == NULL) {
        perror("打开日志文件失败");
        return -1;
    }

    time_t now = time(NULL);
    struct tm tm_info;
    char time_buf[64] = "unknown";
    if (localtime_r(&now, &tm_info) != NULL) {
        strftime(time_buf, sizeof(time_buf), "%Y-%m-%d %H:%M:%S", &tm_info);
    }

    const char *input_str = (raw_input != NULL && raw_input[0] != '\0') ? raw_input : "<空输入>";
    const char *action_str = (action_name != NULL) ? action_name : "未知操作";
    const char *output_str = (display_output != NULL) ? display_output : "";

    fprintf(fp, "============================================================\n");
    fprintf(fp, "执行时间: %s\n", time_buf);
    fprintf(fp, "用户输入选项: %s (%s)\n", input_str, action_str);
    fprintf(fp, "显示信息:\n%s", output_str);

    size_t len = strlen(output_str);
    if (len == 0 || output_str[len - 1] != '\n') {
        fprintf(fp, "\n");
    }
    fprintf(fp, "============================================================\n\n");

    fclose(fp);
    return 0;
}
