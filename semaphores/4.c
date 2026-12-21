
#include <stdio.h>
#include <pthread.h>
#include <semaphore.h>

sem_t sem;

void *thread_A(void *arg) {

    printf("Thread A: Starting\n");

    printf("Thread A: Doing work...\n");

    printf("Thread A: Finished\n");

    sem_post(&sem);

    return NULL;
}

void *thread_B(void *arg) {

    sem_wait(&sem);

    printf("Thread B: Starting after A finished\n");

    printf("Thread B: Doing work...\n");

    printf("Thread B: Finished\n");

    return NULL;
}

int main() {

    pthread_t A, B;

    sem_init(&sem, 0, 0);

    pthread_create(&B, NULL, thread_B, NULL);
    pthread_create(&A, NULL, thread_A, NULL);

    pthread_join(A, NULL);
    pthread_join(B, NULL);

    sem_destroy(&sem);

    return 0;
}
