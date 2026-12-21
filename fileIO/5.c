#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>

int main() {

    int fd = open("input.txt", O_RDONLY);

    if (fd == -1) {
        perror("open");
        return 1;
    }

    off_t size = lseek(fd, 0, SEEK_END);

    if (size == -1) {
        perror("lseek");
        close(fd);
        return 1;
    }

    if (size < 10) {
        printf("File is smaller than 10 bytes\n");
        close(fd);
        return 1;
    }

    lseek(fd, -10, SEEK_END);

    char buffer[10];

    ssize_t n = read(fd, buffer, 10);

    if (n == -1) {
        perror("read");
        close(fd);
        return 1;
    }

    write(STDOUT_FILENO, buffer, n);

    close(fd);

    return 0;
}