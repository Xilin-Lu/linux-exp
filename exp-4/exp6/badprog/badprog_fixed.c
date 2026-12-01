/* badprog_fixed.c 修复内存访问错误后的程序 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUF_SIZE 30

int main(int argc, char **argv)
{
    char *p = malloc(BUF_SIZE);
    if (p == NULL) {
        perror("malloc");
        return EXIT_FAILURE;
    }

    strncpy(p, "not 30 bytes", BUF_SIZE - 1);
    p[BUF_SIZE - 1] = '\0';
    printf("p=<%s>\n", p);

    if (argc == 2) {
        if (strcmp(argv[1], "-b") == 0) {
            /* 在合法分配范围 [0, BUF_SIZE - 2] 内写入，避免堆越界 */
            size_t idx = 10;
            if (idx < BUF_SIZE - 1) {
                p[idx] = 'a';
                printf("after -b: p=<%s>\n", p);
            }
        } else if (strcmp(argv[1], "-f") == 0) {
            /* 在释放内存之前修改内容，释放后立即将指针置空 */
            p[0] = 'b';
            printf("after -f: p=<%s>\n", p);
            free(p);
            p = NULL;
        }
    }

    free(p);
    p = NULL;
    return 0;
}
