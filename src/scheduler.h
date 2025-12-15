#ifndef SCHEDULER_H
#define SCHEDULER_H

/* İleri bildirim (Task yapısını tasks.c tanımlayacak) */
typedef struct Task Task;

/* Scheduler arayüzü */
void Scheduler_Init(void);
void Scheduler_Tick(int current_time);
void Scheduler_AddTask(Task *task);

#endif
