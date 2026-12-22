#include <sys/types.h>
#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>
#include <sys/wait.h>

int main()
{
    pid_t pid = fork();
    if(pid < 0){
        return -1;
    }
    if(pid == 0){
        sleep(3);
        printf("Child done \n");
    }
    if(pid > 0){
        printf("parent waiting...\n");
        wait(NULL);
        printf("Parent done \n");
    }
    return 0;
}