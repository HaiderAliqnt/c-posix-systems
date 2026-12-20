#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>

#define ITERATIONS 1000000

int counter = 0 ;

pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;

void * fn( void * argv ){

    // for(int i = 0 ; i < ITERATIONS ; i++){ //THIS WOULD CAUSE RACE CONDITION SINCE COUNTER++ IS NOT AN ATOMIC OPERATION A THREAD CAN INTERRUPT IN BW
    //     counter++;
    // }
    for(int i = 0 ; i < ITERATIONS ;i++){ //the locks make it an atomic operation now race condition will not occur
        pthread_mutex_lock(&lock);
            counter++;
        pthread_mutex_unlock(&lock);
    }

}



int main(){

    pthread_t t1;
    pthread_t t2;

    pthread_create(&t1 , NULL , fn ,NULL);
    pthread_create(&t2 , NULL ,fn ,NULL);

    pthread_join(t1,NULL);
    pthread_join(t2,NULL);

    printf("The final counter value is : %d\n" , counter);


    return 0;
}