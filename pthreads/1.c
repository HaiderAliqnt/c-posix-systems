#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUMTHREADS 4


typedef struct {
    int thread_id;
}Thread_data;


void * fn (void *arg){

    Thread_data * data = (Thread_data*)(arg);

    printf("The id for this thread is : %d \n" ,data->thread_id );

}





int main (int argc , char * argv[]){

    pthread_t threads[NUMTHREADS]; 
    Thread_data thread_data[NUMTHREADS];

    for(int i = 0 ; i < NUMTHREADS ; i++){
        
        thread_data[i].thread_id = i + 1;
        
        pthread_create(&threads[i] , NULL , fn , &thread_data[i]);
    }    

    for(int i = 0 ; i < NUMTHREADS ; i++){
        
        pthread_join(threads[i] , NULL );
        
    }   




    return 0;
}