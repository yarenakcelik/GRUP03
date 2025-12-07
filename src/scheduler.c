#include <stdio.h>
#include "scheduler.h"

void Scheduler_Init(void)
{
    // Ilk asamada sadece basit bir log bırakalım
    printf("Scheduler_Init() cagirildi.\n");
}

void Scheduler_Tick(int current_time)
{
    // Simdilik bos; kisi 2 daha sonra dolduracak
    // printf("Scheduler_Tick: time=%d\n", current_time);
}
