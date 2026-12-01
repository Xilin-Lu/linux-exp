#define _POSIX_C_SOURCE 200809L

#include "cmd_util.h"

#include <stdarg.h>
#include <stdio.h>
#include <string.h>

int append_text(char *buf, size_t buf_size, const char *fmt, ...) {
    if (buf == NULL || buf_size == 0 || fmt == NULL) {
        return -1;
    }

    size_t used = strlen(buf);
    if (used >= buf_size - 1) {
        return -1;
    }

    va_list args;
    va_start(args, fmt);
    int written = vsnprintf(buf + used, buf_size - used, fmt, args);
    va_end(args);

    if (written < 0) {
        return -1;
    }
    return 0;
}

int run_command_append(const char *cmd, char *buf, size_t buf_size) {
    if (cmd == NULL || buf == NULL || buf_size == 0) {
        return -1;
    }

    FILE *fp = popen(cmd, "r");
    if (fp == NULL) {
        append_text(buf, buf_size, "[错误] 无法执行命令: %s\n", cmd);
        return -1;
    }

    char line[512];
    while (fgets(line, sizeof(line), fp) != NULL) {
        if (append_text(buf, buf_size, "%s", line) != 0) {
            break;
        }
    }

    int status = pclose(fp);
    return (status == -1) ? -1 : 0;
}

int read_first_line(const char *path, char *out, size_t out_size) {
    if (path == NULL || out == NULL || out_size == 0) {
        return -1;
    }

    FILE *fp = fopen(path, "r");
    if (fp == NULL) {
        return -1;
    }

    if (fgets(out, (int)out_size, fp) == NULL) {
        fclose(fp);
        return -1;
    }
    fclose(fp);

    size_t len = strlen(out);
    while (len > 0 && (out[len - 1] == '\n' || out[len - 1] == '\r' || out[len - 1] == ' ')) {
        out[--len] = '\0';
    }
    return (len > 0) ? 0 : -1;
}
