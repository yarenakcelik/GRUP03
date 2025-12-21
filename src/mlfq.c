#include <stdio.h>

#include "mlfq.h"

#include "FreeRTOS.h"
#include "queue.h"

/* Kuyruk kapasitesi: testlerde yetmesi için makul bir değer */
#define MLFQ_Q_CAP 64

static QueueHandle_t q1;
static QueueHandle_t q2;
static QueueHandle_t q3;

static QueueHandle_t prio_to_queue(int prio)
{
    switch (prio) {
    case 1: return q1;
    case 2: return q2;
    default: return q3;
    }
}

void MLFQ_Init(void)
{
    q1 = xQueueCreate(MLFQ_Q_CAP, sizeof(Task*));
    q2 = xQueueCreate(MLFQ_Q_CAP, sizeof(Task*));
    q3 = xQueueCreate(MLFQ_Q_CAP, sizeof(Task*));

    if (!q1 || !q2 || !q3) {
        printf("MLFQ_Init(): queue create failed!\n");
    }
}

void MLFQ_AddTask(Task* task)
{
    if (!task) return;

    /* Güvenlik: prio 1-3 aralığı */
    if (task->priority < 1) task->priority = 1;
    if (task->priority > 3) task->priority = 3;

    QueueHandle_t q = prio_to_queue(task->priority);
    xQueueSend(q, &task, 0);
}

Task* MLFQ_GetNextTask(void)
{
    Task* t = NULL;

    if (uxQueueMessagesWaiting(q1) > 0) {
        xQueueReceive(q1, &t, 0);
        return t;
    }

    if (uxQueueMessagesWaiting(q2) > 0) {
        xQueueReceive(q2, &t, 0);
        return t;
    }

    if (uxQueueMessagesWaiting(q3) > 0) {
        xQueueReceive(q3, &t, 0);
        return t;
    }

    return NULL;
}

void MLFQ_RequeueAfterQuantum(Task* task, int current_time)
{
    if (!task) return;

    /* 1 saniye çalıştı, bitmediyse askıya alınacak */
    if (task->remaining_time > 0) {
        /* Öncelik düşürme (mümkünse): 1->2->3 */
        if (task->priority < 3) {
            task->priority += 1;
        }

        Task_Suspend(task, current_time);

        QueueHandle_t q = prio_to_queue(task->priority);
        xQueueSend(q, &task, 0);
    }
}

bool MLFQ_HasReadyTasks(void)
{
    return (uxQueueMessagesWaiting(q1) > 0) ||
           (uxQueueMessagesWaiting(q2) > 0) ||
           (uxQueueMessagesWaiting(q3) > 0);
}
