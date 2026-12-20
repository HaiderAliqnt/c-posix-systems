#include <stdlib.h>
#include <pthread.h>
#include <stdio.h>

#define T 4
#define N 8

typedef struct {
    int * array_ptr;
    int start , end;
    int partial_total;
}thread_data;


void * sum_partials (void * arg){

    
    thread_data * data = (thread_data*)(arg);

    data->partial_total = 0;
    
    for (int i  = data->start ; i <= data->end; i++){
        data->partial_total += data->array_ptr[i];
    }



}



int main(int argc , char * argv[]){

    pthread_t threads[T];
    thread_data thread_data[T];
    int grand_total = 0;
    void * result; 
    int base_chunk = N/T;
    int array[N] = {1,2,3,4,5,6,7,8}; 

    for (int i = 0 ; i < T ; i++){
        
        thread_data[i].start = i * base_chunk;
        thread_data[i].end = ((i + 1) *base_chunk ) -1;
        thread_data[i].array_ptr = array;
        pthread_create(&threads[i], NULL , sum_partials ,&thread_data[i]);

    }

    for (int i= 0 ; i < T ; i++){
        
        pthread_join(threads[i] , &result);
        
    }

    for (int i= 0 ; i < T ; i++){
        
        grand_total += thread_data[i].partial_total;

    }

    printf("the grand total is %d \n" , grand_total);

    return 0;

}