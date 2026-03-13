//thread運作(scheduler,context switch)
#include "thread.h"
#include "queue.h"
#include <stdio.h>
#include <stdlib.h>
#include <stdio.h>


//建立thread 最大值
#define MAX_THREAD 10
//存放在ARR
TCB *threads[MAX_THREAD];
int current_thread = 0;
int thread_count = 0;

//使用queue實現RR scheduling
static queue *ready_queue;


// 初始化環境（建立 Main Thread）
void thread_init(){
    //建立TCB
    TCB *main_t = malloc(sizeof(TCB));
    //分配空間失敗
    if(main_t == NULL){
        perror("malloc failed");
        exit(1);
    }
    //分配thread id
    main_t->id = thread_count;
    //create ready queue
    ready_queue = queue_create(MAX_THREAD);
    main_t->status = RUNNING;
    main_t->stack = NULL;
    getcontext(&main_t->context);
    //確保thread的fp, sp

    //存入arr紀錄thread
    threads[thread_count] = main_t;
    thread_count++;
    printf("--- [Success] Thread Library Init ---\n");
    printf("Main Thread ID: %d\n", main_t->id);
    printf("Status: %s\n", (main_t->status == RUNNING) ? "RUNNING" : "READY");
    printf("Context: Saved Successfully\n");
    printf("------------------------------------\n");
}   
// PCB共用data的情況下，需要共用Code data確保每個獨立thread運作         
int thread_create(void (*f)(void)){
    //step1 建立TCB 分配mem
    TCB *new_t = malloc(sizeof(TCB));
    if(new_t == NULL){
        perror("malloc failed");
        exit(1);
    }

    //step 2設定 id, status, update thread arr
    new_t->id = thread_count;
    //並把id放入ready queue
    queue_push(ready_queue, new_t->id);
    new_t->status = READY;
    threads[thread_count] = new_t;
    thread_count++;

    
    //step3 設定context
    getcontext(&new_t->context);
    //new_t分配stack空間
    new_t->stack = malloc(16384);
    new_t->context.uc_stack.ss_sp = new_t->stack;
    new_t->context.uc_stack.ss_size = 16384;
    makecontext(&(new_t->context), f, 0);
    return new_t->id;
} 
//cpu scheduling
//進行context switch
void thread_yield(){
    if(queue_is_empty(ready_queue)){
        return;
    }
    //紀錄context switch前運行的thread
    int prev_thread = current_thread;
    //更改狀態
    threads[prev_thread]->status = READY;
    //放到queue tail
    queue_push(ready_queue, prev_thread);

    //下一個thread的data更新上來
    current_thread = queue_pop(ready_queue);
    threads[current_thread]->status = RUNNING;
    printf("scheduler切換 : thread %d -> thread: %d", prev_thread, current_thread);
    //swap
    swapcontext(&(threads[prev_thread]->context), (&(threads[current_thread]->context)));

}              
// void thread_terminate();               // 結束執行緒
void task() {
    for(int i = 0; i < 3; i++) {
        printf("Thread %d is running...\n", current_thread);
        thread_yield(); // 自願放棄 CPU
    }
}

int main() {
    thread_init();
    thread_create(task);
    thread_create(task);

    // 只要 Queue 裡面還有人，Main 就一直讓位給別人跑
    while (!queue_is_empty(ready_queue)) {
        thread_yield();
    }

   
    return 0;
}