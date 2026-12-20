#include <stdlib.h>
#include <stdio.h>
#include <pthread.h>
#include <unistd.h>

//TO solve deadlock I have implemented order locking here ...both functions will have the same order of locked mutex

pthread_mutex_t mutex1 = PTHREAD_MUTEX_INITIALIZER;
pthread_mutex_t mutex2 = PTHREAD_MUTEX_INITIALIZER;

void * fn1 ( void * arg ){

    pthread_mutex_lock(&mutex1);
    printf("thread 1 has acquired mutex1\n");

    sleep(1);

    pthread_mutex_lock(&mutex2);
    printf("thread 2 has acquired mutex2\n");

    pthread_mutex_unlock(&mutex1);
    pthread_mutex_unlock(&mutex2);

    return NULL;
}

void * fn2 ( void * arg ){

    pthread_mutex_lock(&mutex1);
    printf("thread 2 has acquired mutex1\n");

    sleep(1);

    pthread_mutex_lock(&mutex2);
    printf("thread 2 has acquired mutex2\n");

    pthread_mutex_unlock(&mutex1);
    pthread_mutex_unlock(&mutex2);

    return NULL;
}






int main(int argc , char *argv[]){


    pthread_t t1;
    pthread_t t2;

    pthread_create(&t1 , NULL , fn1 ,NULL);
    pthread_create(&t2 , NULL, fn2 ,NULL);

    pthread_join(t1 ,NULL);
    pthread_join(t2,NULL);


    printf("FINISHED");


    return 0;

}