#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

void* threadfunc(void* x){
    
    printf("Hello from thread, my ID is: %lu \n", *(pthread_t*)x );
    return NULL;
}
int main(){
    pthread_t pt;
    printf("before creating the thread \n");
    pthread_t* args = &pt;
    pthread_create(&pt, NULL, threadfunc, args);
    pthread_join(pt, NULL);
    printf("after creating the thread \n");
    return 0;
}