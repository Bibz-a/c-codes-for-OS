#include <sys/types.h>
#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>
#include <sys/wait.h>


int main(){
    pid_t pid = fork();
    if(pid < 0){
        return 1;
    }
    if(pid == 0){
        printf("I am the child, PID = %d \n", getpid() );
        printf("My parent is: PID = %d \n", getppid());
        
    }
    else if(pid > 0){
        wait(NULL);
        printf("I am the parent, PID = %d \n", getpid() );
    }

    return 0;
}