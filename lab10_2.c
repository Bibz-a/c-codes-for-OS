#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#define THREAD_COUNT 10

pthread_mutex_t lock;

void* thread_func(){
    
    
    pthread_mutex_lock(&lock);
    static int serial = 0;
    printf("Thread running! : seraial: %d \n", serial);
    serial = serial + 1;
    pthread_mutex_unlock(&lock);

    return NULL;
}
int main(){
    pthread_t pt[THREAD_COUNT];
    pthread_mutex_init(&lock, NULL);
    for(int i = 0; i < THREAD_COUNT ; i++){
        pthread_create(&pt[i], NULL, thread_func, NULL);
    }
    for(int i = 0; i < THREAD_COUNT ; i++){
        pthread_join(pt[i], NULL);
    }
    pthread_mutex_destroy(&lock);
    return 0;
}