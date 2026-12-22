#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <pthread.h>
#define NUMTHREADS 5
pthread_barrier_t barrier;


void *thread_function(void *arg){
    int id = *(int *)arg;
    printf("Thread %d phase 1 completed. \n", id);
    pthread_barrier_wait(&barrier);
    printf("Thread %d phase 2 completed. \n", id);
    pthread_barrier_wait(&barrier);
    printf("Thread %d phase 3 completed. \n", id);
    return NULL;
}
int main(){
    pthread_t t[NUMTHREADS];
    int thread_id[NUMTHREADS];
    if (pthread_barrier_init(&barrier, NULL, NUMTHREADS) != 0)
    {
        perror("Could not create a barrier");
        exit(EXIT_FAILURE);
    }
    //creating threads
    for(int i = 0; i < NUMTHREADS; i++){
        thread_id[i] = i;
        int res = pthread_create(&t[i], NULL, thread_function, &thread_id[i]);
    if (res != 0)
    {
        perror("Thread creation failed");
        exit(EXIT_FAILURE);
    }
    }
    //wait for all threads
    for (int i = 0; i < NUMTHREADS; i++)
    {
        pthread_join(t[i], NULL);
    }
    pthread_barrier_destroy(&barrier);
    return 0;
}