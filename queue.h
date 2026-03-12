//queue的 Abstract Data Types
#ifndef QUEUE_H 
#define QUEUE_H 

#include <stddef.h>
#include <stdbool.h>
typedef struct{
    size_t size;//queue current size
    size_t capacity;//queue max size
    size_t head;
    size_t tail;
    int *elements;//使用pointer，避免寫死queue容量
}queue;

queue *queue_create(size_t capacity);
void queue_push(queue *q, int thread_id);
int queue_pop(queue *q);
bool queue_is_empty(queue *q);
bool queue_is_full(queue *q);

#endif