# GRUP03
İşletim Sistemleri dersi FreeRTOS PC Scheduler projesi


Bu proje, FreeRTOS çekirdeğini PC üzerinde POSIX portu ile çalıştırarak 4 seviyeli öncelikli scheduler simülasyonu yapar.

Özellikler:
- **Priority 0 (Real-Time):** FCFS ve **non-preemptive** (bitene kadar kesilmez)
- **Priority 1–3 (User Jobs):** 1 saniyelik kuantum ile **3 seviyeli geri beslemeli scheduler (MLFQ)**
- **Priority 3:** Round Robin
- **20 saniye kuralı:** Bir görev toplam 20 saniye çalışırsa terminate edilir.




Test Sonucu (Kişi3):
brksu@BRKSU:/mnt/c/Users/yagiz/Desktop/GRUP03$ ./freertos_sim giris.txt
Scheduler_Init() cagirildi.
Simulation_Run() basladi. Girdi dosyasi: giris.txt
[t=0] START  Task{id=1, arr=0, prio=1, rem=2, exec=0}
[t=0] RUN    Task{id=1, prio=1}
[t=0] SUSPEND Task{id=1, new_prio=2, rem=1, exec=1}
[t=1] START  Task{id=2, arr=1, prio=0, rem=1, exec=0}
[t=1] RUN    Task{id=2, prio=0}
[t=1] FINISH Task{id=2}
[t=2] START  Task{id=3, arr=1, prio=0, rem=3, exec=0}
[t=2] RUN    Task{id=3, prio=0}
[t=3] RUN    Task{id=3, prio=0}
[t=4] RUN    Task{id=3, prio=0}
[t=4] FINISH Task{id=3}
[t=5] START  Task{id=6, arr=2, prio=0, rem=4, exec=0}
[t=5] RUN    Task{id=6, prio=0}
[t=6] RUN    Task{id=6, prio=0}
[t=7] RUN    Task{id=6, prio=0}
[t=8] RUN    Task{id=6, prio=0}
[t=8] FINISH Task{id=6}
[t=9] START  Task{id=7, arr=2, prio=0, rem=4, exec=0}
[t=9] RUN    Task{id=7, prio=0}
[t=10] RUN    Task{id=7, prio=0}
[t=11] RUN    Task{id=7, prio=0}
[t=12] RUN    Task{id=7, prio=0}
[t=12] FINISH Task{id=7}
[t=13] START  Task{id=9, arr=3, prio=0, rem=2, exec=0}
[t=13] RUN    Task{id=9, prio=0}
[t=14] RUN    Task{id=9, prio=0}
[t=14] FINISH Task{id=9}
[t=15] START  Task{id=11, arr=5, prio=0, rem=3, exec=0}
[t=15] RUN    Task{id=11, prio=0}
[t=16] RUN    Task{id=11, prio=0}
[t=17] RUN    Task{id=11, prio=0}
[t=17] FINISH Task{id=11}
[t=18] START  Task{id=17, arr=11, prio=0, rem=4, exec=0}
[t=18] RUN    Task{id=17, prio=0}
[t=19] RUN    Task{id=17, prio=0}
[t=20] RUN    Task{id=17, prio=0}
[t=21] RUN    Task{id=17, prio=0}
[t=21] FINISH Task{id=17}
[t=22] START  Task{id=18, arr=12, prio=0, rem=4, exec=0}
[t=22] RUN    Task{id=18, prio=0}
[t=23] RUN    Task{id=18, prio=0}
[t=24] RUN    Task{id=18, prio=0}
[t=25] RUN    Task{id=18, prio=0}
[t=25] FINISH Task{id=18}
[t=26] START  Task{id=20, arr=15, prio=0, rem=4, exec=0}
[t=26] RUN    Task{id=20, prio=0}
[t=27] RUN    Task{id=20, prio=0}
[t=28] RUN    Task{id=20, prio=0}
[t=29] RUN    Task{id=20, prio=0}
[t=29] FINISH Task{id=20}
[t=30] START  Task{id=13, arr=6, prio=1, rem=2, exec=0}
[t=30] RUN    Task{id=13, prio=1}
[t=30] SUSPEND Task{id=13, new_prio=2, rem=1, exec=1}
[t=31] START  Task{id=15, arr=8, prio=1, rem=4, exec=0}
[t=31] RUN    Task{id=15, prio=1}
[t=31] SUSPEND Task{id=15, new_prio=2, rem=3, exec=1}
[t=32] START  Task{id=25, arr=24, prio=1, rem=2, exec=0}
[t=32] RUN    Task{id=25, prio=1}
[t=32] SUSPEND Task{id=25, new_prio=2, rem=1, exec=1}
[t=33] RESUME Task{id=1, arr=0, prio=2, rem=1, exec=1}
[t=33] RUN    Task{id=1, prio=2}
[t=33] FINISH Task{id=1}
[t=34] START  Task{id=4, arr=1, prio=2, rem=2, exec=0}
[t=34] RUN    Task{id=4, prio=2}
[t=34] SUSPEND Task{id=4, new_prio=3, rem=1, exec=1}
[t=35] START  Task{id=8, arr=2, prio=2, rem=3, exec=0}
[t=35] RUN    Task{id=8, prio=2}
[t=35] SUSPEND Task{id=8, new_prio=3, rem=2, exec=1}
[t=36] START  Task{id=10, arr=4, prio=2, rem=4, exec=0}
[t=36] RUN    Task{id=10, prio=2}
[t=36] SUSPEND Task{id=10, new_prio=3, rem=3, exec=1}
[t=37] START  Task{id=19, arr=14, prio=2, rem=2, exec=0}
[t=37] RUN    Task{id=19, prio=2}
[t=37] SUSPEND Task{id=19, new_prio=3, rem=1, exec=1}
[t=38] START  Task{id=23, arr=22, prio=2, rem=3, exec=0}
[t=38] RUN    Task{id=23, prio=2}
[t=38] SUSPEND Task{id=23, new_prio=3, rem=2, exec=1}
[t=39] RESUME Task{id=13, arr=6, prio=2, rem=1, exec=1}
[t=39] RUN    Task{id=13, prio=2}
[t=39] FINISH Task{id=13}
[t=40] RESUME Task{id=15, arr=8, prio=2, rem=3, exec=1}
[t=40] RUN    Task{id=15, prio=2}
[t=40] SUSPEND Task{id=15, new_prio=3, rem=2, exec=2}
[t=41] RESUME Task{id=25, arr=24, prio=2, rem=1, exec=1}
[t=41] RUN    Task{id=25, prio=2}
[t=41] FINISH Task{id=25}
[t=42] START  Task{id=5, arr=1, prio=3, rem=2, exec=0}
[t=42] RUN    Task{id=5, prio=3}
[t=42] SUSPEND Task{id=5, new_prio=3, rem=1, exec=1}
[t=43] START  Task{id=12, arr=5, prio=3, rem=2, exec=0}
[t=43] RUN    Task{id=12, prio=3}
[t=43] SUSPEND Task{id=12, new_prio=3, rem=1, exec=1}
[t=44] START  Task{id=14, arr=6, prio=3, rem=2, exec=0}
[t=44] RUN    Task{id=14, prio=3}
[t=44] SUSPEND Task{id=14, new_prio=3, rem=1, exec=1}
[t=45] START  Task{id=16, arr=9, prio=3, rem=4, exec=0}
[t=45] RUN    Task{id=16, prio=3}
[t=45] SUSPEND Task{id=16, new_prio=3, rem=3, exec=1}
[t=46] START  Task{id=21, arr=16, prio=3, rem=3, exec=0}
[t=46] RUN    Task{id=21, prio=3}
[t=46] SUSPEND Task{id=21, new_prio=3, rem=2, exec=1}
[t=47] START  Task{id=22, arr=18, prio=3, rem=2, exec=0}
[t=47] RUN    Task{id=22, prio=3}
[t=47] SUSPEND Task{id=22, new_prio=3, rem=1, exec=1}
[t=48] START  Task{id=24, arr=23, prio=3, rem=2, exec=0}
[t=48] RUN    Task{id=24, prio=3}
[t=48] SUSPEND Task{id=24, new_prio=3, rem=1, exec=1}
[t=49] RESUME Task{id=4, arr=1, prio=3, rem=1, exec=1}
[t=49] RUN    Task{id=4, prio=3}
[t=49] FINISH Task{id=4}
[t=50] RESUME Task{id=8, arr=2, prio=3, rem=2, exec=1}
[t=50] RUN    Task{id=8, prio=3}
[t=50] SUSPEND Task{id=8, new_prio=3, rem=1, exec=2}
[t=51] RESUME Task{id=10, arr=4, prio=3, rem=3, exec=1}
[t=51] RUN    Task{id=10, prio=3}
[t=51] SUSPEND Task{id=10, new_prio=3, rem=2, exec=2}
[t=52] RESUME Task{id=19, arr=14, prio=3, rem=1, exec=1}
[t=52] RUN    Task{id=19, prio=3}
[t=52] FINISH Task{id=19}
[t=53] RESUME Task{id=23, arr=22, prio=3, rem=2, exec=1}
[t=53] RUN    Task{id=23, prio=3}
[t=53] SUSPEND Task{id=23, new_prio=3, rem=1, exec=2}
[t=54] RESUME Task{id=15, arr=8, prio=3, rem=2, exec=2}
[t=54] RUN    Task{id=15, prio=3}
[t=54] SUSPEND Task{id=15, new_prio=3, rem=1, exec=3}
[t=55] RESUME Task{id=5, arr=1, prio=3, rem=1, exec=1}
[t=55] RUN    Task{id=5, prio=3}
[t=55] FINISH Task{id=5}
[t=56] RESUME Task{id=12, arr=5, prio=3, rem=1, exec=1}
[t=56] RUN    Task{id=12, prio=3}
[t=56] FINISH Task{id=12}
[t=57] RESUME Task{id=14, arr=6, prio=3, rem=1, exec=1}
[t=57] RUN    Task{id=14, prio=3}
[t=57] FINISH Task{id=14}
[t=58] RESUME Task{id=16, arr=9, prio=3, rem=3, exec=1}
[t=58] RUN    Task{id=16, prio=3}
[t=58] SUSPEND Task{id=16, new_prio=3, rem=2, exec=2}
[t=59] RESUME Task{id=21, arr=16, prio=3, rem=2, exec=1}
[t=59] RUN    Task{id=21, prio=3}
[t=59] SUSPEND Task{id=21, new_prio=3, rem=1, exec=2}
[t=60] RESUME Task{id=22, arr=18, prio=3, rem=1, exec=1}
[t=60] RUN    Task{id=22, prio=3}
[t=60] FINISH Task{id=22}
[t=61] RESUME Task{id=24, arr=23, prio=3, rem=1, exec=1}
[t=61] RUN    Task{id=24, prio=3}
[t=61] FINISH Task{id=24}
[t=62] RESUME Task{id=8, arr=2, prio=3, rem=1, exec=2}
[t=62] RUN    Task{id=8, prio=3}
[t=62] FINISH Task{id=8}
[t=63] RESUME Task{id=10, arr=4, prio=3, rem=2, exec=2}
[t=63] RUN    Task{id=10, prio=3}
[t=63] SUSPEND Task{id=10, new_prio=3, rem=1, exec=3}
[t=64] RESUME Task{id=23, arr=22, prio=3, rem=1, exec=2}
[t=64] RUN    Task{id=23, prio=3}
[t=64] FINISH Task{id=23}
[t=65] RESUME Task{id=15, arr=8, prio=3, rem=1, exec=3}
[t=65] RUN    Task{id=15, prio=3}
[t=65] FINISH Task{id=15}
[t=66] RESUME Task{id=16, arr=9, prio=3, rem=2, exec=2}
[t=66] RUN    Task{id=16, prio=3}
[t=66] SUSPEND Task{id=16, new_prio=3, rem=1, exec=3}
[t=67] RESUME Task{id=21, arr=16, prio=3, rem=1, exec=2}
[t=67] RUN    Task{id=21, prio=3}
[t=67] FINISH Task{id=21}
[t=68] RESUME Task{id=10, arr=4, prio=3, rem=1, exec=3}
[t=68] RUN    Task{id=10, prio=3}
[t=68] FINISH Task{id=10}
[t=69] RESUME Task{id=16, arr=9, prio=3, rem=1, exec=3}
[t=69] RUN    Task{id=16, prio=3}
[t=69] FINISH Task{id=16}
Simulation_Run() bitti. Toplam sure: 70 sn
Simulasyon tamamlandi.
