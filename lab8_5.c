#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_THREADS 4

int size_arr = 100;

typedef struct data{
    int thread;
    int *arr;
} data;

void* partsum(void* p){
    data* ptr = (data*)p;
    int n = ptr->thread;

    // work out which 25 items belong to this thread
    int items = size_arr / NUM_THREADS;   // 100 / 4 = 25
    int start = n * items;
    int end = start + items;

    int* sum = malloc(sizeof(int));
    *sum = 0;

    for(int i = start; i < end; i++){
        *sum = *sum + ptr->arr[i];
    }

    printf("The sum from thread %d is %d\n", n, *sum);
    pthread_exit(sum);
}

int main(){
    // create the array
    int* my_arr = calloc(size_arr, sizeof(int));
    for(int i = 0; i < size_arr; i++){
        my_arr[i] = i + 1;
    }

    data thread_data[NUM_THREADS];
    pthread_t tid[NUM_THREADS];

    // start all 4 threads
    for(int i = 0; i < NUM_THREADS; i++){
        thread_data[i].thread = i;
        thread_data[i].arr = my_arr;
        pthread_create(&tid[i], NULL, partsum, &thread_data[i]);
    }

    // wait for each thread and add its answer to the total
    int totalsum = 0;
    for(int i = 0; i < NUM_THREADS; i++){
        int* result;
        pthread_join(tid[i], (void**)&result);
        totalsum = totalsum + *result;
        free(result);
    }

    printf("The total sum is %d\n", totalsum);

    free(my_arr);
    return 0;
}