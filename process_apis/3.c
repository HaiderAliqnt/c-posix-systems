#include <stdint.h>
#include <stdlib.h>
#include <stdio.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

static int global_counter = 0 ;

int main(int argc , char*argv[]){


    pid_t pid = fork();

    if(pid==0){
        
        global_counter++;
        printf("The child has incremented the global counter with new value : %d \n" , global_counter);

    }
    else{

        int status;
        waitpid(pid , &status , 0);
        if(WIFEXITED(status)){
            printf("\nThe child has exited with status %d" , WEXITSTATUS(status));
            printf("\nThe parent's global counter is: %d\n" , global_counter);
        }

    }


    return 0;
}