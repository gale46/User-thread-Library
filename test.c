#include "thread.h"
#include "queue.h"
#include <stdio.h>

void task_a() {
    for (int i = 0; i < 3; i++) {
        printf("  [Task A] 執行中... (%d/3)\n", i + 1);
        thread_yield();
    }
    printf("  [Task A] 完成！\n");
}

void task_b() {
    for (int i = 0; i < 3; i++) {
        printf("  [Task B] 執行中... (%d/3)\n", i + 1);
        thread_yield();
    }
    printf("  [Task B] 完成！\n");
}

int main() {
    // 1. 初始化
    thread_init();

    // 2. 建立任務
    thread_create(task_a);
    thread_create(task_b);

    // 3. 開始排程
    printf("\n[Test] 開始測試 Round-Robin 排程...\n");
    
    // yield先判斷queue是否為empty，只要 Ready Queue 還有任務，Main 就持續讓位
    thread_yield(); 
    thread_yield();
    thread_yield();

    printf("\n[Test] 測試結束。\n");
    return 0;
}