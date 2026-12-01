#ifndef CMD_UTIL_H
#define CMD_UTIL_H

#include <stddef.h>

int append_text(char *buf, size_t buf_size, const char *fmt, ...);
int run_command_append(const char *cmd, char *buf, size_t buf_size);
int read_first_line(const char *path, char *out, size_t out_size);

#endif /* CMD_UTIL_H */
