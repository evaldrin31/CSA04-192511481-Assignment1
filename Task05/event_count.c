#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>
/* Count the lines and bytes of a file using only the read() system call.
   Returns the number of read() calls made (including the last call, which
   returns 0), or -1 if the file cannot be opened. */
long count_file(const char *path, long *lines, long *bytes)
{
    char buf[64];
    int fd = open(path, O_RDONLY);
    if (fd < 0) return -1;
    long calls = 0;
    ssize_t n;
    *lines = 0;
    *bytes = 0;
    do {                                  /* TODO 1 */
        n = read(fd, buf, sizeof buf);
        calls++;
        if (n > 0) *bytes += n;
        for (ssize_t i = 0; i < n; i++)
            if (buf[i] == '\n') (*lines)++;
    } while (n > 0);
    close(fd);
    return calls;
}
int main(void)
{
    const char *text = "train 12 arrived\nplatform 2 clear\ndoors closed\n"
                       "signal green\nno fault\n";
    int fd = open("events.log", O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (fd < 0) return 1;
    if (write(fd, text, strlen(text)) < 0) return 1;
    close(fd);
    long lines, bytes;
    long calls = count_file("events.log", &lines, &bytes);
    printf("lines %ld, bytes %ld, read() calls %ld\n", lines, bytes, calls);
    unlink("events.log");
    return 0;
}
