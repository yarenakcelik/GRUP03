#include <stdio.h>
#include <stdlib.h>

#include "scheduler.h"
#include "simulation.h"

int main(int argc, char* argv[])
{
    if (argc < 2) {
        fprintf(stderr, "Kullanim: %s giris.txt\n", argv[0]);
        return 1;
    }

    const char* input_file = argv[1];

    FILE* f = fopen(input_file, "r");
    if (!f) {
        perror("giris dosyasi acilamadi");
        return 1;
    }
    fclose(f);

    Scheduler_Init();
    Simulation_Run(input_file);

    printf("Simulasyon tamamlandi.\n");
    return 0;
}
