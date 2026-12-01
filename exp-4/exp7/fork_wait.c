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
