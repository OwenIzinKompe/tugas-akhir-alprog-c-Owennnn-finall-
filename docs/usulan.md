# USULAN MASALAH TUGAS AKHIR INDIVIDU
**Mata Kuliah: Algoritma dan Pemrograman C**  
**Judul Proyek: Pelacak Sesi Belajar dan Fokus (Pomodoro / Micro-Task Log)**

| Keterangan | Detail |
| :--- | :--- |
| **Nama Lengkap** | Owen Romega Perwira. S |
| **NIM** | 2608939 |
| **Kelas** | MKB 1A |
| **Tanggal** | 3 Desember 2026 |

---

## 1. Konteks dan Calon Pengguna

Permasalahan ini muncul dalam aktivitas belajar mandiri maupun pengerjaan tugas perkuliahan sehari-hari. Untuk menjaga konsentrasi, mahasiswa kerap membagi beban tugas menjadi blok waktu fokus singkat berdurasi 25 hingga 50 menit (*Pomodoro*) atau daftar tugas kecil harian (*micro-task*). Calon pengguna program ini adalah mahasiswa yang membutuhkan pencatatan sesi belajar secara ringan melalui antarmuka terminal tanpa bergantung pada aplikasi berantarmuka grafis yang kompleks.

---

## 2. Masalah dan Cara Penanganan Saat Ini

Selama ini, sesi belajar sering kali tidak terdokumentasi secara sistematis dan hanya mengandalkan ingatan, catatan lepas, atau pewaktu (*timer*) ponsel. Kondisi tersebut mengakibatkan mahasiswa:
* Kesulitan mengukur total waktu fokus yang efektif tercapai.
* Lupa membedakan sesi yang sudah selesai dan tertunda.
* Cenderung mendahulukan tugas ringan daripada tugas berprioritas tinggi karena catatan tidak terurut.
* Harus memeriksa catatan satu per satu ketika menelusuri riwayat topik tertentu.

---

## 3. Bukti Tahap Empathize

Berdasarkan pengamatan dan pengalaman pribadi selama masa perkuliahan dengan beberapa tugas yang berjalan bersamaan, pembagian waktu saya dengan sesi-sesi pendek memang membantu memulai pekerjaan. Namun, tanpa jadwal yang terstruktur, pencatatan hasil tiap sesi menjadi tidak sesuai sehingga evaluasi durasi belajar per mata kuliah serta penentuan prioritas tugas berikutnya tidak terukur secara jelas.

---

## 4. Solusi dan Batasan Proyek

Program terminal berbasis bahasa C bertajuk **Pelacak Sesi Belajar dan Fokus** dirancang untuk menyimpan data sesi belajar di memori serta mengolahnya menjadi informasi yang bermakna, yakni:
* Rekapitulasi statistik (total sesi, jumlah sesi selesai, total durasi fokus, dan rata-rata durasi).
* Pengurutan daftar berdasarkan tingkat prioritas.
* Pencarian rincian sesi secara cepat.

Adapun batasan proyek meliputi:
* Pengoperasian berbasis teks di terminal tanpa antarmuka grafis (*graphical user interface*).
* Tanpa koneksi internet maupun basis data.
* Tanpa pewaktu hitung mundur waktu nyata (*real-time*).
* Penyimpanan data sementara selama program berjalan.

---

## 5. Rencana Struktur Data, Sorting, dan Searching

### Tabel 1. Rancangan Struktur Data dan Algoritma Program

| Komponen | Rancangan Teknis |
| :--- | :--- |
| **Struktur Data (`array of struct`)** | Menggunakan `struct Sesi` berkapasitas 20 data dengan 5 data contoh awal. Atribut terdiri atas `id` (bilangan bulat), `judul` (larik karakter), `matkul` (larik karakter), `menit` (rentang 1–300), `prioritas` (skala 1–5), dan `selesai` (`0` = belum, `1` = selesai). |
| **Algoritma Sorting** | *Bubble Sort* buatan sendiri untuk mengurutkan sesi secara menurun (*descending*) berdasarkan atribut `prioritas` (skala 5 hingga 1) agar tugas paling mendesak tampil di urutan awal. |
| **Algoritma Searching** | *Linear Search* buatan sendiri untuk menelusuri rincian sesi berdasarkan atribut `id` (atau kata kunci judul) tanpa mensyaratkan data terurut terhadap kunci pencarian terlebih dahulu. |
