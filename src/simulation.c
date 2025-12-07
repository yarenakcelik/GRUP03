#include <stdio.h>
#include "simulation.h"
#include "scheduler.h"

void Simulation_Run(const char* input_file)
{
    printf("Simulation_Run() basladi. Girdi dosyasi: %s\n", input_file);

    // Simdilik 3 saniyelik sahte bir dongu yapalım.
    for (int t = 0; t < 3; t++) {
        Scheduler_Tick(t);
    }

    printf("Simulation_Run() bitti.\n");
}
