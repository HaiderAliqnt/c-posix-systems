
#include <stdio.h>
#include <pthread.h>

pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t cond = PTHREAD_COND_INITIALIZER;

int turn = 0;
int number = 1;

void *thread_A(void *arg) {

    while (1) {

        pthread_mutex_lock(&mutex);

        while (turn != 0 && number <= 10) {
            pthread_cond_wait(&cond, &mutex);
        }

        if (number > 10) {
            pthread_cond_broadcast(&cond);
            pthread_mutex_unlock(&mutex);
            break;
        }

        printf("Thread A: %d\n", number);

        number++;

        turn = 1;

        pthread_cond_signal(&cond);

        pthread_mutex_unlock(&mutex);
    }

    return NULL;
}

void *thread_B(void *arg) {

    while (1) {

        pthread_mutex_lock(&mutex);

        while (turn != 1 && number <= 10) {
            pthread_cond_wait(&cond, &mutex);
        }

        if (number > 10) {
            pthread_cond_broadcast(&cond);
            pthread_mutex_unlock(&mutex);
            break;
        }

        printf("Thread B: %d\n", number);

        number++;

        turn = 0;

        pthread_cond_signal(&cond);

        pthread_mutex_unlock(&mutex);
    }

    return NULL;
}

int main() {

    pthread_t A, B;

    pthread_create(&A, NULL, thread_A, NULL);
    pthread_create(&B, NULL, thread_B, NULL);

    pthread_join(A, NULL);
    pthread_join(B, NULL);

    pthread_mutex_destroy(&mutex);
    pthread_cond_destroy(&cond);

    return 0;
}
