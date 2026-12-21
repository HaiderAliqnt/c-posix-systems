
#define _POSIX_C_SOURCE 200112L

#include <stdio.h>
#include <pthread.h>
#include <unistd.h>

#define N 4

pthread_barrier_t barrier;

void *worker(void *arg) {

    int id = *(int *)arg;

    printf("Thread %d: Phase 1 started\n", id);

    sleep(id % 3 + 1);

    printf("Thread %d: Phase 1 finished\n", id);

    // Wait for all threads
    pthread_barrier_wait(&barrier);

    printf("Thread %d: Phase 2 started\n", id);

    return NULL;
}

int main() {

    pthread_t threads[N];
    int ids[N];

    pthread_barrier_init(&barrier, NULL, N);

    for (int i = 0; i < N; i++) {

        ids[i] = i + 1;

        pthread_create(
            &threads[i],
            NULL,
            worker,
            &ids[i]
        );
    }

    for (int i = 0; i < N; i++) {
        pthread_join(threads[i], NULL);
    }

    pthread_barrier_destroy(&barrier);

    return 0;
}
