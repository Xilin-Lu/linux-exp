# 实验六 常用开发工具二

## 一. 实验目的

1. 掌握 C 语言编译系统 `gcc` 的基本用法。
2. 掌握 `gdb` 调试工具的基本用法。
3. 理解 `make` 程序维护工具的功能，学会编制 `makefile` 文件。

## 二. 实验内容

1. 用 `gdb` 命令调试一个编译后的 C 语言程序。
2. 编写一个由多个文件构成的 C 语言程序，编制 `makefile`，然后运行 `make` 工具进行维护。

## 三. 主要实验步骤

1. 完成对下面程序的调试。

```c
/* badprog.c 错误地访问内存 */
#include <stdio.h>
#include <stdlib.h>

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

2. 完成对下面程序的调试。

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

3. 完成对下面要求的编制，并使用 `make` 命令进行维护。

   设某个正在开发的程序由以下内容组成：
   - （1）4 个 C 语言源文件：`a.c`、`b.c`、`c.c` 和 `d.c`，设 `b.c` 和 `d.c` 都使用了 `defs.h` 中的声明。
   - （2）汇编语言源文件 `assmb.s` 被某个 C 语言源文件调用。
   - （3）使用了在 `home/user/lib/libm.so` 中的一组例程。

   最后生成的可执行文件名为 `prog`，试编写相应的 `makefile` 文件。

---

# 实验七 Linux环境编程

## 一. 实验目的

1. 理解 linux 系统调用和库函数的异同。
2. 学会用 linux 系统调用和库函数进行编程。
3. 掌握 linux 系统一些常用的系统调用和库函数的功能及应用。

## 二. 实验内容

1. 使用系统调用对文件进行操作。
2. 使用系统调用对进程进行控制。
3. 使用管道机制进行进程通信。
4. 使用消息队列进行进程通信。

## 三. 主要实验步骤

1. 编写一个程序，把一个文件的内容复制到另一个文件上，即实现简单的 copy 功能。要求：只用 `open()`、`read()`、`write()` 和 `close()` 系统调用，程序的第一个参数是源文件，第二个参数是目的文件。上机编译、运行。
2. 编写一个程序，首先打开一个文件，然后利用 `fork()` 创建一个子进程；随后，当父进程运行时先执行 `write()`；父子进程都打印自己和其父进程的 ID 号；并且二者都向该文件写入（利用 `write`）一条信息，表明是在哪个进程中。试问：若没有 `wait()` 调用，则会出现什么情况？
3. 编译并运行教材例 7.5 的程序，体会管道机制的应用。
4. 编译并运行教材例 7.6 的程序，体会消息队列的管理。
5. 编写一个程序，创建一个子进程；父进程向子进程发送一个信号，然后等待子进程终止；子进程接收信号，输出自己的状态信息，最后终止自己。

---

# 附：教材示例

## 例 7.5

【例 7.5】使用管道机制进行 I/O 控制。首先用 `pipe` 函数创建一个管道，然后用 `write` 将消息写入管道，最后用 `read` 读取管道中的内容。

例 7.5 程序如下：

```c
/* pipedemo.c—演示使用管道机制进行 I/O 控制 */
#include <unistd.h>
#include <stdio.h>
#include <errno.h>

int main(int argc, char **argv)
{
    static const char mesg[] = "Happy New Years to you!";
    char buf[BUFSIZ];
    size_t rcount, wcount;
    int p_fd[2];
    size_t n;

    if (pipe(p_fd) < 0) {                           /* 创建管道 */
        fprintf(stderr, "%s:pipe failed:%s\n", argv[0], strerror(errno));
        exit(1);
    }
    printf("Read end=fd %d,write end=fd %d\n", p_fd[0], p_fd[1]);
    n = strlen(mesg);
    if ((wcount = write(p_fd[1], mesg, n)) != n) {  /* 写入数据 */
        fprintf(stderr, "%s:write failed:%s\n", argv[0], strerror(errno));
        exit(1);
    }
    if ((rcount = read(p_fd[0], buf, BUFSIZ)) != wcount) {  /* 读出数据 */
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

程序运行结果如下：

```text
$ ./pipedemo
Read end=fd 3, write end=fd 4
Read < Happy New Years to you!> from pipe
```

## 例 7.6

【例 7.6】消息队列的创建、写入和读出。消息队列是一个消息链接列表，消息都保存在内核中。对消息队列的操作过程通常是：`msgget` 函数创建一个新队列或者打开一个队列，`msgsnd` 函数把一个新消息添加到队列末尾，`msgrcv` 函数从队列读取一条消息。

例 7.6 程序如下：

```c
/* msg_q.c—演示消息队列的写入和读出 */
#include <unistd.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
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
    len1 = strlen(pmsg_w.text);
    if ((msgsnd(qid, &pmsg_w, len1, IPC_NOWAIT)) < 0) { /* 把消息加到队列中 */
        perror("msgsnd");
        exit(EXIT_FAILURE);
    }
    puts("message posted.");
    puts("**************");
    /* 下面是从队列中提取并显示消息 */
    len2 = msgrcv(qid, &pmsg_r, BUFSZ, 10, IPC_NOWAIT | MSG_NOERROR);
    if (len2 > 0) {
        pmsg_r.text[len2] = '\0';
        printf("reading queue id=%05d\n", qid);
        printf("message type=%05ld\n", pmsg_r.type);
        printf("message length=%d bytes\n", len2);
        printf("message text=%s\n", pmsg_r.text);
    } else {
        perror("msgrcv");
        exit(EXIT_FAILURE);
    }
    exit(EXIT_SUCCESS);
}
```

程序运行结果如下：

```text
$ ./msg_q
Enter message to post:
Happy New Year!（按 Enter 键）
message posted.
**************
reading queue id=65538
message type=00010
message length=16 bytes
message text= Happy New Year!
```
