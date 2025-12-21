#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "simulation.h"
#include "scheduler.h"
#include "tasks.h"

/* Dosyadan okunan ham veriyi tutmak için yapı */
typedef struct Job {
    int arrival;
    int prio;
    int dur;
} Job;

/* qsort için karşılaştırma fonksiyonu: Varış zamanına göre sıralama yapıldı */
static int JobCmp(const void* a, const void* b)
{
    const Job* ja = (const Job*)a;
    const Job* jb = (const Job*)b;
    if (ja->arrival != jb->arrival) return (ja->arrival - jb->arrival);
    /* Aynı anda gelenlerde, RT (0) olanın öne geçmesi sağlandı */
    return (ja->prio - jb->prio);
}

/* Giriş dosyasındaki görevleri okuyup diziye aktaran fonksiyon */
static Job* ReadJobs(const char* input_file, int* out_count)
{
    *out_count = 0;

    FILE* f = fopen(input_file, "r");
    if (!f) {
        perror("Giris dosyasi acilamadi");
        return NULL;
    }

    int cap = 32;
    Job* jobs = (Job*)malloc(sizeof(Job) * cap);
    if (!jobs) {
        perror("malloc(jobs)");
        fclose(f);
        return NULL;
    }

    char line[256];
    while (fgets(line, sizeof(line), f)) {
        /* Boş satırlar ve yorumlar atlandı */
        if (line[0] == '\n' || line[0] == '#') continue;

        int a, p, d;
        /* Farklı virgül formatlarına karşı parsing denendi */
        if (sscanf(line, " %d , %d , %d", &a, &p, &d) != 3 &&
            sscanf(line, " %d,%d,%d", &a, &p, &d) != 3)
        {
            fprintf(stderr, "Uyari: Satir okunamadi: %s", line);
            continue;
        }

        /* Dizi dolduysa kapasite artırıldı (realloc) */
        if (*out_count >= cap) {
            cap *= 2;
            Job* tmp = (Job*)realloc(jobs, sizeof(Job) * cap);
            if (!tmp) {
                perror("realloc(jobs)");
                free(jobs);
                fclose(f);
                return NULL;
            }
            jobs = tmp;
        }

        jobs[*out_count].arrival = a;
        jobs[*out_count].prio = p;
        jobs[*out_count].dur = d;
        (*out_count)++;
    }

    fclose(f);

    /* Okunan görevler varış sırasına dizildi */
    qsort(jobs, *out_count, sizeof(Job), JobCmp);
    return jobs;
}

void Simulation_Run(const char* input_file)
{
    printf("Simulation_Run() basladi. Girdi dosyasi: %s\n", input_file);

    int job_count = 0;
    Job* jobs = ReadJobs(input_file, &job_count);
    if (!jobs) {
        printf("Job listesi okunamadi veya bos.\n");
        return;
    }

    int t = 0;
    int idx = 0;
    int next_id = 1;

    /* Tüm işler bitene veya sistem boşalana kadar döngü kuruldu */
    while (idx < job_count || Scheduler_HasPendingWork()) {
        /* Sistem boşsa ama gelecekte iş varsa, zaman o ana ilerletildi */
        if (!Scheduler_HasPendingWork() && idx < job_count && t < jobs[idx].arrival) {
            t = jobs[idx].arrival;
        }

        /* Şu anki saniyede (t) gelen tüm görevler sisteme eklendi */
        while (idx < job_count && jobs[idx].arrival == t) {
            Task* task = Task_Create(next_id++, jobs[idx].arrival, jobs[idx].prio, jobs[idx].dur);
            if (task) {
                Scheduler_AddTask(task);
            }
            idx++;
        }

        /* Zamanlayıcı (Scheduler) 1 tick çalıştırıldı */
        Scheduler_Tick(t);
        t++;
    }

    free(jobs);

    printf("Simulation_Run() bitti. Toplam sure: %d sn\n", t);
}