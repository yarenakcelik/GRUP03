# GRUP03 - FreeRTOS PC Scheduler Simülasyonu
**Sakarya Üniversitesi Bilgisayar Mühendisliği - İşletim Sistemleri Projesi**

Bu proje, FreeRTOS görev zamanlayıcısının (scheduler) çalışma mantığını PC üzerinde (Linux/POSIX) simüle etmek amacıyla geliştirilmiştir.

## 👥 Grup Üyeleri
* **B231210087 - Yaren Akçelik**
* **B231210025 - Ceyda Karabulut**
* **B231210067 - Yağız Berke Su**
* **B231210069 - Yiğit Yılmaz**
* **B231210007 - Yusuf Emir Ekinci** (Reporter & Quality Control)

## 🚀 Proje Özellikleri ve Algoritma
Simülasyon, 4 seviyeli bir öncelik kuyruğu yapısı kullanır:

1.  **Öncelik 0 (Real-Time):**
    * **Algoritma:** FCFS (First Come First Served).
    * **Davranış:** Non-Preemptive (Kesintisiz). Bir RT görevi işlemciyi aldığında bitene kadar çalışır.

2.  **Öncelik 1 ve Üzeri (Kullanıcı Görevleri):**
    * **Algoritma:** Çok Seviyeli Geri Beslemeli Kuyruk (MLFQ).
    * **Zaman Kuantumu:** 1 saniye.
    * **Davranış:** Süresi dolan görev bir alt önceliğe düşürülür (Örn: 1 -> 2 -> 3...).
    * **Öncelik 3+:** Düşük öncelikli görevler Round Robin (Çevrimsel) usulü çalışır.

3.  **20 Saniye Kuralı (Zaman Aşımı):**
    * Bir görev sisteme giriş yaptıktan sonra 20 saniye içinde tamamlanamazsa (bekleme süresi dahil), sistem tarafından otomatik olarak sonlandırılır (zamanasimi).

## Kurulum ve Çalıştırma

Projeyi derlemek için sisteminizde `gcc` ve `make` araçlarının yüklü olması gerekir.

### 1. Derleme
Terminali proje dizininde açın ve aşağıdaki komutu girin:
```bash 
make
```
### 2. Çalıştırma
Simülasyonu başlatmak için giriş dosyasını parametre olarak verin:
```bash 
./freertos_sim giris.txt
```
### 3.Temizleme
Derleme dosyalarını temizlemek için:
```bash 
make clean
```

### Test Çıktısı
Scheduler_Init() cagirildi.

Simulation_Run() basladi. Girdi dosyasi: giris.txt

0.0000 sn proses basladi      (id:0001   oncelik:1  kalan sure:2 sn)

1.0000 sn proses askida       (id:0001   oncelik:2  kalan sure:1 sn)

1.0000 sn proses basladi      (id:0002   oncelik:0  kalan sure:1 sn)

2.0000 sn proses sonlandi     (id:0002   oncelik:0  kalan sure:0 sn)

2.0000 sn proses basladi      (id:0003   oncelik:0  kalan sure:3 sn)

3.0000 sn proses yurutuluyor  (id:0003   oncelik:0  kalan sure:2 sn)

4.0000 sn proses yurutuluyor  (id:0003   oncelik:0  kalan sure:1 sn)

5.0000 sn proses sonlandi     (id:0003   oncelik:0  kalan sure:0 sn)

5.0000 sn proses basladi      (id:0006   oncelik:0  kalan sure:4 sn)

6.0000 sn proses yurutuluyor  (id:0006   oncelik:0  kalan sure:3 sn)

...

30.0000 sn proses sonlandi     (id:0020   oncelik:0  kalan sure:0 sn)

30.0000 sn proses zamanasimi   (id:0013   oncelik:1  kalan sure:2 sn)

31.0000 sn proses zamanasimi   (id:0015   oncelik:1  kalan sure:4 sn)

...

46.0000 sn proses zamanasimi   (id:0024   oncelik:3  kalan sure:2 sn)

47.0000 sn proses zamanasimi   (id:0023   oncelik:3  kalan sure:2 sn)

Simulation_Run() bitti. Toplam sure: 48 sn

Simulasyon tamamlandi.