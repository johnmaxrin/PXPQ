#include <stdio.h>
#include <pthread.h>
#include <math.h>
#include <unistd.h>
#include <stdlib.h>

void *printfunc(void *ptr);

int sharedData;
pthread_mutex_t lock;

int main()
{
    int iret[10];
    void *results;
    pthread_t threads2;

    sharedData = 0;
    pthread_mutex_init(&lock, NULL);
    iret[0] = pthread_create(&threads2, NULL, printfunc, NULL);

    for (int i = 0; i < 10; ++i)
    {
        sleep(0.5);
        pthread_mutex_lock(&lock);
        printf("Data:%d\n", sharedData);
        pthread_mutex_unlock(&lock);
    }

    pthread_join(threads2, &results);

    return 0;
}

void *printfunc(void *ptr)
{

    for (int i = 0; i < 1024*1024; ++i)
    {
        pthread_mutex_lock(&lock);
        sharedData++;
        pthread_mutex_unlock(&lock);
    }

    return NULL;
}