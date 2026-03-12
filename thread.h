//thread create所需的data
//ex: thread state, TCB

// 編譯完成後認定為QUEUE_H
// 若看到QUEUE_H則不會重複編譯
#ifndef THREAD_H 
#define THREAD_H
#include <ucontext.h>

typedef enum{//thread的五種狀態
    CREATE,
    READY,
    RUNNING,
    WAITING,
    TERMINATE
}ThreadStatus;

typedef struct{
    int id;
    ucontext_t context;//當context switch時需要存下的data
    char *stack;
    ThreadStatus status;//自訂的五種狀態

}TCB;

void thread_init();               // 初始化環境（建立 Main Thread）
int thread_create(void (*f)(void)); // 建立新執行緒
void thread_yield();              // 讓出 CPU
void thread_terminate();               // 結束執行緒


#endif