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
