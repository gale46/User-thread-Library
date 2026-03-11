//thread運作(scheduler,context switch)
#include "thread.h"
#include <stdio.h>
#include <stdlib.h>
#include <stdio.h>

//建立thread 最大值
#define MAX_THREAD 10
//存放在ARR
TCB *threads[MAX_THREAD];
int current_thread = 0;
int thread_count = 0;

// 初始化環境（建立 Main Thread）
void thread_init(){
    //建立TCB
    TCB *main_t = malloc(sizeof(TCB));
    //分配空間失敗
    if(main_t == NULL){
        perror("malloc failed");
        exit(1);
    }
    main_t->id = thread_count;
    main_t->status = RUNNING;
    main_t->stack = NULL;
    getcontext(&main_t->context);
    //確保thread的pc, sp

    //存入arr紀錄thread
    threads[thread_count] = main_t;
    thread_count++;
    printf("--- [Success] Thread Library Init ---\n");
    printf("Main Thread ID: %d\n", main_t->id);
    printf("Status: %s\n", (main_t->status == RUNNING) ? "RUNNING" : "READY");
    printf("Context: Saved Successfully\n");
    printf("------------------------------------\n");
}              
int thread_create(void (*f)(void)); // 建立新執行緒
void thread_yield();              // 讓出 CPU
void thread_terminate();               // 結束執行緒

int main() {
    thread_init();
    return 0;
}
