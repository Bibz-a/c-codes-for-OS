#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

typedef struct i{
    int b;
    int e;
} i;
void* thread_func(void* args){
    i y = *(i*)args;
    int result = 1;                    // start at 1, not 0
        for(int j = 0; j < y.e; j++)
        result = result * y.b;
    
    printf("Base: %d, exp %d, result %d \n", y.b, y.e, result );

    return NULL;
}
int main(){
    i struct_arr[3];
    for(int i = 0; i < 3; i++){
        struct_arr[i].b = i + 1;
        struct_arr[i].e = i;
    }
    pthread_t pt[3];
    for(int i = 0; i < 3; i++){
       pthread_create(&pt[i], NULL, thread_func, &struct_arr[i]);
    }

    for(int i = 0; i < 3; i++){
       pthread_join(pt[i], NULL);
    }


    return 0;
}