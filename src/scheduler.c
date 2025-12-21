#include <stdio.h>
#include "scheduler.h"
#include "tasks.h"
#include "mlfq.h"
#include "FreeRTOS.h"
#include "queue.h"

static Task *currentRT = NULL;      /* Şu an çalışan RT görevi */
static Task *lastDispatched = NULL; /* Bir önceki saniye çalışan görev */
static QueueHandle_t rtQueue;       /* RT Görev Kuyruğu */

void Scheduler_Init(void)
{
    rtQueue = xQueueCreate(64, sizeof(Task *));
    currentRT = NULL;
    lastDispatched = NULL;
    MLFQ_Init();
    printf("Scheduler_Init() cagirildi.\n");
}

void Scheduler_AddTask(Task *task)
{
    if (!task) return;
    /* Prio 0 ise RT kuyruğuna, değilse MLFQ'ya */
    if (task->priority == 0) {
        xQueueSend(rtQueue, &task, 0);
    } else {
        MLFQ_AddTask(task);
    }
}

/* Her saniye (tick) çağrılan ana döngü */
void Scheduler_Tick(int current_time)
{
    Task *run = NULL;

    /* --- GÖREV SEÇİM AŞAMASI --- */

    /* 1. Önce halihazırda çalışan bir RT görevi var mı?  */
    if (currentRT && currentRT->remaining_time > 0) {
        run = currentRT;
    } else {
        /* Çalışan RT yok, kuyruklara bak */
        currentRT = NULL;
        if (uxQueueMessagesWaiting(rtQueue) > 0) {
            /* RT kuyruğunda bekleyen var */
            xQueueReceive(rtQueue, &run, 0);
            currentRT = run;
        } else {
            /* RT boşsa Kullanıcı görevlerine (MLFQ) bak */
            run = MLFQ_GetNextTask();
        }
    }

    /* --- GÖREV YÜRÜTME AŞAMASI --- */

    if (run) {
        /* KONTROL 1: ZAMAN AŞIMI (20 sn Ömür Kuralı)
           Görev sisteme gireli 20 saniye oldu mu?
           (Şu anki zaman - Geliş zamanı >= 20) */
        if ((current_time - run->arrival_time) >= 20) {
            Task_Terminate(run, current_time);
            
            /* Eğer bu RT göreviyse işaretçiyi temizle */
            if(run == currentRT) currentRT = NULL;
            lastDispatched = NULL;
            
            /* Bu saniye boşa gitmesin diye "return" ediyoruz, 
               gerçek sistemde hemen başkası seçilirdi ama simülasyon için yeterli */
            return;
        }

        /* Yeni bir görev işlemciyi aldıysa veya RT devam ediyorsa logla */
        if (run != lastDispatched) {
            Task_OnDispatch(run, current_time);
            lastDispatched = run;
        } else {
            /* Aynı RT görevi devam ediyorsa "yürütülüyor" yaz */
            if(run->priority == 0) {
                Task_LogRunning(run, current_time);
            }
        }

        /* Görevi 1 saniye çalıştır */
        Task_RunOneSecond(run, current_time);

        /* KONTROL 2: ÇALIŞTIKTAN SONRA BİTTİ Mİ? */
        if (run->remaining_time <= 0) {
            /* Görev tamamlandı */
            Task_Finish(run, current_time + 1); /* Bitiş zamanı t+1 */
            if (run == currentRT) currentRT = NULL;
            lastDispatched = NULL;
            return;
        }

        /* KONTROL 3: SÜRESİ DOLDU  -> CEZALANDIRMA */
        /* Eğer kullanıcı göreviyse ve bitmediyse */
        if (run->priority != 0) {
            /* Önceliği arttır (sayısal olarak artar, önem olarak düşer) */
            /* Hocanın çıktısında öncelik 4, 5 olabiliyor */
            run->priority += 1; 
            
            /* Askıya al (Suspend) */
            Task_Suspend(run, current_time + 1);
            
            /* Yeni önceliğiyle kuyruğa geri ekle */
            MLFQ_AddTask(run); 
            
            lastDispatched = NULL; /* Bağlam değişimi olacak */
        }
    }
}

bool Scheduler_HasPendingWork(void)
{
    /* Sistemde hala iş var mı kontrolü */
    if (currentRT && currentRT->remaining_time > 0) return true;
    if (uxQueueMessagesWaiting(rtQueue) > 0) return true;
    if (MLFQ_HasReadyTasks()) return true;
    return false;
}