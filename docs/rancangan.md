 # RANCANGAN PROGRAM POMODORO DAN FOCUS STUDIO
**(Pelacak Sesi Belajar dan Fokus Berbasis Bahasa C)**

*Tugas Akhir Individu — Algoritma dan Pemrograman (Bahasa C)*

| Keterangan | Detail |
| :--- | :--- |
| **Nama Lengkap** | Owen Romega Perwira. S |
| **NIM** | 2608939 |
| **Kelas** | MKB 1A |
| **Tanggal** | 4 Desember 2026 |

---

![alt text](<WhatsApp Image 2026-12-06 at 18.36.25.jpeg>)


# Pernyataan dan Dokumentasi Penggunaan AI — Pomodoro & Focus Studio

- **Nama Lengkap:** Owen Romega Perwira. S
- **NIM:** 2608939
- **Kelas:** MKB 1A
- **Mata Kuliah:** Algoritma dan Pemrograman (Bahasa C)
- **Tanggal:** 7 Desember 2026

---

## 1. Ringkasan Peran dan Batasan Penggunaan AI

- **Peran AI:** Digunakan secara terbatas sebagai asisten pencarian referensi, peninjau perbaikan kode program, dan bantu perapian format dokumentasi Markdown.
- **Tanggung Jawab Mandiri:** Perancangan logika algoritma, penulisan kode akhir pada `main.c`, pengujian seluruh skenario di terminal, serta perekaman video presentasi dikerjakan dan diverifikasi secara mandiri oleh mahasiswa.

---

## 2. Rincian Log Penggunaan AI

| Kategori | Kendala & Kebutuhan | Bantuan & Solusi AI | Tindakan Mandiri |
| :--- | :--- | :--- | :--- |
| **Referensi Proyek & Materi** | Membutuhkan ide judul proyek, rumusan tujuan proyek, panduan instalasi GCC, serta aplikasi perekam layar presentasi. | Merekomendasikan judul **Pomodoro & Focus Studio**, kerangka tujuan proyek, perintah kompilasi GCC, dan saran memakai **OBS Studio**. | Menentukan judul serta tujuan akhir, menginstal GCC dan OBS Studio, lalu merekam video presentasi secara mandiri. |
| **Perbaikan Kode Program (C)** | Input teks setelah `scanf("%d")` terlewati, menu *infinite loop* saat diisi huruf, serta aturan larik tanpa `#define` dan `enum`. | Menyarankan pemakaian `sizeof(data) / sizeof(data[0])`, penambahan fungsi `bersihkanBuffer()`, dan validasi `scanf(...) != 1`. | Menerapkan perbaikan pada `main.c` dan menguji ulang 8 skenario kasus uji di terminal hingga berjalan stabil. |
| **Perapian Markdown (VS Code)** | Membutuhkan susunan seluruh dokumen proyek agar rapi menggunakan tabel saat dipratinjau di VS Code. | Menyusun format tabel Markdown yang sejajar, tata letak gambar *flowchart*, serta kerangka `README.md` sesuai ketentuan tugas. | Mengisi data uji nyata, menyisipkan gambar dan tautan repositori, serta memeriksa pratinjau (`Ctrl + Shift + V`) di VS Code. |

---

## 3. Pernyataan Integritas Akademik

- **Kejujuran Dokumentasi:** Seluruh catatan penggunaan AI di atas disusun secara jujur dan transparan sesuai bantuan yang diterima selama pengerjaan proyek.
- **Pemahaman Kode:** Seluruh alur program, penggunaan `struct`, larik statis, fungsi modular, pengurutan (*Bubble Sort*), dan pencarian (*Linear Search*) dipahami sepenuhnya oleh penulis.








## A. Latar Belakang Masalah dan Tujuan Perancangan

Mahasiswa sering mengalami penurunan konsentrasi, kelelahan kognitif (*burnout*), dan kebuntuan pikiran (*blank out*) saat belajar mandiri karena durasi belajar dilakukan secara terus-menerus tanpa jeda terukur serta tanpa urutan prioritas mata kuliah yang jelas. Untuk menjawab permasalahan tersebut, dirancang perangkat lunak terminal **Pomodoro dan Focus Studio** berbasis bahasa pemrograman C yang mengadopsi ritme belajar Pomodoro.

Tujuan utama perancangan sistem ini meliputi empat aspek fungsional:
1. Mencatat dan mengelola daftar sesi belajar mandiri secara terstruktur di dalam memori program.
2. Menyajikan rekapitulasi total sesi, jumlah sesi selesai, akumulasi waktu belajar, dan rata-rata durasi fokus.
3. Mengurutkan daftar sesi berdasarkan tingkat prioritas tertinggi serta mencari sesi tertentu berdasarkan nomor identitas.
4. Memberikan pengingat jeda istirahat otomatis untuk sesi berdurasi 15 menit atau lebih, jadwal belajar lanjutan harian, serta rekomendasi materi prioritas berikutnya.

---

## B. Batasan Sistem dan Spesifikasi Teknis

Batasan perancangan perangkat lunak ditetapkan agar sesuai dengan standar pemrograman terstruktur dalam bahasa C:
1. Aplikasi berjalan pada lingkungan terminal/konsol berbasis teks tanpa antarmuka grafis maupun berkas basis data eksternal.
2. Penyimpanan data menggunakan larik (*array*) statis bertipe bentukan `Sesi data[20]` berkapasitas maksimum 20 rekaman dengan lima data simulasi awal (`n = 5`).
3. Kapasitas maksimum larik dihitung secara dinamis dari ukuran memori menggunakan ekspresi `sizeof(data) / sizeof(data[0])` tanpa direktif praprosesor `#define` maupun tipe enumerasi `enum`.
4. Pengurutan data menggunakan algoritma *Bubble Sort* buatan sendiri, sedangkan pencarian data menggunakan algoritma *Linear Search* buatan sendiri.
5. Seluruh keluaran teks terminal menggunakan karakter standar ASCII agar tampil bersih tanpa galat penyandian (*encoding*) pada konsol Windows maupun Linux.

---

## C. Rancangan Struktur Data

Seluruh atribut pencatatan sesi belajar dikelompokkan ke dalam tipe data `typedef struct Sesi` agar pengelolaan data dalam larik dan pertukaran elemen saat pengurutan berlangsung secara utuh.

### Tabel 1. Rancangan Struktur Data `struct Sesi`

| Nama Medan | Tipe Data | Batasan Nilai | Deskripsi Fungsi |
| :--- | :--- | :--- | :--- |
| `id` | `int` | Bilangan bulat `> 0` | Nomor identitas unik sesi belajar sebagai kunci pencarian. |
| `judul` | `char[50]` | Maksimal 49 karakter | Judul atau topik spesifik materi yang dipelajari (mendukung spasi). |
| `matkul` | `char[35]` | Maksimal 34 karakter | Nama mata kuliah yang berkaitan dengan sesi fokus. |
| `menit` | `int` | `1` sampai `300` | Durasi fokus belajar dalam menit; nilai `>= 15` memicu pengingat jeda. |
| `prioritas` | `int` | `1` sampai `5` | Tingkat urgensi sesi (`1` = Santai sampai `5` = Kritis/Mendesak). |
| `selesai` | `int` | `0` atau `1` | Status penyelesaian (`0` = Belum selesai, `1` = Selesai). |

---

## D. Rancangan Arsitektur dan Pembagian Fungsi Modular

Program dirancang secara modular dengan memisahkan fungsi utilitas masukan, fitur pendamping Pomodoro, pengolahan larik utama, dan pengendali alur menu ke dalam sebelas fungsi utama pada `main.c`.

### Tabel 2. Rancangan Pembagian Fungsi Modular pada `main.c`

| Prototipe Fungsi | Tanggung Jawab dan Logika Proses |
| :--- | :--- |
| `void bersihkanBuffer(void)` | Membersihkan sisa karakter pada `stdin` hingga `'\n'` atau `EOF` untuk mencegah pembacaan masukan terlewati. |
| `void bacaTeks(char *tujuan, int ukuran)` | Membaca teks beserta spasi menggunakan `fgets` dan menghapus karakter baris baru di akhir string. |
| `void tampilPengingatIstirahat(int menit, int selesai)` | Menampilkan kotak pengingat jeda apabila `menit >= 15` dengan saran istirahat bertahap: 3 menit (15–24 mnt), 5 menit (25–44 mnt), atau 10 menit (`>= 45` mnt). |
| `void tampilJadwalHariIni(void)` | Menampilkan panduan jadwal belajar lanjutan harian setelah sesi berjalan selesai, diselingi jeda penyegaran 5–10 menit antar mata kuliah. |
| `void tampilRekomendasiPrioritas(const Sesi data[], int n)` | Memilih satu materi prioritas utama (mengutamakan status belum selesai dengan nilai prioritas tertinggi) serta menampilkan daftar urutan materi penyusul. |
| `void tampilMenu(void)` | Menampilkan antarmuka menu utama program dengan enam pilihan fitur (`1` sampai `6`). |
| `void tambahSesi(Sesi data[], int *n, int maks)` | Memvalidasi kapasitas larik dan setiap masukan atribut sesi, menyimpan rekaman ke `data[*n]`, menambah `*n`, lalu memanggil pengingat istirahat. |
| `void tampilRekap(const Sesi data[], int n)` | Mencetak tabel seluruh sesi, menghitung total sesi, jumlah selesai, total menit, rata-rata durasi, serta jumlah sesi berdurasi `>= 15` menit. |
| `void urutkanSesi(Sesi data[], int n)` | Mengurutkan larik secara menurun berdasarkan medan `prioritas` menggunakan algoritma *Bubble Sort*. |
| `void cariSesi(const Sesi data[], int n)` | Mencari sesi berdasarkan `id` menggunakan *Linear Search* dan menampilkan pengingat istirahat pada hasil yang ditemukan. |
| `int main(void)` | Menginisialisasi larik `data[20]` dengan 5 data awal, menghitung `maks`, dan menjalankan perulangan `do ... while (pilih != 6)`. |

---

## E. Rancangan Antarmuka Terminal

Interaksi pengguna dirancang sederhana dan informatif melalui tampilan menu utama serta kotak peringatan jeda fokus berbasis karakter ASCII sebagaimana ditampilkan pada cuplikan antarmuka berikut:

```text
=============================================
        POMODORO & FOCUS STUDIO (C)          
=============================================
1. Tambah Sesi Belajar
2. Tampil Daftar & Rekap Fokus
3. Urutkan Sesi (Prioritas Tertinggi)
4. Cari Sesi (Berdasarkan ID)
5. Jadwal Lanjutan Hari Ini & Rekomendasi
6. Keluar
Pilih menu (1-6): 

+------------------------------------------------------------------+
| [JEDA FOKUS - 30 MENIT] Otak butuh napas sejenak!               |
| Saran istirahat :  5 menit (jauhkan layar, regangkan bahu,      |
|                   minum air putih, tarik napas 4-4-4 detik).    |
| Catatan         : Sesi masih berjalan - istirahat sebentar lebih |
|                   baik daripada memaksa lanjut sampai blank.    |
+------------------------------------------------------------------+