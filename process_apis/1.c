#include <sys/wait.h>
#include <sys/types.h>
#include <unistd.h>
#include <stdio.h>

int main( int argc , char *argv[]){


    int rc = fork();

    if(rc == 0){
        printf("\nThe pid value for this child is: %d" , getpid());
        printf("\nThe pid value for the parent is:%d"  , getppid());
    }
    else{
        int status;
        waitpid(rc , &status , 0);
        if(WIFEXITED(status)){
            printf("\nchild exited with code %d\n" , status);
        }
    }



    return 0;
}