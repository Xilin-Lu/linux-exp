#ifndef SYSINFO_H
#define SYSINFO_H

#include <stddef.h>

int query_cpu_info(char *buf, size_t buf_size);
int query_process_info(char *buf, size_t buf_size);
int query_memory_info(char *buf, size_t buf_size);
int query_storage_info(char *buf, size_t buf_size);
int query_system_version(char *buf, size_t buf_size);

#endif /* SYSINFO_H */
