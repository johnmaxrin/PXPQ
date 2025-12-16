#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_THREADS 4
#define NUM_TASKS 100

typedef struct {
    int start;
    int end;
} Task;

typedef struct {
    Task* tasks;
    int size;
    int capacity;
    pthread_mutex_t lock;
} TaskQueue;

TaskQueue* createTaskQueue(int capacity) {
    TaskQueue* queue = (TaskQueue*)malloc(sizeof(TaskQueue));
    queue->tasks = (Task*)malloc(sizeof(Task) * capacity);
    queue->size = 0;
    queue->capacity = capacity;
    pthread_mutex_init(&queue->lock, NULL);
    return queue;
}

void destroyTaskQueue(TaskQueue* queue) {
    free(queue->tasks);
    pthread_mutex_destroy(&queue->lock);
    free(queue);
}

void pushTask(TaskQueue* queue, Task task) {
    pthread_mutex_lock(&queue->lock);
    if (queue->size == queue->capacity) {
        // Queue is full, increase its capacity
        queue->capacity *= 2;
        queue->tasks = (Task*)realloc(queue->tasks, sizeof(Task) * queue->capacity);
    }
    queue->tasks[queue->size++] = task;
    pthread_mutex_unlock(&queue->lock);
}

int popTask(TaskQueue* queue, Task* task) {
    pthread_mutex_lock(&queue->lock);
    if (queue->size == 0) {
        pthread_mutex_unlock(&queue->lock);
        return 0; // Queue is empty
    }
    *task = queue->tasks[--queue->size];
    pthread_mutex_unlock(&queue->lock);
    return 1;
}

TaskQueue* taskQueue;
pthread_t threads[NUM_THREADS];

void* worker(void* arg) {
    int id = *(int*)arg;
    Task task;

    while (1) {
        if (popTask(taskQueue, &task)) {
            printf("Thread %d executing task [%d, %d]\n", id, task.start, task.end);
            // Perform the task here
        } else {
            printf("Thread %d is idle\n", id);
            break; // No more tasks in the queue
        }
    }

    return NULL;
}

int main() {
    taskQueue = createTaskQueue(NUM_TASKS);

    // Generate tasks and push them to the queue
    for (int i = 0; i < NUM_TASKS; i++) {
        Task task = {i * (NUM_TASKS / NUM_THREADS), (i + 1) * (NUM_TASKS / NUM_THREADS)};
        pushTask(taskQueue, task);
    }
    
    // Create worker threads
    int thread_ids[NUM_THREADS];
    for (int i = 0; i < NUM_THREADS; i++) {
        thread_ids[i] = i;
        pthread_create(&threads[i], NULL, worker, &thread_ids[i]);
    }

    

    // Wait for all threads to finish
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    destroyTaskQueue(taskQueue);
    return 0;
}
