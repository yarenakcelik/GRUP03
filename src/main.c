#include <stdio.h>
#include <stdlib.h>
#include "scheduler.h"
#include "simulation.h"

int main(int argc, char* argv[])
{
    /* Komut satırı argümanı kontrol edildi */
    if (argc < 2) {
        fprintf(stderr, "Kullanim: %s giris.txt\n", argv[0]);
        return 1;
    }

    const char* input_file = argv[1];

    /* Dosyanın varlığı basitçe kontrol edildi */
    FILE* f = fopen(input_file, "r");
    if (!f) {
        perror("Giris dosyasi acilamadi");
        return 1;
    }
    fclose(f);

    /* Scheduler ve simülasyon başlatıldı */
    Scheduler_Init();
    Simulation_Run(input_file);

    printf("Simulasyon tamamlandi.\n");
    return 0;
}