#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

#define BUFFER_SIZE 5
#define NUM_PRODUCERS 3
#define NUM_CONSUMERS 2
#define ITEMS_PER_PRODUCER 4
#define POISON_PILL -1

int buffer[BUFFER_SIZE];
int count = 0;
int in = 0;
int out = 0;

pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t not_full = PTHREAD_COND_INITIALIZER;
pthread_cond_t not_empty = PTHREAD_COND_INITIALIZER;

// Helper function to safely push an item into the buffer
void enqueue(int item) {
    pthread_mutex_lock(&mutex);
    while (count == BUFFER_SIZE) {
        pthread_cond_wait(&not_full, &mutex);
    }
    buffer[in] = item;
    in = (in + 1) % BUFFER_SIZE;
    count++;
    pthread_cond_signal(&not_empty);
    pthread_mutex_unlock(&mutex);
}

// Helper function to safely pop an item from the buffer
int dequeue() {
    pthread_mutex_lock(&mutex);
    while (count == 0) {
        pthread_cond_wait(&not_empty, &mutex);
    }
    int item = buffer[out];
    out = (out + 1) % BUFFER_SIZE;
    count--;
    pthread_cond_signal(&not_full);
    pthread_mutex_unlock(&mutex);
    return item;
}

void* producer(void* arg) {
    int id = *(int*)arg;
    free(arg);

    for (int i = 1; i <= ITEMS_PER_PRODUCER; i++) {
        int item = id * 100 + i; // e.g., Producer 1 makes 101, 102...
        enqueue(item);
        printf("[Producer %d] Produced: %d\n", id, item);
        usleep(100000);
    }
    return NULL;
}

void* consumer(void* arg) {
    int id = *(int*)arg;
    free(arg);

    while (1) {
        int item = dequeue();
        if (item == POISON_PILL) {
            printf("[Consumer %d] Received stop signal. Exiting.\n", id);
            break;
        }
        printf("  [Consumer %d] Consumed: %d\n", id, item);
        usleep(150000);
    }
    return NULL;
}

int main() {
    pthread_t prods[NUM_PRODUCERS];
    pthread_t cons[NUM_CONSUMERS];

    // 1. Start all producers
    for (int i = 0; i < NUM_PRODUCERS; i++) {
        int* id = malloc(sizeof(int));
        *id = i + 1;
        pthread_create(&prods[i], NULL, producer, id);
    }

    // 2. Start all consumers
    for (int i = 0; i < NUM_CONSUMERS; i++) {
        int* id = malloc(sizeof(int));
        *id = i + 1;
        pthread_create(&cons[i], NULL, consumer, id);
    }

    // 3. Wait for all producers to finish their work
    for (int i = 0; i < NUM_PRODUCERS; i++) {
        pthread_join(prods[i], NULL);
    }

    // 4. Send one poison pill per consumer so each exits cleanly
    for (int i = 0; i < NUM_CONSUMERS; i++) {
        enqueue(POISON_PILL);
    }

    // 5. Wait for all consumers to finish
    for (int i = 0; i < NUM_CONSUMERS; i++) {
        pthread_join(cons[i], NULL);
    }

    printf("All producers and consumers finished cleanly!\n");
    return 0;
}