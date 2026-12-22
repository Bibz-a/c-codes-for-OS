#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
//race condition makes the output weird


int g = 0;   // global: shared by all threads

void *myThreadFun(void *vargp)
{
    int *myid = (int *)vargp;
    static int s = 0;
    ++s; ++g;
    printf("Thread ID: %d, Static: %d, Global: %d\n", *myid, ++s, ++g);
    return NULL;   // FIXED: was missing
}

void *myThreadFun1(void *vargp)
{
    int *myid = (int *)vargp;
    static int s = 0;
    ++s; ++g;
    printf("Thread ID: %d, Static: %d, Global: %d\n", *myid, ++s, ++g);
    return NULL;   // FIXED: was missing
}

int main()
{
    int i;
    pthread_t tid;

    for (i = 0; i < 3; i++)
        pthread_create(&tid, NULL, myThreadFun, (void *)&tid);
    for (i = 0; i < 3; i++)
        pthread_create(&tid, NULL, myThreadFun1, (void *)&tid);

    pthread_exit(NULL);
    return 0;
}