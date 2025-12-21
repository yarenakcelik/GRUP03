#ifndef MLFQ_H
#define MLFQ_H

#include <stdbool.h>
#include "tasks.h"

/* 3 seviyeli geri beslemeli scheduler (prio 1-3). Kuantum q=1 sn. */
void MLFQ_Init(void);
void MLFQ_AddTask(Task* task);
Task* MLFQ_GetNextTask(void);

/* 1sn kuantum sonrası: bitmediyse prio düşür (max 3) ve yeniden kuyruğa al */
void MLFQ_RequeueAfterQuantum(Task* task, int current_time);

bool MLFQ_HasReadyTasks(void);

#endif
