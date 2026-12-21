
#include <stdio.h>
#include <pthread.h>
#include <semaphore.h>

sem_t a_done;
sem_t b_done;

void *thread_A(void *arg) {

    printf("A: Performing first task\n");

    sem_post(&a_done);

    sem_wait(&b_done);

    printf("A: B has reached the rendezvous. Continuing...\n");

    return NULL;
}

void *thread_B(void *arg) {

    printf("B: Performing first task\n");

    sem_post(&b_done);

    sem_wait(&a_done);

    printf("B: A has reached the rendezvous. Continuing...\n");

    return NULL;
}

int main() {

    pthread_t A, B;

    sem_init(&a_done, 0, 0);
    sem_init(&b_done, 0, 0);

    pthread_create(&A, NULL, thread_A, NULL);
    pthread_create(&B, NULL, thread_B, NULL);

    pthread_join(A, NULL);
    pthread_join(B, NULL);

    sem_destroy(&a_done);
    sem_destroy(&b_done);

    return 0;
}
