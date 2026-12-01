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
