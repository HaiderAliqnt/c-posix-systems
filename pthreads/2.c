#include <stdio.h>
#include <pthread.h>
#include <stdlib.h>

typedef struct{
    int index;
}thread_data;

void * fn (void * arg){

    int num = *(int*)(arg);

    int * result = malloc(sizeof(int));

    *result = num * num ;

    return result;

}



int main(int argc , char*argv[]) {
    
    pthread_t thread;
    void * thread_return;
    int number = 7 ;
    int pc = pthread_create(&thread , NULL , fn ,&number);
    if (pc != 0){
        perror("error creating thread\n");
    }

    pthread_join(thread , &thread_return);

    if(thread_return != NULL){
        int * ans = (int*)thread_return;
        printf("\n%d squared is %d\n" , number , *ans);
        free(ans);
    }


}   