#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <pthread.h>

pthread_barrier_t barrier;
pthread_mutex_t lock;
pthread_cond_t cond;

int array[3];
int item_count = 0;
void* producer(){
    int num = 0;
    while(1){
        sleep(1);
        if(item_count < 3){
            pthread_mutex_lock(&lock);
            array[item_count] = num;
            item_count++;
            
            num++;
        }

        if(item_count == 3){
            pthread_cond_signal(&cond);
        }

        pthread_mutex_unlock(&lock);

    }
    return NULL;
}
void* consumer(void* arg){
    
    while(1){
        pthread_mutex_lock(&lock);
        while(item_count < 3){
            printf("Waiting for consumer \n");
            pthread_cond_wait(&cond, &lock);
        }

        int sum = 0;
        printf("Consumer reciverd \n");
        for(int i = 0; i < 3; i++){
            sum+=arr[i];
        }

        item_count = 0;
        pthread_mutex_unlock(&lock);

    }
    return NULL;
}
int main(){
   
    return 0;
}