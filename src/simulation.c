#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "simulation.h"
#include "scheduler.h"
#include "tasks.h"

typedef struct Job {
    int arrival;
    int prio;
    int dur;
} Job;

static int JobCmp(const void* a, const void* b)
{
    const Job* ja = (const Job*)a;
    const Job* jb = (const Job*)b;
    if (ja->arrival != jb->arrival) return (ja->arrival - jb->arrival);
    /* aynı arrival ise RT'yi önce aldırmak için prio küçük olan öne */
    return (ja->prio - jb->prio);
}

static Job* ReadJobs(const char* input_file, int* out_count)
{
    *out_count = 0;

    FILE* f = fopen(input_file, "r");
    if (!f) {
        perror("giris dosyasi acilamadi");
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
        /* boş satır / yorum satırı */
        if (line[0] == '\n' || line[0] == '#') continue;

        int a, p, d;
        /* "12, 1, 2" gibi formatlar */
        if (sscanf(line, " %d , %d , %d", &a, &p, &d) != 3 &&
            sscanf(line, " %d,%d,%d", &a, &p, &d) != 3)
        {
            fprintf(stderr, "Uyari: satir parse edilemedi: %s", line);
            continue;
        }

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

    qsort(jobs, *out_count, sizeof(Job), JobCmp);
    return jobs;
}

void Simulation_Run(const char* input_file)
{
    printf("Simulation_Run() basladi. Girdi dosyasi: %s\n", input_file);

    int job_count = 0;
    Job* jobs = ReadJobs(input_file, &job_count);
    if (!jobs) {
        printf("Job listesi okunamadi.\n");
        return;
    }

    int t = 0;
    int idx = 0;
    int next_id = 1;

    while (idx < job_count || Scheduler_HasPendingWork()) {
        /* Eğer sistem boş ama ileride iş var -> zamanı zıplat */
        if (!Scheduler_HasPendingWork() && idx < job_count && t < jobs[idx].arrival) {
            t = jobs[idx].arrival;
        }

        /* Bu saniyede gelen tüm işleri sisteme sok */
        while (idx < job_count && jobs[idx].arrival == t) {
            Task* task = Task_Create(next_id++, jobs[idx].arrival, jobs[idx].prio, jobs[idx].dur);
            if (task) {
                Scheduler_AddTask(task);
            }
            idx++;
        }

        /* 1 saniyelik tick */
        Scheduler_Tick(t);
        t++;
    }

    free(jobs);

    printf("Simulation_Run() bitti. Toplam sure: %d sn\n", t);
}
