
#include <stdio.h>
#include <pthread.h>
#include <semaphore.h>

#define T 4
#define ITERATIONS 1000000

sem_t sem;
int counter = 0;

void *increment(void *arg) {

    for (int i = 0; i < ITERATIONS; i++) {

        sem_wait(&sem);

        counter++;

        sem_post(&sem);
    }

    return NULL;
}

int main() {

    pthread_t threads[T];

    sem_init(&sem, 0, 1);

    for (int i = 0; i < T; i++) {
        pthread_create(&threads[i], NULL, increment, NULL);
    }

    for (int i = 0; i < T; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("Counter = %d\n", counter);

    sem_destroy(&sem);

    return 0;
}
