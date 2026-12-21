
#define _POSIX_C_SOURCE 200112L

#include <stdio.h>
#include <pthread.h>

#define N 8

pthread_barrier_t barrier;

int data[2][N] = {
    {1, 2, 3, 4, 5, 6, 7, 8},
    {0}
};

void *prefix_sum(void *arg) {

    int id = *(int *)arg;

    for (int step = 0; step < 3; step++) {

        int offset = 1 << step;

        int src = step % 2;
        int dst = 1 - src;

        if (id >= offset) {

            data[dst][id] =
                data[src][id] +
                data[src][id - offset];

        } else {

            data[dst][id] = data[src][id];

        }

        // Everyone must finish writing before
        // the next step reads the results.
        pthread_barrier_wait(&barrier);
    }

    return NULL;
}

int main() {

    pthread_t threads[N];
    int ids[N];

    pthread_barrier_init(&barrier, NULL, N);

    for (int i = 0; i < N; i++) {

        ids[i] = i;

        pthread_create(
            &threads[i],
            NULL,
            prefix_sum,
            &ids[i]
        );
    }

    for (int i = 0; i < N; i++) {
        pthread_join(threads[i], NULL);
    }

    int result_index = 3 % 2;

    printf("Prefix sum:\n");

    for (int i = 0; i < N; i++) {
        printf("%d ", data[result_index][i]);
    }

    printf("\n");

    pthread_barrier_destroy(&barrier);

    return 0;
}
