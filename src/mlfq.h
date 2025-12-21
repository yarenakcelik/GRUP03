#ifndef MLFQ_H
#define MLFQ_H

#include <stdbool.h>
#include "tasks.h"

/* * Çok Seviyeli Geri Beslemeli Kuyruk (MLFQ) Yönetimi 
 * Öncelik seviyeleri: 1 (Yüksek), 2 (Orta), 3 (Düşük/Round Robin)
 */

/* MLFQ kuyruklarını (q1, q2, q3) oluşturur */
void MLFQ_Init(void);

/* Bir kullanıcı görevini uygun öncelik kuyruğuna ekler */
void MLFQ_AddTask(Task* task);

/* Kuyruklardan en yüksek öncelikli olan görevi seçip getirir */
Task* MLFQ_GetNextTask(void);

/* Kuantum (1sn) sonunda bitmeyen görevin önceliğini düşürüp tekrar sıraya sokar */
void MLFQ_RequeueAfterQuantum(Task* task, int current_time);

/* MLFQ sisteminde bekleyen herhangi bir görev var mı? */
bool MLFQ_HasReadyTasks(void);

#endif