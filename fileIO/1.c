
#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#include <errno.h>

#define BUFFER_SIZE 4096

int main(int argc, char *argv[]) {

    if (argc != 3) {
        fprintf(stderr, "Usage: %s source destination\n", argv[0]);
        return 1;
    }

    int source = open(argv[1], O_RDONLY);

    if (source == -1) {
        perror("open source");
        return 1;
    }

    int destination = open(
        argv[2],
        O_WRONLY | O_CREAT | O_TRUNC,
        0644
    );

    if (destination == -1) {
        perror("open destination");
        close(source);
        return 1;
    }

    char buffer[BUFFER_SIZE];

    while (1) {

        ssize_t bytes_read = read(
            source,
            buffer,
            sizeof(buffer)
        );

        if (bytes_read == -1) {
            perror("read");
            break;
        }

        if (bytes_read == 0) {
            break;
        }

        ssize_t total_written = 0;

        while (total_written < bytes_read) {

            ssize_t bytes_written = write(
                destination,
                buffer + total_written,
                bytes_read - total_written
            );

            if (bytes_written == -1) {
                if (errno == EINTR)
                    continue;

                perror("write");
                goto cleanup;
            }

            if (bytes_written == 0) {
                fprintf(stderr, "Write made no progress\n");
                goto cleanup;
            }

            total_written += bytes_written;
        }
    }

cleanup:

    close(source);
    close(destination);

    return 0;
}
