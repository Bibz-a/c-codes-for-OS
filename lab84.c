#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>

int size_arr = 100;

typedef struct data{
    int thread;
    int *arr;
} data;

void* halfsum(void* p){
    data* ptr = (data*)p;

    int n = ptr->thread;
    int* half_sum = (int*)malloc(sizeof(int));
    *half_sum = 0;

    if(n == 0){
        //first thread
        for(int i = 0; i < size_arr /2; i++){
            *half_sum = *half_sum + ptr->arr[i];
        }
    }
    else if (n == 1){
        //second thread
        for(int i = size_arr/2; i < size_arr; i++){
            *half_sum = *half_sum + ptr->arr[i];
        }
    }

    pthread_exit(half_sum);
}


int main(){
    //create the array
    int* my_arr = calloc(size_arr, sizeof(int));
    for(int i = 0; i < size_arr; i++){
        my_arr[i] = i + 1;
    }

    data thread_data[2]; //2 structs
    
    thread_data[0].thread = 0;
    thread_data[0].arr = my_arr;
    thread_data[1].thread = 1;
    thread_data[1].arr = my_arr;

    pthread_t tid[2];
    pthread_create(&tid[0], NULL, halfsum, &thread_data[0]);
    pthread_create(&tid[1], NULL, halfsum, &thread_data[1]);

    int* firsthalf;
    int* secondhalf;

    pthread_join(tid[0], (void**)&firsthalf);
    pthread_join(tid[1], (void**)&secondhalf);

    int totalsum = *firsthalf + *secondhalf;


    printf("total sum: %d \n", totalsum);



    return 0;
}

