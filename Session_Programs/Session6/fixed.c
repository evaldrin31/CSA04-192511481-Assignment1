#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <unistd.h>
static int show(const char *name)
{
    char buf[101];
    ssize_t n;
    int fd = open(name, O_RDONLY);
    if (fd < 0) { perror(name); return 1; }          /* 1: file not opened */
    do n = read(fd, buf, sizeof buf - 1);
    while (n < 0 && errno == EINTR);
    if (n < 0) { perror(name); close(fd); return 1; } /* 2: nothing was read */
    buf[n] = '\0';                                   /* only n bytes are valid */
    printf("%s: %.30s", name, buf);
    if (close(fd) < 0) { perror(name); return 1; }   /* 3: give the descriptor back */
    return 0;
}
int main(int argc, char *argv[])
{
    int bad = 0;
    for (int i = 1; i < argc; i++) bad |= show(argv[i]);
    return bad;
}
