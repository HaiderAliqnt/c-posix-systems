#include <sys/wait.h>
#include <sys/types.h>
#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>

int main(int argc , char *argv[]){

    if(argc !=2 ){
        printf("\n incorrect usage kindly enter one arguement\n");
        exit(1);
    }

    int loops = atoi(argv[1]);
    int status;
    pid_t pid ;

    for (int i =0 ; i < loops ; i++){
        pid = fork();

        if(pid==0){
            printf("\n this is child number : %d , with pid : %d and parent id : %d\n"  , i , getpid(), getppid());
            exit(i+1);
        }

    }

 
    while(pid = waitpid(-1 , &status , 0) > 0){
        if (WIFEXITED(status)){
            printf("\nchild exited with status %d\n", WEXITSTATUS(status));
        }
    }
    
    printf("\nAll children have exited. Parent PID: %d\n", getpid());

}