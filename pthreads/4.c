#include <stdint.h>
#include <stdlib.h>
#include <pthread.h>
#include <stdio.h>


#define T 4
#define N 8

typedef struct{
    int start ,end;
    int  * array;
    int temp_max;
}thread_data;

void * find_temp_max( void * arg ){

    thread_data * data = (thread_data*)(arg);
    data->temp_max = 0;

    for (int i = data->start ; i <= data->end ; i++){
        if (data->array[i] > data->temp_max){
            data->temp_max = data->array[i];
        } 
    }


}





int main ( int argc , char * argv[]){

    pthread_t threads[T];
    thread_data data[T];
    int base_chunk = N/T;
    int array[N] = {12, 45, 3, 89, 23, 67, 91, 10}; 
    void * result;
    int grand_max = 0 ;

    for(int i = 0 ; i < T; i++){
        data[i].array = array;
        data[i].start = i * base_chunk;
        data[i].end = ((i+1)*base_chunk)-1;
        pthread_create(&threads[i] , NULL , find_temp_max , &data[i]);
    }

    for(int i = 0 ; i < T ; i++){
        pthread_join(threads[i] ,&result);
    }

    for(int i = 0 ; i < T ; i++){
        if(data[i].temp_max > grand_max){
            grand_max = data[i].temp_max;
        } 
    }


    printf("the max is %d\n",grand_max);


    return 0;
}