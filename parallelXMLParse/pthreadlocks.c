#include<pthread.h>
#include<stdio.h>

pthread_mutex_t mutex[2];
pthread_cond_t done[2];

int SHARED = 0;

void *func(void *arg)
{
    int data = (int *)arg;
    
    
    if(data == 1)
    {
        SHARED = 0;
        pthread_cond_signal(&done[data]);
    }
    
    


}

int main()
{
    pthread_t threads[2];
    int data[2] = {0,1};



    for(int i=0; i<2; ++i)
    {
        pthread_mutex_init(&mutex[i],NULL);
        pthread_cond_init(&done[i],NULL);

        pthread_create(&threads[i],NULL,func,&data[i]);
    }

    for(int i=0; i<2; ++i)
        pthread_join(threads[i],NULL);

    return 0;
}