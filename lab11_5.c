#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <pthread.h>

pthread_barrier_t barrier;
pthread_cond_t cond;
pthread_mutex_t mutex;
void* func(void* arg){
    int id = *(int*)arg;
    printf("worker %d is processing \n", id);
    pthread_barrier_wait(&barrier);

    if(id == 0){
        pthread_mutex_lock(&mutex);
    workers_done = 1;
    pthread_cond_signal(&cond);
    pthread_mutex_unlock(&mutex);
    }
}

void *monitor(void *arg) {
    pthread_mutex_lock(&mutex);
    // Wait until a worker signals that all workers are done
    while (workers_done == 0) {
    pthread_cond_wait(&cond, &mutex);
    }
    printf("All workers finished, monitor woken up\n");
    pthread_mutex_unlock(&mutex);
return NULL;
}

int main(){
    pthread_t pi[4];
    int id[4];

    pthread_barrier_init(&barrier,NULL, 4);
    pthread_mutex_init(&mutex,NULL);
    pthread_cond_init(&cond, NULL);

    for(int i = 0; i < 4 ; i++){
        id[i] = i;
    }


    for(int i = 0; i < 4 ; i++){
        pthread_create(pi[i], NULL, func,&id[i]);
    }


    pthread_cond_destroy(&cond);
    pthread_barrier_destroy(&barrier);
    return 0;
}