#include <stdio.h>
#include "scheduler.h"
//#include "tasks.h"      // Task, Task_RunOneSecond, Task_Suspend, Task_Finish KİSİ 4
// #include "mlfq.h"       // Kişi 3 yazacak
#include "FreeRTOS.h"
#include "queue.h"

/* Scheduler iç durumu */
static Task *currentTask = NULL;
static QueueHandle_t rtQueue;   // Priority 0 (RT) görevler için FCFS kuyruk

void Scheduler_Init(void)
{
    /* RT kuyruğunu oluştur */
    rtQueue = xQueueCreate(10, sizeof(Task *));  // kapasite şimdilik 10
    currentTask = NULL;

    printf("Scheduler_Init() cagirildi.\n");
}

void Scheduler_AddTask(Task *task)
{
    if (task == NULL)
        return;

    if (task->priority == 0)
    {
        /* Gerçek zamanlı görev */
        xQueueSend(rtQueue, &task, 0);
    }
    else
    {
        /* Kullanıcı görevi → MLFQ */
        MLFQ_AddTask(task);   // Kişi 3
    }
}

void Scheduler_Tick(int current_time)
{
    Task *nextTask = NULL;

    /* 1️⃣ RT kuyruğu dolu mu? */
    if (uxQueueMessagesWaiting(rtQueue) > 0)
    {
        /* Çalışan görev varsa ve RT değilse askıya al */
        if (currentTask && currentTask->priority != 0)
        {
            Task_Suspend(currentTask);   // Kişi 4 (log basacak)
        }

        /* RT kuyruğundan FCFS görev al */
        xQueueReceive(rtQueue, &nextTask, 0);
    }
    else
    {
        /* 2️⃣ RT yoksa → kullanıcı görevleri (MLFQ) */
        nextTask = MLFQ_GetNextTask();   // Kişi 3
    }

    /* Çalışacak görev yoksa çık */
    if (nextTask == NULL)
        return;

    currentTask = nextTask;

    /* 3️⃣ Görevi 1 saniye çalıştır */
    Task_RunOneSecond(currentTask);   // Kişi 4

    /* 4️⃣ Çalışma sonrası durum */
    if (currentTask->remaining_time <= 0)
    {
        /* Görev bitti */
        Task_Finish(currentTask);     // Kişi 4
        currentTask = NULL;
    }
    else
    {
        /* Görev bitmediyse */
        if (currentTask->priority == 0)
        {
            /* RT görev tekrar RT kuyruğuna */
            xQueueSend(rtQueue, &currentTask, 0);
        }
        else
        {
            /* Kullanıcı görev → MLFQ’de bir alt seviyeye */
            MLFQ_DemoteTask(currentTask);   // Kişi 3
        }
    }
}
