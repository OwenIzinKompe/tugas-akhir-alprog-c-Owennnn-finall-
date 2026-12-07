# Pomodoro & Focus Studio (Pelacak Sesi Belajar & Fokus Berbasis Terminal C)

- **Nama Lengkap:** Owen Romega Perwira. S
- **NIM:** 2608939
- **Kelas:** MKB 1A
- **Mata Kuliah:** Algoritma dan Pemrograman (Bahasa C)
- **Tanggal:** 7 Desember 2026

---

## 1. Ringkasan Masalah, Calon Pengguna, Solusi, dan Batasan

- **Ringkasan Masalah:** Mahasiswa sering belajar terus-menerus tanpa jeda sehingga mengalami kelelahan kognitif (*burnout* / *blank out*), kesulitan menentukan urutan prioritas tugas saat beban belajar menumpuk, dan belum memiliki catatan durasi fokus maupun progres sesi yang terukur.
- **Calon Pengguna:** Mahasiswa tingkat awal/menengah (khususnya program studi teknik/komputasi seperti Mekatronika dan Kecerdasan Buatan) atau pelajar mandiri yang membutuhkan pelacak sesi belajar berbasis terminal yang ringan, cepat, dan terstruktur.
- **Solusi:** Aplikasi konsol berbahasa C bernama **Pomodoro & Focus Studio** yang menyediakan pencatatan sesi belajar, rekapitulasi durasi dan status selesai, pengingat jeda istirahat otomatis untuk sesi berdurasi minimal 15 menit, panduan jadwal belajar lanjutan harian, serta rekomendasi materi berdasarkan prioritas tertinggi.
- **Batasan Sistem:**
  - Berjalan di terminal berbasis teks tanpa antarmuka grafis (GUI) dan tanpa penyimpanan berkas/basis data eksternal.
  - Menggunakan larik statis `Sesi data[20]` (5 data awal, `n = 5`) tanpa `#define` maupun `enum`; jumlah kapasitas dihitung menggunakan `sizeof(data) / sizeof(data[0])`.
  - Validasi rentang masukan: `id > 0`, `menit` pada rentang `1–300`, `prioritas` pada rentang `1–5`, dan status selesai `0` atau `1`.

---

## 2. Daftar Fitur dan Pemetaan Konsep

| Fitur / Konsep | Implementasi / Logika | Lokasi Fungsi / Berkas |
| :--- | :--- | :--- |
| **Tambah & Rekap Sesi** | Menambah sesi tervalidasi (`tambahSesi`) serta menampilkan daftar sesi, status selesai, total menit, dan rata-rata durasi (`tampilRekap`). | `main.c` (`tambahSesi`, `tampilRekap`) |
| **Input & Pembersih Buffer** | Membersihkan sisa karakter *newline* / input tidak valid di `stdin` (`bersihkanBuffer`) dan membaca teks berspasi secara aman via `fgets` (`bacaTeks`). | `main.c` (`bersihkanBuffer`, `bacaTeks`) |
| **Fitur Pomodoro & Rekomendasi** | Menampilkan saran jeda istirahat untuk durasi `>= 15` menit (`tampilPengingatIstirahat`), jadwal lanjutan harian (`tampilJadwalHariIni`), dan prioritas belum selesai tertinggi (`tampilRekomendasiPrioritas`). | `main.c` (`tampilPengingatIstirahat`, `tampilJadwalHariIni`, `tampilRekomendasiPrioritas`) |
| **Array of Struct** | Larik statis `Sesi data[20]` bertipe `typedef struct Sesi` (`id`, `judul`, `matkul`, `menit`, `prioritas`, `selesai`), dihitung batas kapasitasnya melalui `sizeof(data) / sizeof(data[0])`. | `main.c` (`struct Sesi`, `main`) |
| **Sorting (Bubble Sort)** | Mengurutkan elemen larik sesi berdasarkan `prioritas` secara menurun (`urutkanSesi`). | `main.c` (`urutkanSesi`) |
| **Searching (Linear Search)** | Mencari data sesi berdasarkan `id` secara berurutan dari indeks awal (`cariSesi`). | `main.c` (`cariSesi`) |

---

## 3. Compiler, Lingkungan Pengujian, Kompilasi, Menjalankan, dan Contoh Penggunaan

- **Compiler & Lingkungan Pengujian:** GCC pada Windows 11 (64-bit) menggunakan Command Prompt / PowerShell / VS Code Integrated Terminal.
- **Perintah Kompilasi:**
  ```bash
  gcc -Wall -Wextra -std=c11 main.c -o output/pelacak.exe


  4. Tautan Dokumen Repositori dan Video Presentasi
Usulan: [https://github.com/OwenIzinKompe/tugas-akhir-alprog-c-Owennnn-finall-/blob/main/docs/usulan.md#usulan-masalah-tugas-akhir-individu]

Rancangan: [https://github.com/OwenIzinKompe/tugas-akhir-alprog-c-Owennnn-finall-/blob/main/docs/rancangan.md#rancangan-program-pomodoro-dan-focus-studio]

Laporan: [https://github.com/OwenIzinKompe/tugas-akhir-alprog-c-Owennnn-finall-/blob/main/docs/laporan.md#laporan-pengujian-dan-dokumentasi-program-pomodoro--focus-studio]

Pengujian: [https://github.com/OwenIzinKompe/tugas-akhir-alprog-c-Owennnn-finall-/blob/main/docs/pengujian.md#laporan-pengujian-dan-dokumentasi-program-pomodoro--focus-studio]

Catatan Proses: [https://github.com/OwenIzinKompe/tugas-akhir-alprog-c-Owennnn-finall-/blob/main/docs/catatan%20proses.md#catatan-proses-pengembangan--pomodoro--focus-studio]

Pernyataan Penggunaan AI: [https://github.com/OwenIzinKompe/tugas-akhir-alprog-c-Owennnn-finall-/blob/main/docs/penggunaan%20ai.md#pernyataan-dan-dokumentasi-penggunaan-ai--pomodoro--focus-studio]

Link Video Presentasi: [https://youtu.be/MNHvtoh_8Ao?si=iKjRgPkOLUd8fu0l]

Keterbatasan Program dan Sumber Pustaka / Kode
Keterbatasan Program:

1. Data sesi disimpan sementara di memori (RAM) saat program berjalan dan akan hilang ketika aplikasi ditutup karena tidak menggunakan penyimpanan file atau basis data eksternal.

2. Belum tersedia fitur pengubahan (edit) atau penghapusan (delete) sesi yang sudah tercatat di dalam larik.

Sumber Pustaka & Kode: Menggunakan pustaka standar bahasa C (<stdio.h>, <string.h>) serta struktur data, fungsi, dan algoritma yang disusun secara mandiri untuk keperluan tugas akhir mata kuliah.[cite: 4]