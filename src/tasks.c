#include <stdio.h>
#include <stdlib.h>

#include "tasks.h"

static void Task_PrintHeader(const Task* t)
{
    printf("Task{id=%d, arr=%d, prio=%d, rem=%d, exec=%d}\n",
           t->id, t->arrival_time, t->priority, t->remaining_time, t->executed_time);
}

Task* Task_Create(int id, int arrival_time, int priority, int duration_seconds)
{
    Task* t = (Task*)malloc(sizeof(Task));
    if (!t) {
        perror("malloc(Task)");
        return NULL;
    }

    t->id = id;
    t->arrival_time = arrival_time;
    t->priority = priority;
    t->remaining_time = duration_seconds;
    t->executed_time = 0;
    t->started = false;

    return t;
}

void Task_OnDispatch(Task* task, int current_time)
{
    if (!task) return;

    if (!task->started) {
        task->started = true;
        printf("[t=%d] START  ", current_time);
        Task_PrintHeader(task);
    } else {
        printf("[t=%d] RESUME ", current_time);
        Task_PrintHeader(task);
    }
}

void Task_RunOneSecond(Task* task, int current_time)
{
    if (!task) return;

    printf("[t=%d] RUN    Task{id=%d, prio=%d}\n", current_time, task->id, task->priority);

    /* 1 saniyelik işleme */
    task->remaining_time -= 1;
    task->executed_time += 1;
}

void Task_Suspend(Task* task, int current_time)
{
    if (!task) return;

    printf("[t=%d] SUSPEND Task{id=%d, new_prio=%d, rem=%d, exec=%d}\n",
           current_time, task->id, task->priority, task->remaining_time, task->executed_time);
}

void Task_Finish(Task* task, int current_time)
{
    if (!task) return;

    printf("[t=%d] FINISH Task{id=%d}\n", current_time, task->id);
    free(task);
}

void Task_Terminate(Task* task, int current_time)
{
    if (!task) return;

    printf("[t=%d] TERMINATE(20s) Task{id=%d, prio=%d, rem=%d, exec=%d}\n",
           current_time, task->id, task->priority, task->remaining_time, task->executed_time);
    free(task);
}
