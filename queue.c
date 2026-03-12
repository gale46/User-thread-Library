//queue 實作邏輯
#include "queue.h"
#include <stdlib.h>
#include <stdbool.h>
#include <stdio.h>

queue *queue_create(size_t capacity){
    queue *q = malloc(sizeof(queue));
    q->size = 0;//queue current size
    q-> capacity = capacity;//queue max size
    q-> head = 0;
    q-> tail = 0;
    q->elements = malloc(sizeof(int)*capacity);//element使用int存，共有capacity個element
}

void queue_push(queue *q, int thread_id){
    if((q->tail + 1) % q->capacity == q->head){
        printf("Queue is full!\n");
        return;
    }
    q->elements[q->tail] = thread_id;
    q->tail = (q->tail + 1) % q->capacity;
    q->size++;
    
    printf("head:%d, tail:%d\n", q->head, q->tail);

}
// int queue_pop(queue *q);
// bool queue_is_empty(queue *q);
// bool queue_is_full(queue *q);
int main() {
    queue *q = queue_create(5); 
    
    queue_push(q, 3);
    queue_push(q, 10);

    for(int i = 0;i<=q->capacity;i++){
        printf("print->queue:%d\n", q->elements[i]);
    }

    return 0;
}