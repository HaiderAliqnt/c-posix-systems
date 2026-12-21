
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>

#define T 5
#define ITERATIONS 5

int fd;

void *logger(void *arg) {

    int id = *(int *)arg;

    for (int i = 0; i < ITERATIONS; i++) {

        char message[100];

        int len = snprintf(
            message,
            sizeof(message),
            "Thread %d: Log entry %d\n",
            id,
            i + 1
        );

        if (write(fd, message, len) != len) {
            perror("write");
            return NULL;
        }
    }

    return NULL;
}

int main() {

    pthread_t threads[T];
    int ids[T];

    fd = open(
        "log.txt",
        O_WRONLY | O_CREAT | O_APPEND,
        0644
    );

    if (fd == -1) {
        perror("open");
        return 1;
    }

    for (int i = 0; i < T; i++) {

        ids[i] = i + 1;

        pthread_create(
            &threads[i],
            NULL,
            logger,
            &ids[i]
        );
    }

    for (int i = 0; i < T; i++) {
        pthread_join(threads[i], NULL);
    }

    close(fd);

    return 0;
}
