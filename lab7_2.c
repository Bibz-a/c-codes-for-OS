#include <sys/types.h>
#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>
#include <sys/wait.h>


int main(){


    fork();
    fork(); 
    printf("x \n");
    //n^2 = 2^2 = 4
    return 0;
}