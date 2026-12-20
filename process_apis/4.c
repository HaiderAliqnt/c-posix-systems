#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/wait.h>


int main ( ){

    pid_t pid;
    
    
    pid = fork();

    if(pid == 0){
        char *argv[] = {"ls" , NULL};
        execvp(argv[0] , argv);
        perror("execvp\n");
        _exit(127);
    }
    else{
        int status;
        waitpid(pid , &status , 0);
        if(WIFEXITED(status)){
            printf("\nchild exited with status code %d\n" , WEXITSTATUS(status));
        }
    
    }



    




    
    return 0;
}