#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>


int max;
int counter = 0;
pthread_mutex_t lock;

void* mythread(void* c){
    char x = *(char*)c;
    if(x == 'A'){
        for(int i = 0; i < max; i++){
            pthread_mutex_lock(&lock);
            counter = counter + 1;
            pthread_mutex_unlock(&lock);
        }
        
    }
    else if(x == 'B'){
        for(int i = 0; i < max; i++){
            pthread_mutex_lock(&lock);
            counter = counter + 1;
            pthread_mutex_unlock(&lock);
        }
    }
    return NULL;
}


int main(int argc, char* argv[]){
    if(argc != 2){
        return 1;
    }
    pthread_mutex_init(&lock, NULL);
    max = atoi(argv[1]);
    pthread_t p1, p2;

    printf("main begin counter = %d, %p \n", counter, (void*)&counter);

    pthread_create(&p1, NULL, mythread, "A");
    pthread_create(&p2, NULL, mythread, "B");

    pthread_join(p1, NULL);
    pthread_join(p2, NULL);
    pthread_mutex_destroy(&lock);
    printf("main done: counter = %d \n should be %d \n", counter, max *2);
    return 0;
}