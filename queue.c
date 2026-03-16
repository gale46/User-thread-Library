//queue 實作邏輯
#include "queue.h"
#include <stdlib.h>
#include <stdbool.h>
#include <stdio.h>

queue *queue_create(size_t capacity){
    queue *q = malloc(sizeof(queue));
    q-> capacity = capacity;//queue max size
    q-> head = 0;
    q-> tail = 0;
    q->elements = malloc(sizeof(int)*capacity);//element使用int存，共有capacity個element
    return q;
}

void queue_push(queue *q, int thread_id){
    if((q->tail + 1) % q->capacity == q->head){
        printf("Queue is full!\n");
    }
    q->elements[q->tail] = thread_id;
    q->tail = (q->tail + 1) % q->capacity;
    
    printf("head:%zu, tail:%zu\n", q->head, q->tail);

}
int queue_pop(queue *q){
    if(q->head == q->tail){
        printf("Queue is empty\n");
        return -1;
    }
    int thread_id = q->elements[q->head];
    q->elements[q->head] = 0;
    q->head = (q->head + 1) % q->capacity;
    printf("Queue pop=>%d\n", thread_id);
    return thread_id;
}
bool queue_is_empty(queue *q){
    if(q->head == q->tail){
        printf("Queue is empty\n");
        return true;
    }
    return false;
}
bool queue_is_full(queue *q){
    if((q->tail + 1) % q->capacity == q->head){
        printf("Queue is full!\n");
        return true;
    }
    return false;
}
void queue_print(queue *q){
    for(int i = 0;i < q->capacity;i++){
        printf("print->queue:%d\n", q->elements[i]);
    }
}
// int main() {
//     queue *q = queue_create(5); 
    
//     queue_push(q, 3);
//     queue_push(q, 10);
//     queue_pop(q);
//     queue_push(q, 3);
//     queue_is_empty(q);
//     queue_pop(q);
//     queue_pop(q);
//     queue_is_empty(q);

//     for(int i = 0;i<=q->capacity;i++){
//         printf("print->queue:%d\n", q->elements[i]);
//     }

//     return 0;
// }