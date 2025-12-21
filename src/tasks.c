#include <stdio.h>
#include <stdlib.h>
#include "tasks.h"

/* * YARDIMCI FONKSİYON: Durum Yazdırma
 * Hocanın istediği format: 
 * "0.0000 sn proses yürütülüyor (id:0000  öncelik:1  kalan süre:2 sn)"
 */
static void PrintState(const char* state_msg, Task* t, int current_time)
{
    /* %.4f ile ondalıklı zaman, %-10s ile durum mesajını hizalıyoruz */
    printf("%.4f sn proses %-12s (id:%04d   oncelik:%d  kalan sure:%d sn)\n", 
           (float)current_time, state_msg, t->id, t->priority, t->remaining_time);
}

/* Görev oluşturma ve başlatma fonksiyonu */
Task* Task_Create(int id, int arrival_time, int priority, int duration_seconds)
{
    Task* t = (Task*)malloc(sizeof(Task));
    if (!t) return NULL;

    t->id = id;
    t->arrival_time = arrival_time;
    t->priority = priority;
    t->remaining_time = duration_seconds;
    t->executed_time = 0;
    t->started = false; /* Henüz işlemciye girmedi */

    return t;
}

/* Görev işlemciye verildiğinde çağrılır */
void Task_OnDispatch(Task* task, int current_time)
{
    if (!task) return;

    if (!task->started) {
        task->started = true;
        /* İlk kez başlıyorsa "başladı" yaz */
        PrintState("basladi", task, current_time);
    } else {
        /* Kaldığı yerden devam ediyorsa RT ise "yürütülüyor", User ise yine "başladı" diyebiliriz.
           Hocanın çıktısına uyum sağlamak için RT görevlere öncelik veriyoruz. */
        if(task->priority == 0)
             PrintState("yurutuluyor", task, current_time);
        else
             PrintState("basladi", task, current_time);
    }
}

/* Görev her 1 saniye çalıştığında çağrılır */
void Task_RunOneSecond(Task* task, int current_time)
{
    if (!task) return;
    
    /* RT (Prio 0) görevleri her saniye ekranda "yürütülüyor" olarak görünmeli */
    if (task->priority == 0 && task->started) {
        /* Not: Dispatch zaten bastı, burası ara saniyeler için gerekirse açılabilir.
           Şimdilik Scheduler tarafında kontrol ediyoruz. */
    }

    task->remaining_time -= 1;
    task->executed_time += 1;
}

/* Sadece RT görevlerin her saniye ekrana log basmasını sağlayan fonksiyon */
void Task_LogRunning(Task* task, int current_time) {
    if(task->priority == 0) {
        PrintState("yurutuluyor", task, current_time);
    }
}

/* Görev süresi dolup askıya alındığında (User Tasks) */
void Task_Suspend(Task* task, int current_time)
{
    if (!task) return;
    PrintState("askida", task, current_time);
}

/* Görev başarıyla bittiğinde */
void Task_Finish(Task* task, int current_time)
{
    if (!task) return;
    PrintState("sonlandi", task, current_time);
    free(task);
}

/* 20 saniye kuralına takılıp öldürüldüğünde */
void Task_Terminate(Task* task, int current_time)
{
    if (!task) return;
    PrintState("zamanasimi", task, current_time);
    free(task);
}