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
