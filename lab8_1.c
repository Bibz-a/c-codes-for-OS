#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>

void *myThreadFun(void *vargp){ //??
    sleep(1);
    printf("Printing smtg \n");
    return NULL;
}

itn main(){
    pthread_id thread_id;
    printf("Before thread \n");
    pthread_create(&thread_id, NULL, myThreadFun, NULL ); //where to store id, attributes, which func, 
q                                                         //arguments to function    
    pthread_join(thread_id, NULL); //where return value goes -> (void**)&result
    printf("After thread completes \n");
    eixt(0);         
    return 0;
}