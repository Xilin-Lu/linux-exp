# Linux 实验报告：实验六（常用开发工具二）与实验七（Linux 环境编程）

## 实验环境与目录结构

- **操作系统与架构**：Arch Linux (`x86_64`)
- **开发工具链**：`gcc (GCC) 16.2.1`、`gdb`、`GNU Make 4.4.1`、`as`
- **目录结构**：
  - `exp6/badprog/`：实验六步骤 1（`badprog.c` 与修复版 `badprog_fixed.c`）
  - `exp6/callstk/`：实验六步骤 2（`callstk.c`）
  - `exp6/makefile_demo/`：实验六步骤 3（多文件工程、汇编文件 `assmb.s`、本地共享库 `home/user/lib/libm.so` 与 `Makefile`）
  - `exp7/`：实验七步骤 1~5 全部源码与测试文件
  - `images/`：实验过程真实运行与调试截图（`exp-4-*.png`）

---

# 实验六 常用开发工具二

## 步骤 1：完成对 `badprog.c` 的调试

### 1.1 原程序代码

原程序位于 `exp6/badprog/badprog.c`（现代 GCC 对未声明的 `strcpy`/`strcmp` 会直接报错，因此在编译调试前先补充 `#include <string.h>`，其余内存访问逻辑与原题保持一致）：

```c
/* badprog.c 错误地访问内存 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(int argc, char **argv)
{
    char *p;
    int i;
    p = malloc(30);
    strcpy(p, "not 30 bytes");
    printf("p=<%s>\n", p);
    if (argc == 2) {
        if (strcmp(argv[1], "-b") == 0)
            p[50] = 'a';
        else if (strcmp(argv[1], "-f") == 0) {
            free(p);
            p[0] = 'b';
        }
    }
    /* free(p); */
    return 0;
}
```

### 1.2 GDB 调试过程与错误定位

使用 `gcc -g -O0 -Wall -fsanitize=address badprog.c -o badprog` 编译（`-g -O0` 保留完整调试符号，`-fsanitize=address` 让堆越界、释放后使用与内存泄漏在出错行立即暴露），并启动 `gdb` 逐一调试各个分支。

#### （1）调试 `-b` 参数：堆缓冲区越界写入（Heap Buffer Overflow）

1. 编译阶段 GCC 已提示第 9 行变量 `i` 未使用，以及第 18 行存在释放后使用（`-Wuse-after-free`）风险。
2. 在 `gdb` 中执行 `list 1,22` 查看源码，在第 15 行（`p[50] = 'a';`）设置断点 `break 15`，运行 `run -b`。
3. 命中断点后，执行 `print p` 与 `print &p[50]`，可见 `p = 0x7c2ff61e0040`（仅申请了 30 字节，合法区间为 `[0x7c2ff61e0040, 0x7c2ff61e005e)`），而 `&p[50] = 0x7c2ff61e0072` 已越界 20 字节。
4. 执行 `next` 执行该行写入语句，AddressSanitizer 立即拦截到 `heap-buffer-overflow` 并中止程序（`SIGABRT`），精准定位在 `badprog.c:15`。

![实验六 badprog.c GDB 调试 -b 堆越界写入](images/exp-4-lab6-badprog-gdb-overflow.png)

#### （2）调试 `-f` 参数：释放后使用（Heap Use-After-Free）

1. 在 `gdb` 中于第 17 行（`free(p);`）设置断点 `break 17`，执行 `run -f`。
2. 命中断点后执行 `print p`，此时 `p = 0x7c2ff61e0040`，内容为 `"not 30 bytes"`。
3. 执行 `next` 完成 `free(p);`，再次 `print p` 发现 `p` 仍指向已被释放的地址 `0x7c2ff61e0040`（成为悬空指针），且内存已被污染。
4. 继续执行 `next` 执行第 18 行 `p[0] = 'b';`，AddressSanitizer 立即捕获 `heap-use-after-free` 并触发 `SIGABRT`，明确指出该 30 字节内存块已在第 17 行被释放。

![实验六 badprog.c GDB 调试 -f 释放后使用](images/exp-4-lab6-badprog-gdb-uaf.png)

#### （3）无参数运行：内存泄漏（Memory Leak）

不带参数直接运行 `./badprog`，由于第 21 行 `/* free(p); */` 被注释，程序退出时 LeakSanitizer 检测到第 10 行 `malloc(30)` 申请的 30 字节内存发生直接泄漏（`Direct leak of 30 byte(s)`）。

### 1.3 问题总结与改正方案

| 位置 | 问题类型 | 原因分析 | 改正方法 |
| :--- | :--- | :--- | :--- |
| 头文件 | 缺少头文件 | 调用 `strcpy`/`strcmp` 未包含 `<string.h>` | 补充 `#include <string.h>` |
| 第 9 行 | 冗余变量 | `int i;` 定义后未使用 | 删除未使用的变量 `i` |
| 第 10 行 | 未检查返回值 | `malloc(30)` 未判断 `NULL`，且未做边界拷贝 | 判断 `p == NULL`，改用 `strncpy` 并手动补 `'\0'` |
| 第 15 行（`-b`） | 堆缓冲区越界写 | `p` 仅分配 30 字节，却写入 `p[50]` | 访问下标前检查边界，确保 `idx < BUF_SIZE - 1` |
| 第 17~18 行（`-f`） | 释放后使用（UAF） | `free(p)` 之后继续写 `p[0] = 'b'`，且未置空指针 | 先完成写操作再 `free(p)`，释放后立即 `p = NULL` |
| 第 21 行 | 内存泄漏 | 正常退出路径注释掉了 `free(p)` | 退出前统一 `free(p); p = NULL;`（C 标准保证 `free(NULL)` 安全无操作） |

### 1.4 修复后的程序与验证

修复后的代码保存于 `exp6/badprog/badprog_fixed.c`：

```c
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
```

使用 `gcc -g -O0 -Wall -Wextra -fsanitize=address badprog_fixed.c -o badprog_fixed` 重新编译并在三种参数下运行，编译零警告、运行零内存错误与零泄漏：

![实验六 badprog 内存泄漏检测与修复版验证](images/exp-4-lab6-badprog-leak-and-fix.png)

---

## 步骤 2：完成对 `callstk.c` 的调试

### 2.1 程序代码

程序保存于 `exp6/callstk/callstk.c`，构造了 `main() -> make_key() -> get_key_num() -> number()` 共 3 层深度的函数调用链：

```c
/* callstk.c 有3个函数调用深度的调用链 */
#include <stdio.h>
#include <stdlib.h>

int make_key(void);
int get_key_num(void);
int number(void);

int main(void)
{
    int ret = make_key();
    printf("make_key returns %d\n", ret);
    exit(EXIT_SUCCESS);
}

int make_key(void)
{
    int ret = get_key_num();
    return ret;
}

int get_key_num(void)
{
    int ret = number();
    return ret;
}

int number(void)
{
    return 10;
}
```

### 2.2 GDB 调用栈调试步骤与结果

1. 使用 `gcc -g -O0 -Wall callstk.c -o callstk` 编译生成带调试信息的可执行文件。
2. 启动 `gdb -q ./callstk`，在最深层函数设置断点 `break number`，执行 `run`。
3. 程序停在 `callstk.c:30`（`return 10;`）后，执行 `bt` 查看完整调用栈：
   - `#0 number () at callstk.c:30`
   - `#1 get_key_num () at callstk.c:24`
   - `#2 make_key () at callstk.c:18`
   - `#3 main () at callstk.c:11`
4. 使用 `up` 逐层向上切换栈帧（依次查看 `get_key_num` 和 `make_key` 中的调用点），再通过 `frame 0` 回到 `number()`。
5. 连续执行 3 次 `finish`，观察返回值 `10` 沿调用链逐级返回（`$1 = 10` → `$2 = 10` → `$3 = 10`）；回到 `main` 后执行 `next` 完成赋值并用 `print ret` 确认 `ret = 10`，最后 `continue` 输出 `make_key returns 10` 并正常退出。

> **说明**：`callstk.c` 本身逻辑正确，无运行时错误（原题文档中的字符缺漏已在转写与源码整理阶段修正为标准 C 语法 `make_key()` 与 `EXIT_SUCCESS`），本步骤主要练习利用 GDB 的 `bt`、`up`/`frame`、`finish` 命令追踪函数调用栈与返回值传递过程。

![实验六 callstk.c GDB 调用栈调试过程](images/exp-4-lab6-callstk-gdb.png)

---

## 步骤 3：多文件 C/汇编/动态库程序与 `Makefile` 维护

### 3.1 工程组织与源码

在 `exp6/makefile_demo/` 目录下按题目要求组织工程：
- 4 个 C 源文件：`a.c`、`b.c`、`c.c`、`d.c`，其中 `b.c` 和 `d.c` 包含 `defs.h`；
- 汇编源文件：`assmb.s`（x86-64 GNU 汇编，实现 `asm_add`，被 `b.c` 调用）；
- 动态库：`home/user/lib/libm.so`（由 `home/user/lib/libm_impl.c` 编译生成的真实共享库，被 `c.c` 调用）；
- 目标可执行文件：`prog`。

**`defs.h`**：

```c
#ifndef DEFS_H
#define DEFS_H

#define SCALE_FACTOR 10

int compute_b(int x, int y);
int compute_d(int x);

#endif
```

**`assmb.s`**：

```asm
/* assmb.s — x86-64 汇编例程: int asm_add(int a, int b) */
    .text
    .globl asm_add
    .type asm_add, @function
asm_add:
    movl %edi, %eax
    addl %esi, %eax
    ret
    .size asm_add, .-asm_add

    .section .note.GNU-stack,"",@progbits
```

**`home/user/lib/libm_impl.c`**（用于构建 `home/user/lib/libm.so`）：

```c
/* home/user/lib/libm_impl.c — 自定义动态库 libm.so 的实现 */
double my_square(double x)
{
    return x * x;
}

double my_hypotenuse_sq(double a, double b)
{
    return a * a + b * b;
}
```

**`a.c`、`b.c`、`c.c`、`d.c`**：

```c
/* a.c */
#include <stdio.h>

int compute_b(int x, int y);
double compute_c(double x, double y);
int compute_d(int x);

int main(void)
{
    int rb = compute_b(3, 4);
    double rc = compute_c(3.0, 4.0);
    int rd = compute_d(5);

    printf("compute_b(3, 4) [via assmb.s & defs.h]       = %d\n", rb);
    printf("compute_c(3.0, 4.0) [via home/user/lib/libm.so] = %.2f\n", rc);
    printf("compute_d(5) [via defs.h]                    = %d\n", rd);
    return 0;
}
```

```c
/* b.c */
#include "defs.h"

extern int asm_add(int x, int y);

int compute_b(int x, int y)
{
    return asm_add(x, y) * SCALE_FACTOR;
}
```

```c
/* c.c */
extern double my_square(double x);
extern double my_hypotenuse_sq(double a, double b);

double compute_c(double x, double y)
{
    return my_hypotenuse_sq(x, y) + my_square(2.0);
}
```

```c
/* d.c */
#include "defs.h"

int compute_d(int x)
{
    return x + SCALE_FACTOR;
}
```

**`Makefile`**：

```makefile
CC      = gcc
AS      = as
CFLAGS  = -Wall -O2
LIBS    = home/user/lib/libm.so
LDFLAGS = -Wl,-rpath,'$$ORIGIN/home/user/lib'

OBJS    = a.o b.o c.o d.o assmb.o

.PHONY: all clean

all: prog

prog: $(OBJS) $(LIBS)
	$(CC) $(OBJS) $(LIBS) $(LDFLAGS) -o $@

a.o: a.c
	$(CC) $(CFLAGS) -c a.c -o $@

b.o: b.c defs.h
	$(CC) $(CFLAGS) -c b.c -o $@

c.o: c.c
	$(CC) $(CFLAGS) -c c.c -o $@

d.o: d.c defs.h
	$(CC) $(CFLAGS) -c d.c -o $@

assmb.o: assmb.s
	$(AS) assmb.s -o $@

clean:
	rm -f $(OBJS) prog
```

### 3.2 编译、运行与 `make` 增量维护结果

1. 先编译生成本地共享库 `home/user/lib/libm.so`，随后运行 `make` 自动编译全部 C 文件、汇编 `assmb.s` 并链接生成 `prog`。运行 `./prog` 得到预期结果（`compute_b = 70`、`compute_c = 29.00`、`compute_d = 15`），`ldd ./prog` 确认运行时正确加载了 `home/user/lib/libm.so`。

![实验六 Makefile 构建、运行与动态库链接验证](images/exp-4-lab6-makefile-build-run.png)

2. 验证 `make` 依赖维护能力：
   - 直接再次执行 `make`，提示 `Nothing to be done for 'all'.`；
   - 执行 `touch defs.h && make`，仅重新编译依赖 `defs.h` 的 `b.c` 和 `d.c` 并重新链接 `prog`，`a.o`、`c.o`、`assmb.o` 未被重复编译；
   - 执行 `make clean && make` 可一键清理并全量重建。

![实验六 Makefile 增量编译与 clean 维护验证](images/exp-4-lab6-makefile-incremental.png)

---

# 实验七 Linux 环境编程

## 步骤 1：基于系统调用实现文件复制（`mycopy.c`）

### 1.1 程序代码

程序保存于 `exp7/mycopy.c`，全程仅使用 `open()`、`read()`、`write()`、`close()` 四个 Linux 系统调用完成文件复制（处理循环读取与部分写入）：

```c
/* mycopy.c — 仅使用 open/read/write/close 系统调用实现文件复制 */
#include <fcntl.h>
#include <unistd.h>

#define BUF_SIZE 4096

static void write_err(const char *msg)
{
    size_t len = 0;
    while (msg[len] != '\0') {
        len++;
    }
    (void)write(STDERR_FILENO, msg, len);
}

int main(int argc, char *argv[])
{
    if (argc != 3) {
        write_err("Usage: ./mycopy <src_file> <dst_file>\n");
        return 1;
    }

    int src_fd = open(argv[1], O_RDONLY);
    if (src_fd < 0) {
        write_err("Error: failed to open source file.\n");
        return 1;
    }

    int dst_fd = open(argv[2], O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (dst_fd < 0) {
        write_err("Error: failed to open destination file.\n");
        close(src_fd);
        return 1;
    }

    char buf[BUF_SIZE];
    ssize_t nread;
    while ((nread = read(src_fd, buf, sizeof(buf))) > 0) {
        ssize_t total = 0;
        while (total < nread) {
            ssize_t nwritten = write(dst_fd, buf + total, (size_t)(nread - total));
            if (nwritten < 0) {
                write_err("Error: write failed.\n");
                close(src_fd);
                close(dst_fd);
                return 1;
            }
            total += nwritten;
        }
    }

    if (nread < 0) {
        write_err("Error: read failed.\n");
        close(src_fd);
        close(dst_fd);
        return 1;
    }

    close(src_fd);
    close(dst_fd);
    return 0;
}
```

### 1.2 编译与运行结果

使用 `gcc -Wall -Wextra -O2 mycopy.c -o mycopy` 编译，运行 `./mycopy src.txt dst.txt`，并用 `diff -s src.txt dst.txt` 校验文件内容完全一致：

![实验七 mycopy 系统调用文件复制运行结果](images/exp-4-lab7-mycopy.png)

---

## 步骤 2：父子进程共享文件写入与 `wait()` 对比实验

### 2.1 程序代码

#### （1）包含 `wait()` 的版本（`exp7/fork_wait.c`）

先 `open()` 打开文件再 `fork()` 创建子进程，父子进程共享同一个内核打开文件表项（共享文件偏移量）；父进程先调用 `wait()` 等待子进程完成后再打印和写入：

```c
/* fork_wait.c — 先打开文件再 fork，父进程先执行 wait() 等待子进程 */
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>

int main(void)
{
    const char *filename = "fork_wait_out.txt";
    int fd = open(filename, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (fd < 0) {
        perror("open");
        return EXIT_FAILURE;
    }

    pid_t pid = fork();
    if (pid < 0) {
        perror("fork");
        close(fd);
        return EXIT_FAILURE;
    } else if (pid == 0) {
        /* 子进程 */
        char msg[128];
        printf("[Child ] PID = %d, PPID = %d\n", getpid(), getppid());
        int n = snprintf(msg, sizeof(msg),
                         "Child  process (PID=%d, PPID=%d) wrote this line.\n",
                         getpid(), getppid());
        if (write(fd, msg, (size_t)n) < 0) {
            perror("child write");
            close(fd);
            _exit(EXIT_FAILURE);
        }
        close(fd);
        _exit(EXIT_SUCCESS);
    } else {
        /* 父进程先执行 wait() 等待子进程结束 */
        int status = 0;
        wait(&status);

        char msg[128];
        printf("[Parent] PID = %d, PPID = %d (child %d exited with status %d)\n",
               getpid(), getppid(), pid, WEXITSTATUS(status));
        int n = snprintf(msg, sizeof(msg),
                         "Parent process (PID=%d, PPID=%d) wrote this line.\n",
                         getpid(), getppid());
        if (write(fd, msg, (size_t)n) < 0) {
            perror("parent write");
            close(fd);
            return EXIT_FAILURE;
        }
        close(fd);
    }

    return EXIT_SUCCESS;
}
```

#### （2）去掉 `wait()` 的对比版本（`exp7/fork_nowait.c`）

```c
/* fork_nowait.c — 对比实验：去掉 wait() 调用 */
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

int main(void)
{
    const char *filename = "fork_nowait_out.txt";
    int fd = open(filename, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (fd < 0) {
        perror("open");
        return EXIT_FAILURE;
    }

    pid_t pid = fork();
    if (pid < 0) {
        perror("fork");
        close(fd);
        return EXIT_FAILURE;
    } else if (pid == 0) {
        /* 子进程稍作工作后再输出与写入，便于观察父进程先退出后的孤儿进程现象 */
        usleep(100000);
        char msg[128];
        printf("[Child ] PID = %d, PPID = %d\n", getpid(), getppid());
        int n = snprintf(msg, sizeof(msg),
                         "Child  process (PID=%d, PPID=%d) wrote this line.\n",
                         getpid(), getppid());
        if (write(fd, msg, (size_t)n) < 0) {
            perror("child write");
            close(fd);
            _exit(EXIT_FAILURE);
        }
        close(fd);
        _exit(EXIT_SUCCESS);
    } else {
        /* 父进程不调用 wait()，直接打印、写入并退出 */
        char msg[128];
        printf("[Parent] PID = %d, PPID = %d (no wait, created child %d)\n",
               getpid(), getppid(), pid);
        int n = snprintf(msg, sizeof(msg),
                         "Parent process (PID=%d, PPID=%d) wrote this line.\n",
                         getpid(), getppid());
        if (write(fd, msg, (size_t)n) < 0) {
            perror("parent write");
            close(fd);
            return EXIT_FAILURE;
        }
        close(fd);
    }

    return EXIT_SUCCESS;
}
```

### 2.2 编译运行与对比截图

- **有 `wait()` 调用**：子进程（`PID = 195`，`PPID = 194`）先打印并写入文件，正常退出并被父进程（`PID = 194`）回收后，父进程再打印并追加写入文件。

![实验七 有 wait() 时父子进程共享文件写入结果](images/exp-4-lab7-fork-wait.png)

- **无 `wait()` 调用**：父进程（`PID = 379`）未等待子进程就直接打印、写入并退出；子进程（`PID = 380`）随后运行时，其父进程已终止，子进程变为孤儿进程并被 1 号进程收养（`PPID = 1`），文件中写入顺序也变为父进程在前、子进程在后。

![实验七 无 wait() 时父子进程共享文件写入对比结果](images/exp-4-lab7-fork-nowait.png)

### 2.3 思考题解答：若没有 `wait()` 调用，会出现什么情况？

1. **执行与写入顺序不确定（竞态条件）**：父子进程并发运行，谁先占用 CPU 由内核调度器决定，导致终端打印和共享文件的写入顺序无法保证（可能父在前、子在后，也可能交替穿插）。
2. **可能产生孤儿进程（Orphan Process）**：如对比截图所示，若父进程先于子进程退出，Shell 会提前返回提示符，子进程成为孤儿进程并被 `init`/PID 1（或 subreaper）收养，子进程查询到的 `getppid()` 不再是原父进程 PID。
3. **可能产生僵尸进程（Zombie Process）**：反之，若子进程先于父进程退出，而父进程未调用 `wait()`/`waitpid()` 回收退出状态且继续长时间运行，子进程会保留在内核进程表中成为僵尸进程（`Z` 状态），占用进程表项直至父进程退出。

---

## 步骤 3：编译并运行教材例 7.5（管道机制 `pipedemo.c`）

### 3.1 程序代码

程序保存于 `exp7/pipedemo.c`（在教材原文基础上补充了 `<stdlib.h>`、`<string.h>` 并将 `rcount`/`wcount` 调整为 `ssize_t` 以满足现代 GCC 严格类型检查）：

```c
/* pipedemo.c—演示使用管道机制进行 I/O 控制 */
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

int main(int argc, char **argv)
{
    static const char mesg[] = "Happy New Years to you!";
    char buf[BUFSIZ];
    ssize_t rcount, wcount;
    int p_fd[2];
    size_t n;

    (void)argc;
    if (pipe(p_fd) < 0) {                           /* 创建管道 */
        fprintf(stderr, "%s:pipe failed:%s\n", argv[0], strerror(errno));
        exit(1);
    }
    printf("Read end=fd %d,write end=fd %d\n", p_fd[0], p_fd[1]);
    n = strlen(mesg);
    if ((wcount = write(p_fd[1], mesg, n)) != (ssize_t)n) {  /* 写入数据 */
        fprintf(stderr, "%s:write failed:%s\n", argv[0], strerror(errno));
        exit(1);
    }
    if ((rcount = read(p_fd[0], buf, BUFSIZ)) != wcount) {   /* 读出数据 */
        fprintf(stderr, "%s:read failed:%s\n", argv[0], strerror(errno));
        exit(1);
    }
    buf[rcount] = '\0';
    printf("Read <%s> from pipe\n", buf);
    close(p_fd[0]);
    close(p_fd[1]);
    return 0;
}
```

### 3.2 编译与运行结果

`pipe()` 分配了最小可用文件描述符 `fd 3`（读端）和 `fd 4`（写端），写入写端的数据通过内核管道缓冲区被读端完整读出：

![实验七 例 7.5 pipedemo 管道通信运行结果](images/exp-4-lab7-pipedemo.png)

---

## 步骤 4：编译并运行教材例 7.6（消息队列 `msg_q.c`）

### 4.1 程序代码

程序保存于 `exp7/msg_q.c`（严格保留教材例 7.6 的 `msgget` / `msgsnd` / `msgrcv` 核心流程，并在退出前通过 `msgctl(qid, IPC_RMID, NULL)` 及时释放内核消息队列资源）：

```c
/* msg_q.c—演示消息队列的写入和读出 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <sys/types.h>
#include <unistd.h>
#define BUFSZ 512

struct msg {                                            /* 消息结构 */
    long type;
    char text[BUFSZ];
};

int main(void)
{
    int qid;                                            /* 队列 ID */
    key_t key;                                          /* 队列键值 */
    int len1, len2;
    struct msg pmsg_w, pmsg_r;

    key = IPC_PRIVATE;
    if ((qid = msgget(key, IPC_CREAT | 0666)) < 0) {    /* 创建队列 */
        perror("msgget:create");
        exit(EXIT_FAILURE);
    }
    puts("Enter message to post:");
    if ((fgets(pmsg_w.text, BUFSZ, stdin)) == NULL) {   /* 获取消息 */
        puts("Wrong,no message to post.");
        exit(EXIT_FAILURE);
    }
    pmsg_w.type = 10;
    len1 = (int)strlen(pmsg_w.text);
    if ((msgsnd(qid, &pmsg_w, (size_t)len1, IPC_NOWAIT)) < 0) { /* 把消息加到队列中 */
        perror("msgsnd");
        exit(EXIT_FAILURE);
    }
    puts("message posted.");
    puts("**************");
    /* 下面是从队列中提取并显示消息 */
    len2 = (int)msgrcv(qid, &pmsg_r, BUFSZ, 10, IPC_NOWAIT | MSG_NOERROR);
    if (len2 > 0) {
        pmsg_r.text[len2] = '\0';
        printf("reading queue id=%05d\n", qid);
        printf("message type=%05ld\n", pmsg_r.type);
        printf("message length=%d bytes\n", len2);
        printf("message text=%s", pmsg_r.text);
    } else {
        perror("msgrcv");
        msgctl(qid, IPC_RMID, NULL);
        exit(EXIT_FAILURE);
    }
    msgctl(qid, IPC_RMID, NULL);
    exit(EXIT_SUCCESS);
}
```

### 4.2 编译与交互运行结果

编译运行 `./msg_q`，在提示后输入 `Happy New Year!` 并回车，程序将类型为 `10`、长度为 `16 bytes`（含末尾换行符 `\n`）的消息写入内核消息队列后成功读出并显示：

![实验七 例 7.6 msg_q 消息队列运行结果](images/exp-4-lab7-msg-q.png)

---

## 步骤 5：父子进程信号通信与回收（`sig_demo.c`）

### 5.1 程序代码

程序保存于 `exp7/sig_demo.c`：
- 子进程使用 `sigaction()` 注册 `SIGUSR1` 信号处理函数，并通过 1 字节同步管道通知父进程“处理器已就绪”，随后调用 `pause()` 阻塞等待信号；
- 父进程收到就绪通知后调用 `kill(pid, SIGUSR1)` 向子进程发送信号，再调用 `waitpid()` 等待并回收子进程；
- 子进程收到 `SIGUSR1` 后输出自身 PID、PPID 和接收到的信号信息，随后正常终止自己（`exit(0)`），父进程获取并打印子进程的退出码。

```c
/* sig_demo.c — 父进程向子进程发送信号，子进程接收信号输出状态后终止 */
#define _POSIX_C_SOURCE 200809L
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>

static volatile sig_atomic_t received_sig = 0;

static void handle_signal(int sig)
{
    received_sig = sig;
}

int main(void)
{
    /* 用管道同步，确保子进程先完成信号处理器注册后再由父进程发信号 */
    int sync_fd[2];
    if (pipe(sync_fd) < 0) {
        perror("pipe");
        return EXIT_FAILURE;
    }

    pid_t pid = fork();
    if (pid < 0) {
        perror("fork");
        return EXIT_FAILURE;
    } else if (pid == 0) {
        /* 子进程：注册 SIGUSR1 处理函数 */
        close(sync_fd[0]);

        struct sigaction sa;
        memset(&sa, 0, sizeof(sa));
        sa.sa_handler = handle_signal;
        sigemptyset(&sa.sa_mask);
        if (sigaction(SIGUSR1, &sa, NULL) < 0) {
            perror("sigaction");
            _exit(EXIT_FAILURE);
        }

        printf("[Child ] PID = %d, PPID = %d: signal handler ready, waiting for SIGUSR1...\n",
               getpid(), getppid());
        fflush(stdout);

        /* 通知父进程已就绪 */
        char ready = 'R';
        (void)write(sync_fd[1], &ready, 1);
        close(sync_fd[1]);

        /* 等待信号到来 */
        while (received_sig == 0) {
            pause();
        }

        printf("[Child ] PID = %d, PPID = %d: received signal %d (%s), exiting now.\n",
               getpid(), getppid(), (int)received_sig, strsignal((int)received_sig));
        fflush(stdout);
        exit(0);
    } else {
        /* 父进程：等待子进程就绪后发送 SIGUSR1，然后等待子进程终止 */
        close(sync_fd[1]);
        char ready = 0;
        (void)read(sync_fd[0], &ready, 1);
        close(sync_fd[0]);

        printf("[Parent] PID = %d: sending SIGUSR1 (%d) to child PID = %d\n",
               getpid(), SIGUSR1, pid);
        fflush(stdout);

        if (kill(pid, SIGUSR1) < 0) {
            perror("kill");
            return EXIT_FAILURE;
        }

        int status = 0;
        pid_t w = waitpid(pid, &status, 0);
        if (w < 0) {
            perror("waitpid");
            return EXIT_FAILURE;
        }

        if (WIFEXITED(status)) {
            printf("[Parent] Child PID = %d terminated normally with exit code %d.\n",
                   w, WEXITSTATUS(status));
        } else if (WIFSIGNALED(status)) {
            printf("[Parent] Child PID = %d terminated by signal %d.\n",
                   w, WTERMSIG(status));
        }
    }

    return EXIT_SUCCESS;
}
```

### 5.2 编译与运行结果

编译运行 `./sig_demo`，可以看到子进程完成注册并等待，父进程发送 `SIGUSR1 (10)`，子进程捕获信号后打印自身状态信息并正常退出，父进程通过 `waitpid()` 成功回收并确认退出码为 `0`：

![实验七 父子进程 SIGUSR1 信号通信运行结果](images/exp-4-lab7-signal.png)

---

## 实验总结

1. **开发与调试工具（实验六）**：熟练掌握了 `gcc` 调试与警告选项、`gdb` 断点/单步/调用栈分析（`bt`、`up`、`frame`、`finish`）以及结合 AddressSanitizer 定位堆越界、释放后使用和内存泄漏的方法；理解了 `Makefile` 中 C 源文件、头文件依赖、汇编文件与动态库的协同构建和增量维护机制。
2. **Linux 系统编程（实验七）**：实践了基于无缓冲系统调用的文件 I/O（`open`/`read`/`write`/`close`）、`fork()` 与 `wait()` 对进程同步与孤儿/僵尸进程的影响，以及匿名管道（`pipe`）、System V 消息队列（`msgget`/`msgsnd`/`msgrcv`/`msgctl`）和信号机制（`sigaction`/`kill`/`pause`/`waitpid`）三种典型的进程间通信与控制方式。
