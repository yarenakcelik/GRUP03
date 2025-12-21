#ifndef SCHEDULER_H
#define SCHEDULER_H

#include <stdbool.h>

/* İleri bildirim (Task yapısını tasks.h tanımlar) */
typedef struct Task Task;

/* Scheduler arayüzü */
void Scheduler_Init(void);
void Scheduler_Tick(int current_time);
void Scheduler_AddTask(Task *task);

/* Simülasyon döngüsünü bitirmek için: sistemde iş kaldı mı? */
bool Scheduler_HasPendingWork(void);

#endif
