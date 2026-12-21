
#define _POSIX_C_SOURCE 200112L

#include <stdio.h>
#include <pthread.h>
#include <unistd.h>

#define N 4
#define ROUNDS 5

pthread_barrier_t barrier;

void *worker(void *arg) {

    int id = *(int *)arg;

    for (int round = 1; round <= ROUNDS; round++) {

        printf("Thread %d: Starting round %d\n",
               id, round);

        sleep(id % 2);

        printf("Thread %d: Finished round %d\n",
               id, round);

        pthread_barrier_wait(&barrier);

        printf("Thread %d: Moving to next round\n", id);
    }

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
