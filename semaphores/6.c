
#include <stdio.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

#define N 5

sem_t forks[N];
sem_t room;

void *philosopher(void *arg) {

    int id = *(int *)arg;

    int left = id;
    int right = (id + 1) % N;

    // Enter the room
    sem_wait(&room);

    // Pick up left fork
    sem_wait(&forks[left]);

    printf("Philosopher %d picked left fork\n", id);

    // Pick up right fork
    sem_wait(&forks[right]);

    printf("Philosopher %d picked right fork\n", id);

    // Eating
    printf("Philosopher %d is eating\n", id);

    sleep(1);

    // Put down right fork
    sem_post(&forks[right]);

    // Put down left fork
    sem_post(&forks[left]);

    printf("Philosopher %d finished eating\n", id);

    // Leave the room
    sem_post(&room);

    return NULL;
}

int main() {

    pthread_t threads[N];
    int ids[N];

    sem_init(&room, 0, 4);

    for (int i = 0; i < N; i++) {

        sem_init(&forks[i], 0, 1);

    }

    for (int i = 0; i < N; i++) {

        ids[i] = i;

        pthread_create(
            &threads[i],
            NULL,
            philosopher,
            &ids[i]
        );
    }

    for (int i = 0; i < N; i++) {

        pthread_join(threads[i], NULL);

    }

    sem_destroy(&room);

    for (int i = 0; i < N; i++) {
        sem_destroy(&forks[i]);
    }

    return 0;
}
