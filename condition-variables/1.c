#include <pthread.h>
#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>


#define BUFFERSIZE 5
#define TOTAL_ITEMS 10

pthread_cond_t not_full = PTHREAD_COND_INITIALIZER;
pthread_cond_t not_empty = PTHREAD_COND_INITIALIZER; 
pthread_mutex_t m1 = PTHREAD_MUTEX_INITIALIZER;

int buf[BUFFERSIZE];
int in = 0;
int out = 0;
int count = 0;

void * producer (void * arg){

    for(int i =0 ; i < TOTAL_ITEMS ; i++){
        
        pthread_mutex_lock(&m1);
            while (count == BUFFERSIZE){
                printf("buffer is full the producer will wait till the consumer signals not full\n");
                pthread_cond_wait(&not_full , &m1);
            }
            
            buf[in] = i;
            in = (i+1)%BUFFERSIZE;
            count++;
            printf("produced a value\n");
            pthread_cond_signal(&not_empty);
        pthread_mutex_unlock(&m1);
        usleep(100000);
    }
    return NULL;

}

void * consumer (void * arg){
    
    for(int i =0 ; i < TOTAL_ITEMS ; i++){
        
        pthread_mutex_lock(&m1);
            while (count == 0){
                printf("buffer is empty the consumer will wait till the producer signals not empty\n");
                pthread_cond_wait(&not_empty , &m1);
            }
            
            int item = buf[out];
            out = (out+1)%BUFFERSIZE;
            count--;
            printf("consumed a value\n");
            pthread_cond_signal(&not_full);
        pthread_mutex_unlock(&m1);
        usleep(250000);
    }
    return NULL;
}



int main(int argc , char*argv[]){

    pthread_t prod_thread , cons_thread;

    pthread_create(&prod_thread ,NULL,producer ,NULL);
    pthread_create(&cons_thread ,NULL,consumer,NULL);

    pthread_join(prod_thread, NULL);
    pthread_join(cons_thread, NULL);

    printf("All items produced and consumed!\n");



    return 0;
}