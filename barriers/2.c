
#define _POSIX_C_SOURCE 200112L

#include <stdio.h>
#include <pthread.h>

#define N 4
#define ROUNDS 3

pthread_barrier_t barrier;

void *worker(void *arg) {

    int id = *(int *)arg;

    for (int round = 1; round <= ROUNDS; round++) {

        printf("Thread %d: Working on round %d\n",
               id, round);

        int result = pthread_barrier_wait(&barrier);

        if (result == PTHREAD_BARRIER_SERIAL_THREAD) {
            printf("=== Phase %d done ===\n", round);
        }

        // Ensure the phase-done message is printed
        // before any thread begins the next round.
        pthread_barrier_wait(&barrier);
    }

    return NULL;
}

int main() {

    pthread_t threads[N];
    int ids[N];

    pthread_barrier_init(&barrier, NULL, N);

    for (int i = 0; i < N; i++) {
        ids[i] = i + 1;
        pthread_create(&threads[i], NULL, worker, &ids[i]);
    }

    for (int i = 0; i < N; i++) {
        pthread_join(threads[i], NULL);
    }

    pthread_barrier_destroy(&barrier);

    return 0;
}
