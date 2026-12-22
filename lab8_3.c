#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>

typedef struct data{
    int* arr;
    int thread_num; // 0 or 1 first half or second half
} data;

int arrSize = 10;

void* halfSum(void *p){

    data* ptr = (data*)p;
    int n = ptr->thread_num;

    int* thread_sum = (int*)malloc(sizeof(int));
    *thread_sum = 0;

    if(n == 0){
        for(int i = 0; i < arrSize/2; i++){
            thread_sum[0] = thread_sum[0] + ptr->arr[i];
        }
    }
    else{
        for(int i = arrSize/2; i < arrSize; i++){
            thread_sum[0] = thread_sum[0] + ptr->arr[i];
        }
    }

    pthread_exit(thread_sum); //return val
}

int main(){

    int* int_arr = calloc(arrSize, sizeof(int));

    for(int i = 0;  i < arrSize; i++){
        int_arr[i] =  i+1;
    }

    data thread_data[2]; //2 structs

    thread_data[0].thread_num = 0;
    thread_data[0].arr = int_arr;
    thread_data[1].thread_num = 1;
    thread_data[1].arr = int_arr;

    pthread_t tid[2];
    pthread_create(&tid[0], NULL, halfSum, &thread_data[0]);
    pthread_create(&tid[1], NULL, halfSum, &thread_data[1]);

    int *firstHalfsum;
    int *secondHalfsum;

    pthread_join(tid[0], (void **)&firstHalfsum);
    pthread_join(tid[1], (void **)&secondHalfsum);


     printf("First half sum  = %d\n", *firstHalfsum);
    printf("Second half sum = %d\n", *secondHalfsum);
    printf("Whole array sum = %d\n", *firstHalfsum + *secondHalfsum);

    // Release the heap memory
    free(firstHalfsum);
    free(secondHalfsum);
    free(int_arr);



    return 0;
}