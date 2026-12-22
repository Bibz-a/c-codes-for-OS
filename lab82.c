#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>


void* myfunc(void* x){
    int num = *(int*)x;
    printf("Thread number %d is running \n", num);
    return NULL;
}
int main(){
    pthread_t pt[5];
    int ids[5];
    for(int i = 0; i < 5; i++){
        ids[i] = i;
        pthread_create(&pt[i], NULL, myfunc, &ids[i]);
    }

    for(int i = 0; i < 5; i++){
        pthread_join(pt[i], NULL);
    }

    return 0;
}