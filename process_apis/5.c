#include <stdint.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <sys/types.h>
#include <unistd.h>
#include <string.h>
#include <stdio.h>
#include <ctype.h>

int main(int argc , char * argv[]){


    int fd[2];
    pipe(fd);
    char buf[512];
    pid_t pid;

    pid = fork();

    if(pid == 0){
        close(fd[1]); //close the writing end
        size_t bytes_read = read(fd[0] , buf , sizeof(buf) ); //reads from the in kernel memory and puts into the buffer
        if(bytes_read > 0) {
            buf[bytes_read] = '\0';
            printf("Child received: %s\n", buf);
            for(int i =0 ; buf[i] != '\0' ; i++){
                buf[i] = toupper((unsigned char)(buf[i]));
            }
            printf("After capitalizing: %s\n", buf);
        }

        close (fd[0]); //close the reading end
        exit(0);
    }
    else {

        close(fd[0]); //close the writing end

        const char * message = "Hello child\n";

        write(fd[1] , message , strlen(message));

        close(fd[1]);
        wait(NULL);
    }

    

    return 0;
}