#include <stdint.h>
#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/types.h>

int main(int argc , char * argv[]){

    int fd[2];
    pipe (fd);
    int status;
    // argv[] = {"ls" , "wc -l"};
    
    pid_t pid1 = fork();
    if(pid1 == 0){
        dup2(fd[1] , STDOUT_FILENO);
        close(fd[0]); //reading end closed
        close(fd[1]); //writing end closed as well since it has been duplicated
        char * argv[] = {"ls" , NULL};
        execvp(argv[0] , argv);
        perror("execvp\n");
    }

    pid_t pid2 = fork();
    if(pid2 == 0){
        dup2(fd[0] , STDIN_FILENO);
        close(fd[1]);
        close(fd[0]);
        char * argv[] = {"wc" , "-l",NULL};
        execvp(argv[0] , argv);
        perror("execvp\n");
    }
    
    close(fd[1]);
    close(fd[0]);
    
    waitpid(pid1 , &status , 0);
    waitpid(pid2 , &status , 0);

   
  

    if(WIFEXITED (status)){
        printf("child exited with status %d\n" , WEXITSTATUS(status));
    }

}