#include <stdio.h>
#include "mlfq.h"
#include "FreeRTOS.h"
#include "queue.h"

/* Kuyruk Tanımları */
static QueueHandle_t q1; /* Öncelik 1 (Yüksek) */
static QueueHandle_t q2; /* Öncelik 2 (Orta) */
static QueueHandle_t q3; /* Öncelik 3+ (Düşük / Round Robin) */

/* Öncelik değerine göre doğru kuyruğu seçen yardımcı fonksiyon */
static QueueHandle_t prio_to_queue(int prio)
{
    switch (prio) {
    case 1: return q1;
    case 2: return q2;
    /* Öncelik 3 ve daha büyüklerin (4, 5...) hepsi Round Robin kuyruğuna gider */
    default: return q3; 
    }
}

void MLFQ_Init(void)
{
    /* Kuyrukları oluşturuyoruz */
    q1 = xQueueCreate(16, sizeof(Task*));
    q2 = xQueueCreate(16, sizeof(Task*));
    q3 = xQueueCreate(16, sizeof(Task*));
}

void MLFQ_AddTask(Task* task)
{
    if (!task) return;
    
    /* ÖNEMLİ: Önceliği 3'e sabitleme kodunu kaldırdık.
       Böylece ekranda "öncelik: 4", "öncelik: 5" görebileceğiz.
       Ama hepsi q3 kuyruğuna gidip sırayla çalışacak. */
    
    QueueHandle_t target = prio_to_queue(task->priority);
    xQueueSend(target, &task, 0);
}

Task* MLFQ_GetNextTask(void)
{
    Task* task = NULL;

    /* Önce Q1, sonra Q2, en son Q3 (Round Robin) kontrol edilir */
    if (uxQueueMessagesWaiting(q1) > 0) {
        xQueueReceive(q1, &task, 0);
    } 
    else if (uxQueueMessagesWaiting(q2) > 0) {
        xQueueReceive(q2, &task, 0);
    } 
    else if (uxQueueMessagesWaiting(q3) > 0) {
        xQueueReceive(q3, &task, 0);
    }

    return task;
}

/* Round Robin mantığı: Görev bitmediyse tekrar kuyruğun arkasına atılır */
void MLFQ_RequeueAfterQuantum(Task* task, int current_time)
{
    /* Not: Öncelik artırma işlemi Scheduler.c içinde yapılıyor */
    MLFQ_AddTask(task);
}

bool MLFQ_HasReadyTasks(void)
{
    return (uxQueueMessagesWaiting(q1) > 0 || 
            uxQueueMessagesWaiting(q2) > 0 || 
            uxQueueMessagesWaiting(q3) > 0);
}