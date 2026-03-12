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

//使用queue實現RR scheduling
// |-------------------------------|
// |                               |
// |-------------------------------|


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
    //紀錄context switch前運行的thread
    int prev_thread = current_thread;
    //決定下一個thread(RR scheduling)

    //下一個thread的data更新上來
    //swap
    //把舊的load回來

}              
void thread_terminate();               // 結束執行緒

int main() {
    thread_init();
    return 0;
}
