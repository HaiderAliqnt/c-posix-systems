
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/stat.h>

#define T 4
#define BUFFER_SIZE 4096

typedef struct {

    int fd;
    off_t start;
    off_t length;
    int id;

} thread_data;

void *reader(void *arg) {

    thread_data *data = (thread_data *)arg;

    char buffer[BUFFER_SIZE];

    off_t position = data->start;
    off_t remaining = data->length;

    while (remaining > 0) {

        size_t amount =
            remaining < BUFFER_SIZE ?
            (size_t)remaining : BUFFER_SIZE;

        ssize_t n = pread(
            data->fd,
            buffer,
            amount,
            position
        );

        if (n == -1) {
            perror("pread");
            return NULL;
        }

        if (n == 0) {
            break;
        }

        printf(
            "Thread %d read %zd bytes\n",
            data->id,
            n
        );

        position += n;
        remaining -= n;
    }

    return NULL;
}

int main() {

    pthread_t threads[T];
    thread_data data[T];

    int fd = open("input.txt", O_RDONLY);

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

    off_t base_chunk = st.st_size / T;
    off_t remainder = st.st_size % T;

    off_t start = 0;

    for (int i = 0; i < T; i++) {

        off_t length = base_chunk;

        if (i < remainder) {
            length++;
        }

        data[i].fd = fd;
        data[i].start = start;
        data[i].length = length;
        data[i].id = i + 1;

        pthread_create(
            &threads[i],
            NULL,
            reader,
            &data[i]
        );

        start += length;
    }

    for (int i = 0; i < T; i++) {
        pthread_join(threads[i], NULL);
    }

    close(fd);

    return 0;
}
