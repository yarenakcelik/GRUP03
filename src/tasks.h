#ifndef TASKS_H
#define TASKS_H

#include <stdbool.h>

/*
 * Projedeki her "iş" (job) için oluşturulan simülasyon görevi.
 * FreeRTOS TaskHandle_t ile gerçek task yaratmıyoruz; PC simülasyonunda
 * scheduler bu yapıyı 1 saniyelik dilimlerle koşturuyor.
 */
typedef struct Task {
    int id;
    int arrival_time;
    int priority;        /* 0: RT (FCFS, non-preemptive), 1-3: User (MLFQ) */
    int remaining_time;  /* saniye cinsinden kalan iş süresi */
    int executed_time;   /* toplam koştuğu süre (20sn kuralı için) */
    bool started;        /* ilk kez CPU aldı mı? */
} Task;

Task* Task_Create(int id, int arrival_time, int priority, int duration_seconds);

/* CPU'ya seçildiğinde çağrılır (ilk kezse START, değilse RESUME yazar) */
void Task_OnDispatch(Task* task, int current_time);

/* 1 saniye çalıştırır (remaining_time--, executed_time++) ve RUN log basar */
void Task_RunOneSecond(Task* task, int current_time);

/* Kuantum bitti / preempt oldu -> SUSPEND log */
void Task_Suspend(Task* task, int current_time);

/* Görev doğal şekilde bitti */
void Task_Finish(Task* task, int current_time);

/* 20sn kuralı nedeniyle sonlandırıldı */
void Task_Terminate(Task* task, int current_time);

#endif
