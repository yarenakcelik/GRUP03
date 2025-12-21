#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#include "tasks.h"

/* =======================
   ANSI RENK TANIMLARI
   ======================= */
#define RED     "\033[31m"
#define GREEN   "\033[32m"
#define YELLOW  "\033[33m"
#define BLUE    "\033[34m"
#define MAGENTA "\033[35m"
#define RESET   "\033[0m"

/* Task ID’ye göre renk seç */
static const char* Task_GetColor(int id)
{
    switch (id % 5) {
        case 0: return RED;
        case 1: return GREEN;
        case 2: return YELLOW;
        case 3: return BLUE;
        default: return MAGENTA;
    }
}

/* =======================
   TASK BİLGİ BAŞLIĞI
   ======================= */
static void Task_PrintHeader(const Task* t)
{
    const char* color = Task_GetColor(t->id);
    printf("%s[Task %d | Prio=%d | Rem=%d | Exec=%d]%s\n",
           color,
           t->id,
           t->priority,
           t->remaining_time,
           t->executed_time,
           RESET);
}

/* =======================
   TASK OLUŞTURMA
   ======================= */
Task* Task_Create(int id, int arrival_time, int priority, int duration_seconds)
{
    Task* t = (Task*)malloc(sizeof(Task));
    if (!t) return NULL;

    t->id = id;
    t->arrival_time = arrival_time;
    t->priority = priority;
    t->remaining_time = duration_seconds;
    t->executed_time = 0;
    t->started = false;

    return t;
}

/* =======================
   DISPATCH (BAŞLADI / DEVAM)
   ======================= */
void Task_OnDispatch(Task* task, int current_time)
{
    if (!task) return;

    const char* color = Task_GetColor(task->id);

    if (!task->started) {
        task->started = true;
        printf("%s[t=%d] BAŞLADI  ", color, current_time);
    } else {
        printf("%s[t=%d] DEVAM    ", color, current_time);
    }

    Task_PrintHeader(task);
}

/* =======================
   1 SANİYELİK ÇALIŞMA
   ======================= */
void Task_RunOneSecond(Task* task, int current_time)
{
    if (!task) return;

    const char* color = Task_GetColor(task->id);

    printf("%s[t=%d] YÜRÜTÜLÜYOR Task %d (kalan=%d)%s\n",
           color,
           current_time,
           task->id,
           task->remaining_time,
           RESET);

    task->remaining_time -= 1;
    task->executed_time += 1;
}

/* =======================
   ASKIYA ALMA
   ======================= */
void Task_Suspend(Task* task, int current_time)
{
    if (!task) return;

    const char* color = Task_GetColor(task->id);

    printf("%s[t=%d] ASKIYA ALINDI Task %d | YeniPrio=%d | Kalan=%d%s\n",
           color,
           current_time,
           task->id,
           task->priority,
           task->remaining_time,
           RESET);
}

/* =======================
   NORMAL BİTİŞ
   ======================= */
void Task_Finish(Task* task, int current_time)
{
    if (!task) return;

    const char* color = Task_GetColor(task->id);

    printf("%s[t=%d] SONLANDI Task %d (Tamamlandı)%s\n",
           color,
           current_time,
           task->id,
           RESET);

    free(task);
}

/* =======================
   20 SANİYE KURALI (TERMINATE)
   ======================= */
void Task_Terminate(Task* task, int current_time)
{
    if (!task) return;

    const char* color = Task_GetColor(task->id);

    printf("%s[t=%d] TERMINATE (20s) Task %d | Prio=%d | Kalan=%d | Exec=%d%s\n",
           color,
           current_time,
           task->id,
           task->priority,
           task->remaining_time,
           task->executed_time,
           RESET);

    free(task);
}
