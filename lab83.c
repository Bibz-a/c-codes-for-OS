#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

int counter = 0;
void* myfunc(void* x){
    int num = *(int*)x;
    int y = num;
    ++counter;
    printf("new counter value: %d, local var %d \n", counter, y);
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

    printf("counter = %d \n", counter);
    return 0;
}