# CATATAN PROSES PENGEMBANGAN — POMODORO & FOCUS STUDIO
**(Pelacak Sesi Belajar & Fokus Berbasis Bahasa C)**

| Keterangan | Detail |
| :--- | :--- |
| **Nama Lengkap** | Owen Romega Perwira. S |
| **NIM** | 2608939 |
| **Kelas** | MKB 1A |
| **Periode** | 1 Desember – 4 Desember 2026 |

---

## Ringkasan Alur Proses dari Awal Percakapan

| Tahap / Tanggal | Pekerjaan yang Dilakukan | Kendala / Keputusan | Perubahan yang Dibuat |
| :--- | :--- | :--- | :--- |
| **Tahap 1**<br>(1 Desember)<br>Inisialisasi & Struktur Dasar | Menyusun pelacak sesi belajar berbasis terminal memakai `typedef struct Sesi`, larik `Sesi data[20]` (5 data awal), *Bubble Sort* prioritas, dan *Linear Search* ID. | **Keputusan desain:** tidak memakai `#define` maupun `enum` agar ukuran larik dan memori terlihat langsung. | Menggunakan `sizeof(data) / sizeof(data[0])` untuk batas larik serta menambahkan fungsi `bersihkanBuffer()` dan `bacaTeks()`. |
| **Tahap 2**<br>(2 Desember)<br>Integrasi Fitur Pomodoro | Mengembangkan aplikasi agar lebih *relatable* dengan ritme belajar mahasiswa melalui pengingat istirahat otomatis, jadwal lanjutan harian, dan rekomendasi materi prioritas. | **Kendala:** belajar terus-menerus memicu kelelahan/*blank out*, dan pengguna butuh panduan alur belajar serta urutan topik mendesak. | Menambahkan `tampilPengingatIstirahat()` (aktif untuk sesi `>= 15` menit dengan saran jeda bertahap 3, 5, atau 10 menit), `tampilJadwalHariIni()`, dan `tampilRekomendasiPrioritas()`. |
| **Tahap 3**<br>(4 Desember)<br>Perbaikan Buffer & Validasi Input | Menguji dan memperbaiki perilaku masukan pada `tambahSesi` dan pembacaan menu utama. | **Kendala:** sisa karakter *newline* (`\n`) setelah `scanf("%d")` membuat `fgets` terlewati dan input huruf memicu perulangan menu. | Memperkuat pemanggilan `bersihkanBuffer()` dan validasi nilai balik `scanf(...) != 1` sebelum memproses masukan. |
| **Tahap 4**<br>(4 Desember)<br>Penataan Ruang Kerja VS Code | Merapikan struktur folder proyek di VS Code Explorer (`C:\alprogs`), alur kompilasi `gcc`, serta diagram alir (*flowchart*) program. | **Keputusan/kebutuhan:** memisahkan berkas sumber/dokumentasi dengan hasil kompilasi (`.exe`) serta merapikan *flowchart* agar muat dalam 1 halaman. | Mengarahkan keluaran `gcc` ke folder terpisah (`build` / `output`), menyusun *flowchart* 1 halaman, dan menstandarkan format dokumen ke Markdown (`.md`) untuk VS Code. |
| **Tahap 5**<br>(4 Desember)<br>Penyusunan Dokumentasi & Pengujian | Menyusun dokumen Usulan Masalah, Rancangan Program, Laporan Pengujian, dan Catatan Proses sesuai ketentuan tugas akhir. | **Kebutuhan:** format harus mudah dibaca/dipratinjau di VS Code, memuat tabel pengujian lengkap, dan mencantumkan tanggal tiap tahap. | Menyusun seluruh berkas dalam format Markdown bertabel dengan 7–8 kasus uji (alur normal, data kosong, pencarian ada/tidak, pengurutan, validasi, kapasitas penuh, dan fitur Pomodoro). |

---

## Cuplikan Sebelum dan Sesudah Perbaikan Utama

```text
[SEBELUM PERBAIKAN - Sisa '\n' setelah scanf membuat bacaTeks terlewati]
scanf("%d", &baru.id);
bacaTeks(baru.judul, sizeof(baru.judul));

[SESUDAH PERBAIKAN - Buffer dibersihkan sebelum membaca teks berspasi]
if (scanf("%d", &baru.id) != 1 || baru.id <= 0) {
    bersihkanBuffer();
    printf("[Validasi] ID harus berupa angka positif.\n");
    return;
}
bersihkanBuffer();
bacaTeks(baru.judul, sizeof(baru.judul));