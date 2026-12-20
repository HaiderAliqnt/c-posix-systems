#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>

#define MAX 100

pthread_mutex_t mutex1 = PTHREAD_MUTEX_INITIALIZER; //one mutex for one shared data structure


int stack[MAX];
int top = -1;

int pop(){
    if(top == -1){
        printf("Nothing to pop\n");
    }

    pthread_mutex_lock(&mutex1);
        int pop_val = stack[top]; 
        top--;
    pthread_mutex_unlock(&mutex1);
    return pop_val;
}

void push(int val){
    
    if(top == MAX-1){
        printf("No place to push\n");
    }
    pthread_mutex_lock(&mutex1);
        stack[top] = val;
        top++;
    pthread_mutex_unlock(&mutex1);
}
void *push_thread( void * arg ){

    push(3);
    printf("pushed 3\n");
    push(4);
    printf("pushed 4\n");
    push(5);
    printf("pushed 5\n");

    return NULL;

}

void *pop_thread( void * arg ){

    pop();
    printf("popped 5\n");
    pop();
    printf("popped 4\n");
    return NULL;

}

int main (int argc , char *argv[]){

    pthread_t t1;
    pthread_t t2;

    pthread_create(&t1 , NULL ,push_thread ,NULL);
    pthread_create(&t2 , NULL , pop_thread , NULL);

    pthread_join(t1 ,NULL);
    pthread_join(t2,NULL);


    printf("finished\n");

    return 0;
}