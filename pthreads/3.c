#include <stdlib.h>
#include <pthread.h>
#include <stdio.h>
#define T 4

typedef struct {
    int * array_ptr;
    int start , end;
    int partial_total;
}thread_data;







int main(int argc , char * argv[]){

    pthread_t threads[T];
}