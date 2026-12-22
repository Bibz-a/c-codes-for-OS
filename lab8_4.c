#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

int global_sum = 0;
typedef struct data{
    int start;
    int end;
    int* arr;
} data;

void* thread_func(void* x){
    data y = *(data*)x;                  // this thread's own struct

    int* partial_sum = malloc(sizeof(int));
    *partial_sum = 0;                    // FIX 2

    for(int i = y.start; i < y.end; i++){    // FIX 1: no j loop
        *partial_sum = *partial_sum + y.arr[i];
    }

    pthread_exit(partial_sum);
}

int main(){
    //create an array
    int* darr = calloc(40, sizeof(int));
    for(int i = 0; i < 40; i++){
        darr[i] = i + 1;
    }
    data ptd[4];
    pthread_t pt[4];
    for(int i = 0; i < 4; i++){
        ptd[i].arr = darr;
        ptd[i].start = i * 10;
        ptd[i].end = ptd[i].start + 10;
        pthread_create(&pt[i], NULL, thread_func, &ptd[i]);
    }
    
    int* result;
    for(int i = 0; i < 4; i++){
        pthread_join(pt[i], (void**)&result);
        printf("Threads partial sum - %lu - %d \n", pt[i], *result);
        global_sum = global_sum + *result;
    }

    printf("final sum: %d \n", global_sum);
    return 0;
}