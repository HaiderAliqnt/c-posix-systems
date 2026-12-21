
#include <stdio.h>
#include <pthread.h>

#define N 5

pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t cond = PTHREAD_COND_INITIALIZER;

int start = 0;

void *worker(void *arg) {

    int id = *(int *)arg;

    pthread_mutex_lock(&mutex);

    while (start == 0) {
        pthread_cond_wait(&cond, &mutex);
    }

    printf("Thread %d released!\n", id);

    pthread_mutex_unlock(&mutex);

    return NULL;
}

int main() {

    pthread_t threads[N];
    int ids[N];

    for (int i = 0; i < N; i++) {

        ids[i] = i + 1;

        pthread_create(
            &threads[i],
            NULL,
            worker,
            &ids[i]
        );
    }

    // Give workers time to reach the wait.
    // Correctness does not depend on this delay.
    
    pthread_mutex_lock(&mutex);

    start = 1;

    pthread_cond_broadcast(&cond);

    pthread_mutex_unlock(&mutex);

    for (int i = 0; i < N; i++) {
        pthread_join(threads[i], NULL);
    }

    pthread_mutex_destroy(&mutex);
    pthread_cond_destroy(&cond);

    return 0;
}
