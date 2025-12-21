#include <stdio.h>

#include "scheduler.h"
#include "tasks.h"
#include "mlfq.h"

#include "FreeRTOS.h"
#include "queue.h"

/* Scheduler iç durumu */
static Task *currentRT = NULL;        /* non-preemptive RT görevi (prio 0) */
static Task *lastDispatched = NULL;   /* log için: CPU'ya en son kim seçildi */
static QueueHandle_t rtQueue;         /* Priority 0 (RT) görevler için FCFS kuyruk */

void Scheduler_Init(void)
{
    /* RT kuyruğu */
    rtQueue = xQueueCreate(64, sizeof(Task *));
    currentRT = NULL;
    lastDispatched = NULL;

    /* Kullanıcı görevleri için MLFQ */
    MLFQ_Init();

    printf("Scheduler_Init() cagirildi.\n");
}

void Scheduler_AddTask(Task *task)
{
    if (!task) return;

    if (task->priority == 0) {
        /* Gerçek zamanlı görev */
        xQueueSend(rtQueue, &task, 0);
    } else {
        /* Kullanıcı görev */
        MLFQ_AddTask(task);
    }
}

void Scheduler_Tick(int current_time)
{
    Task *run = NULL;

    /* 1) RT non-preemptive: varsa bitene kadar devam */
    if (currentRT && currentRT->remaining_time > 0) {
        run = currentRT;
    } else {
        currentRT = NULL;

        /* 2) RT kuyruğu dolu mu? (RT her zaman öncelikli) */
        if (uxQueueMessagesWaiting(rtQueue) > 0) {
            xQueueReceive(rtQueue, &run, 0);
            currentRT = run;
        } else {
            /* 3) RT yoksa -> kullanıcı görevlerinden en yüksek öncelikliyi al */
            run = MLFQ_GetNextTask();
        }
    }

    if (!run) return;

    /* CPU'ya yeni seçildiyse log bas */
    if (run != lastDispatched) {
        Task_OnDispatch(run, current_time);
        lastDispatched = run;
    }

    /* 1 saniye çalıştır */
    Task_RunOneSecond(run, current_time);

    /* 20 saniye kuralı */
    if (run->executed_time >= 20) {
        Task_Terminate(run, current_time);
        if (run == currentRT) currentRT = NULL;
        if (run == lastDispatched) lastDispatched = NULL;
        return;
    }

    /* Bitti mi? */
    if (run->remaining_time <= 0) {
        Task_Finish(run, current_time);
        if (run == currentRT) currentRT = NULL;
        if (run == lastDispatched) lastDispatched = NULL;
        return;
    }

    /* Bitmediyse: RT ise aynı görev devam eder, User ise MLFQ'ya geri dön */
    if (run->priority == 0) {
        currentRT = run;
    } else {
        MLFQ_RequeueAfterQuantum(run, current_time);
        /* User görev her tick sonunda CPU'dan iner */
        if (run == lastDispatched) lastDispatched = NULL;
    }
}

bool Scheduler_HasPendingWork(void)
{
    if (currentRT && currentRT->remaining_time > 0) return true;
    if (uxQueueMessagesWaiting(rtQueue) > 0) return true;
    if (MLFQ_HasReadyTasks()) return true;
    return false;
}
