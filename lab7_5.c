#include <sys/types.h>
#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>
#include <sys/wait.h>


int main(){
    pid_t pid[3];
    int status;

    for(int i = 0; i < 3; i++){
        pid[i] = fork();

        if(pid[i] == 0){
            printf("Child pid: %d", getpid());
            exit(100+i);
        }
    }

    for(int i = 0; i < 3; i++){
        waitpid(pid[i], &status, 0);
        if(WIFEXITED(status)){
            printf("Parent: child's exit status was: %d \n", WEXITSTATUS(status));
        }
    }

    return 0;
}