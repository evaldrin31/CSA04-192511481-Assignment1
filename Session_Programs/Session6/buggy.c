#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
int main(int argc, char *argv[])
{
    char buf[100];
    for (int i = 1; i < argc; i++) {
        int fd = open(argv[i], O_RDONLY);
        read(fd, buf, sizeof buf);
        printf("%s: %.30s", argv[i], buf);
    }
    return 0;
}
