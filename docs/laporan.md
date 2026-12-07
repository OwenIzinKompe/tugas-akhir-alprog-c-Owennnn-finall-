# LAPORAN PENGUJIAN DAN DOKUMENTASI PROGRAM POMODORO & FOCUS STUDIO
**(Pelacak Sesi Belajar Berbasis Bahasa C)**

*Tugas Akhir Individu — Algoritma dan Pemrograman (Bahasa C)*

| Keterangan | Detail |
| :--- | :--- |
| **Nama Lengkap** | Owen Romega Perwira. S |
| **NIM** | 2608939 |
| **Kelas** | MKB 1A |
| **Tanggal** | 7-Desember-2026 |

---

## A. Analisis Masalah dan Bukti Empathize

| Aspek Masalah | Deskripsi Keluhan Mahasiswa (Tahap *Empathize*) |
| :--- | :--- |
| **1. Kelelahan Kognitif** | Mahasiswa sering belajar mata kuliah teknis (Matematika Teknik, Analisis Rangkaian, Elektronika, Algoritma Pemrograman) terus-menerus tanpa jeda sehingga mengalami kebuntuan pikiran (*blank out*). |
| **2. Penentuan Prioritas** | Mahasiswa bingung menentukan mata kuliah atau topik mana yang harus didahulukan ketika tugas menumpuk. |
| **3. Evaluasi Progres** | Mahasiswa tidak memiliki catatan terukur mengenai durasi fokus dan progres penyelesaian materi harian. |

---

## B. Solusi dan Batasan Sistem

| Parameter Sistem | Spesifikasi dan Batasan yang Diterapkan |
| :--- | :--- |
| **Solusi Utama** | Perangkat lunak konsol **Pomodoro & Focus Studio** berbahasa C dengan pencatatan sesi belajar, pengingat jeda istirahat otomatis (`>= 15` menit), jadwal belajar lanjutan harian, dan rekomendasi materi prioritas tertinggi. |
| **Antarmuka & Penyimpanan** | Berjalan pada antarmuka terminal berbasis teks (tanpa GUI dan tanpa berkas penyimpanan eksternal). |
| **Kapasitas Larik** | Larik statis `Sesi data[20]` dengan 5 data awal (`n = 5`), tanpa `#define` maupun `enum`; batas larik dihitung lewat `sizeof(data) / sizeof(data[0])`. |
| **Rentang Masukan** | `id > 0`, `menit` antara `1–300`, `prioritas` antara `1–5`, dan status `selesai` bernilai `0` atau `1`. |

---

## C. Rancangan Data, Pembagian Fungsi, dan Pemilihan Algoritma

### Tabel 1. Struktur Data dan Pembagian Fungsi Modular

| Komponen / Fungsi | Peran dan Logika Algoritma |
| :--- | :--- |
| `typedef struct Sesi` | Menyimpan enam medan data: `id` (`int`), `judul` (`char[50]`), `matkul` (`char[35]`), `menit` (`int`), `prioritas` (`int`), dan `selesai` (`int`). |
| `bersihkanBuffer` & `bacaTeks` | Membersihkan sisa karakter `stdin` pasca-`scanf` dan membaca teks berspasi via `fgets`. |
| `tampilPengingatIstirahat` | Mengecek syarat `menit >= 15`; menyarankan jeda 3 mnt (`15–24`), 5 mnt (`25–44`), atau 10 mnt (`>= 45`). |
| `tampilJadwalHariIni` & `tampilRekomendasiPrioritas` | Menampilkan alur jadwal belajar lanjutan harian serta memilih sesi belum selesai dengan prioritas tertinggi sebagai rekomendasi utama. |
| `tambahSesi` & `tampilRekap` | Menambah sesi tervalidasi ke larik serta mencetak tabel rekapitulasi total sesi, jumlah selesai, total menit, dan rata-rata durasi. |
| `urutkanSesi` & `cariSesi` | Mengurutkan prioritas secara menurun (*Bubble Sort*) dan mencari sesi berdasarkan `id` (*Linear Search*). |

### Tabel 2. Alasan Pemilihan Algoritma Sorting dan Searching

| Algoritma | Alasan Pemilihan |
| :--- | :--- |
| **Bubble Sort** | Jumlah elemen larik kecil (`maks = 20`), sehingga kompleksitas $O(n^2)$ tetap instan dan mudah diimplementasikan tanpa fungsi pustaka tambahan. |
| **Linear Search** | Data pada larik diurutkan berdasarkan prioritas (bukan berdasarkan `id`), sehingga *Binary Search* tidak dapat diterapkan langsung tanpa mengacak urutan prioritas pengguna. |

---

## D. Pengujian Fungsional Perangkat Lunak

### Tabel 3. Daftar Kasus Uji dan Hasil Pengujian Fungsional

| No. | Skenario / Input | Hasil Diharapkan | Hasil Aktual | Status | Catatan |
| :---: | :--- | :--- | :--- | :---: | :--- |
| **1** | **Alur normal masukan valid:** Menu 1, ID `106`, Judul `Pointer C`, Matkul `Algoritma`, Menit `25`, Prio `4`, Status `0`. | Data tersimpan ke larik dan muncul pengingat istirahat 5 menit (`>= 15` mnt). | Data tersimpan, `n` bertambah menjadi `6`, dan kotak jeda 5 menit tampil. | Berhasil | Sesuai ritme Pomodoro. |
| **2** | **Kondisi belum ada data:** Jalankan Menu 2, 3, 4, dan 5 saat `n = 0`. | Menampilkan pesan informatif tanpa *crash* atau pembagian nol. | Tampil pesan `[Info] Belum ada sesi...` dan program tetap berjalan normal. | Berhasil | Penjagaan `n == 0` aktif di semua fungsi. |
| **3** | **Pencarian data ditemukan:** Menu 4 dengan input ID `103`. | Menampilkan detail lengkap sesi ID `103` beserta pengingat istirahat. | Tampil `[Ditemukan] Struct, Bubble Sort & Linear Search...` dan kotak jeda 5 mnt. | Berhasil | *Linear Search* akurat pada indeks ke-2. |
| **4** | **Pencarian data tidak ditemukan:** Menu 4 dengan input ID `999`. | Menampilkan pemberitahuan bahwa ID `999` tidak ditemukan. | Tampil `[Hasil] Sesi dengan ID 999 tidak ditemukan.` | Berhasil | Seluruh indeks `0..n-1` diperiksa. |
| **5** | **Pengurutan urutan belum teratur:** Data awal berprioritas acak (`5, 4, 5, 2, 3`) lalu pilih Menu 3 dan 2. | Urutan prioritas tersusun menurun menjadi `5, 5, 4, 3, 2`. | Data terurut menurun sesuai harapan saat dicek kembali di Menu 2. | Berhasil | *Bubble Sort* menukar elemen `struct` utuh. |
| **6** | **Validasi masukan tidak valid:** Input huruf `abc` pada menu, durasi `0`/`500`, prioritas `6`, status `2`. | Masukan ditolak dengan pesan `[Validasi]` dan bebas *infinite loop*. | Semua masukan salah ditolak dengan pesan jelas dan menu tampil kembali normal. | Berhasil | Fungsi `bersihkanBuffer` bekerja baik. |
| **7** | **Jadwal harian & rekomendasi prioritas:** Pilih Menu 5 pada kondisi awal. | Menampilkan jadwal lanjutan harian dan merekomendasikan ID `103` (Prio 5, Belum). | Jadwal 4 langkah tampil dan ID `103` dipilih di atas ID `101` (Prio 5, Selesai). | Berhasil | Prioritas belum selesai didahulukan. |
| **8** | **Kapasitas larik penuh:** Pilih Menu 1 saat jumlah data `n == 20`. | Penambahan ditolak dengan pesan kapasitas penuh (`maks 20`). | Tampil `[Validasi] Kapasitas sesi sudah penuh (maks 20).` | Berhasil | Mencegah *buffer overflow* larik. |

**Catatan Kegagalan Sementara dan Dugaan Penyebabnya:**  
Pada pengujian awal fitur penambahan sesi dan pemilihan menu, sempat terjadi kegagalan alur masukan berupa terlewatnya isian `Judul / topik sesi` serta perulangan menu tanpa henti saat pengguna mengetikkan huruf. Dugaan penyebabnya adalah karakter *newline* (`\n`) atau karakter non-angka yang tertinggal di *buffer* `stdin` setelah pemanggilan `scanf("%d", ...)`, sehingga `fgets` langsung membaca baris kosong dan `scanf` berikutnya gagal mencocokkan format angka.

---

## E. Catatan Proses Pengembangan

### Tabel 4. Log Catatan Proses Pengembangan Perangkat Lunak

| Tahap / Tanggal | Pekerjaan yang Dilakukan | Kendala atau Keputusan | Perubahan yang Dibuat |
| :--- | :--- | :--- | :--- |
| **Tahap 1**<br>1 Desember | Membangun kerangka pelacak sesi belajar (`struct Sesi`, Menu 1–5, rekap, *Bubble Sort*, dan *Linear Search*). | **Keputusan desain:** larangan memakai `#define` dan `enum` agar mahasiswa memahami kalkulasi memori larik secara langsung. | Menghitung kapasitas larik memakai `sizeof(data)/sizeof(data[0])` serta inisialisasi 5 data contoh awal. |
| **Tahap 2**<br>2 Desember | Menambahkan ambang peringatan istirahat `>= 15` menit serta fitur jadwal harian dan rekomendasi prioritas (Menu 5). | **Kendala:** pengguna membutuhkan panduan kapan harus berhenti sejenak agar tidak *blank out* dan materi apa yang dipelajari berikutnya. | Membuat `tampilPengingatIstirahat()`, `tampilJadwalHariIni()`, dan `tampilRekomendasiPrioritas()`. |
| **Tahap 3**<br>4 Desember | Memperbaiki penanganan *buffer* masukan `stdin` setelah `scanf` serta validasi input angka pada menu dan form sesi. | **Kendala:** `fgets` terlewati setelah `scanf("%d")` karena sisa `\n` di *buffer* dan menu berulang saat diinput huruf. | Menambahkan fungsi `bersihkanBuffer()` serta pengecekan nilai balik `scanf(...) != 1`. |

### Cuplikan Kode Sebelum dan Sesudah Perbaikan Penanganan Buffer

```c
/* SEBELUM PERBAIKAN */
printf("ID sesi (angka > 0): ");
scanf("%d", &baru.id);
printf("Judul / topik sesi: ");
bacaTeks(baru.judul, sizeof(baru.judul)); /* terlewati akibat sisa '\n' */

/* SESUDAH PERBAIKAN */
printf("ID sesi (angka > 0): ");
if (scanf("%d", &baru.id) != 1 || baru.id <= 0) {
    bersihkanBuffer();
    printf("[Validasi] ID harus berupa angka positif.\n");
    return;
}
bersihkanBuffer();
printf("Judul / topik sesi: ");
bacaTeks(baru.judul, sizeof(baru.judul));