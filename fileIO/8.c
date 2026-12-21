
#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/stat.h>

int main(int argc, char *argv[]) {

    if (argc != 2) {
        printf("Usage: %s filename\n", argv[0]);
        return 1;
    }

    int fd = open(argv[1], O_RDONLY);

    if (fd == -1) {
        perror("open");
        return 1;
    }

    struct stat st;

    if (fstat(fd, &st) == -1) {
        perror("fstat");
        close(fd);
        return 1;
    }

    printf("File size: %lld bytes\n",
           (long long)st.st_size);

    printf("Permissions: %o\n",
           (unsigned int)(st.st_mode & 0777));

    printf("Number of hard links: %lu\n",
           (unsigned long)st.st_nlink);

    close(fd);

    return 0;
}
