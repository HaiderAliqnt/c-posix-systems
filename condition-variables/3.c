
#include <stdio.h>
#include <pthread.h>

pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t cond = PTHREAD_COND_INITIALIZER;

int flag = 0;

void *thread_A(void *arg) {

    pthread_mutex_lock(&mutex);

    printf("A\n");

    flag = 1;

    pthread_cond_signal(&cond);

    pthread_mutex_unlock(&mutex);

    return NULL;
}

void *thread_B(void *arg) {

    pthread_mutex_lock(&mutex);

    while (flag == 0) {
        pthread_cond_wait(&cond, &mutex);
    }

    printf("B\n");

    pthread_mutex_unlock(&mutex);

    return NULL;
}

int main() {

    pthread_t A, B;

    pthread_create(&B, NULL, thread_B, NULL);
    pthread_create(&A, NULL, thread_A, NULL);

    pthread_join(A, NULL);
    pthread_join(B, NULL);

    pthread_mutex_destroy(&mutex);
    pthread_cond_destroy(&cond);

    return 0;
}
