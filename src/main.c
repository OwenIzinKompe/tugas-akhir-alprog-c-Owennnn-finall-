#include <stdio.h>
#include <string.h>

typedef struct {
    int id;
    char judul[50];
    char matkul[35];
    int menit;
    int prioritas; /* 1 (Santai) sampai 5 (Kritis/Mendesak) */
    int selesai;   /* 0 = Belum, 1 = Selesai */
} Sesi;

void bersihkanBuffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {}
}

void bacaTeks(char *tujuan, int ukuran) {
    if (fgets(tujuan, ukuran, stdin) != NULL) {
        size_t len = strlen(tujuan);
        if (len > 0 && tujuan[len - 1] == '\n') {
            tujuan[len - 1] = '\0';
        }
    }
}

/* Pengingat istirahat mindful (>= 15 menit) agar tidak stress & blank out */
void tampilPengingatIstirahat(int menit, int selesai) {
    if (menit >= 15) {
        int jeda = (menit >= 45) ? 10 : ((menit >= 25) ? 5 : 3);
        printf("\n+------------------------------------------------------------------+\n");
        printf("| [JEDA FOKUS - %2d MENIT] Otak butuh napas sejenak!               |\n", menit);
        printf("| Saran istirahat : %2d menit (jauhkan layar, regangkan bahu,      |\n", jeda);
        printf("|                   minum air putih, tarik napas 4-4-4 detik).    |\n");
        if (selesai) {
            printf("| Catatan         : Sesi tuntas! Jangan langsung gas sesi baru   |\n");
            printf("|                   sebelum pikiran benar-benar segar.            |\n");
        } else {
            printf("| Catatan         : Sesi masih berjalan - istirahat sebentar lebih |\n");
            printf("|                   baik daripada memaksa lanjut sampai blank.    |\n");
        }
        printf("+------------------------------------------------------------------+\n");
    }
}

/* Jadwal lanjutan hari ini setelah selesai membaca/belajar materi ini */
void tampilJadwalHariIni(void) {
    printf("\n=== JADWAL LANJUTAN HARI INI (SETELAH BELAJAR MATERI INI) ===\n");
    printf("1. [Sekarang - Selesai] Pelajari & catat materi sesi ini (mode fokus + jeda >= 15 mnt).\n");
    printf("2. [Jeda Refresh 5-10 mnt] Lepas dari layar, minum air, dan rapikan catatan singkat.\n");
    printf("3. [Sesi Berikutnya - 25 mnt] Lanjut ke Algoritma dan Pemrograman (C) -> latihan array, struct, sorting & searching.\n");
    printf("4. [Sesi Penutup - 20 mnt] Lanjut ke Matematika Teknik atau Rangkaian Listrik -> kerjakan 2-3 soal latihan ringan.\n");
    printf("Tips: Kalau energi mulai turun, pilih 1 tugas kecil saja (micro-task) daripada menumpuk banyak target.\n");
}

/* Rekomendasi materi berikutnya berdasarkan prioritas tertinggi (belum selesai diutamakan) */
void tampilRekomendasiPrioritas(const Sesi data[], int n) {
    if (n == 0) {
        printf("\n[Rekomendasi] Belum ada sesi tersimpan. Tambah 1 sesi prioritas tinggi dulu ya!\n");
        return;
    }

    int idx_terbaik = -1;
    for (int i = 0; i < n; i++) {
        if (idx_terbaik == -1) {
            idx_terbaik = i;
        } else {
            /* Utamakan yang belum selesai; jika sama statusnya, pilih prioritas lebih besar */
            if (!data[i].selesai && data[idx_terbaik].selesai) {
                idx_terbaik = i;
            } else if (data[i].selesai == data[idx_terbaik].selesai &&
                       data[i].prioritas > data[idx_terbaik].prioritas) {
                idx_terbaik = i;
            }
        }
    }

    printf("\n=== REKOMENDASI MATERI BERIKUTNYA (BERDASARKAN PRIORITAS) ===\n");
    printf("Prioritas Utama : [%s] %s (ID %d)\n",
           data[idx_terbaik].matkul, data[idx_terbaik].judul, data[idx_terbaik].id);
    printf("Level Prioritas : %d/5 | Durasi Target: %d menit | Status: %s\n",
           data[idx_terbaik].prioritas, data[idx_terbaik].menit,
           data[idx_terbaik].selesai ? "Selesai (bisa di-review)" : "Belum Selesai");
    tampilPengingatIstirahat(data[idx_terbaik].menit, data[idx_terbaik].selesai);

    printf("\nUrutan materi lain yang layak menyusul:\n");
    int nomor = 1;
    for (int p = 5; p >= 1; p--) {
        for (int i = 0; i < n; i++) {
            if (i != idx_terbaik && data[i].prioritas == p) {
                printf("  %d. [Prio %d | %s] %s (%d mnt)\n",
                       nomor++, data[i].prioritas,
                       data[i].selesai ? "Selesai" : "Belum",
                       data[i].judul, data[i].menit);
            }
        }
    }
}

void tampilMenu(void) {
    printf("\n=============================================\n");
    printf("        POMODORO & FOCUS STUDIO (C)          \n");
    printf("=============================================\n");
    printf("1. Tambah Sesi Belajar\n");
    printf("2. Tampil Daftar & Rekap Fokus\n");
    printf("3. Urutkan Sesi (Prioritas Tertinggi)\n");
    printf("4. Cari Sesi (Berdasarkan ID)\n");
    printf("5. Jadwal Lanjutan Hari Ini & Rekomendasi\n");
    printf("6. Keluar\n");
    printf("Pilih menu (1-6): ");
}

void tambahSesi(Sesi data[], int *n, int maks) {
    if (*n >= maks) {
        printf("[Validasi] Kapasitas sesi sudah penuh (maks %d).\n", maks);
        return;
    }

    Sesi baru;
    printf("ID sesi (angka > 0): ");
    if (scanf("%d", &baru.id) != 1 || baru.id <= 0) {
        bersihkanBuffer();
        printf("[Validasi] ID harus berupa angka positif.\n");
        return;
    }
    bersihkanBuffer();

    printf("Judul / topik sesi: ");
    bacaTeks(baru.judul, sizeof(baru.judul));

    printf("Mata kuliah: ");
    bacaTeks(baru.matkul, sizeof(baru.matkul));

    printf("Durasi fokus dalam menit (1-300): ");
    if (scanf("%d", &baru.menit) != 1 || baru.menit < 1 || baru.menit > 300) {
        bersihkanBuffer();
        printf("[Validasi] Durasi harus berada di rentang 1-300 menit.\n");
        return;
    }

    printf("Tingkat prioritas (1=Santai .. 5=Kritis): ");
    if (scanf("%d", &baru.prioritas) != 1 || baru.prioritas < 1 || baru.prioritas > 5) {
        bersihkanBuffer();
        printf("[Validasi] Prioritas harus berada di rentang 1-5.\n");
        return;
    }

    printf("Status sesi (0=Belum, 1=Selesai): ");
    if (scanf("%d", &baru.selesai) != 1 || (baru.selesai != 0 && baru.selesai != 1)) {
        bersihkanBuffer();
        printf("[Validasi] Status harus 0 atau 1.\n");
        return;
    }
    bersihkanBuffer();

    data[*n] = baru;
    (*n)++;
    printf("[OK] Sesi '%s' berhasil disimpan ke daftar fokus.\n", baru.judul);
    tampilPengingatIstirahat(baru.menit, baru.selesai);
}

void tampilRekap(const Sesi data[], int n) {
    if (n == 0) {
        printf("[Info] Belum ada sesi belajar yang tercatat.\n");
        return;
    }

    int total_menit = 0;
    int selesai = 0;
    int sesi_istirahat = 0;

    printf("\nID   | Topik / Judul                  | Mata Kuliah          | Menit | Prio | Status\n");
    printf("-----+--------------------------------+----------------------+-------+------+--------\n");
    for (int i = 0; i < n; i++) {
        printf("%-4d | %-30.30s | %-20.20s | %-5d | %-4d | %s\n",
               data[i].id, data[i].judul, data[i].matkul,
               data[i].menit, data[i].prioritas,
               data[i].selesai ? "Selesai" : "Belum");
        total_menit += data[i].menit;
        if (data[i].selesai) selesai++;
        if (data[i].menit >= 15) sesi_istirahat++;
    }

    printf("\nRingkasan : %d sesi | %d selesai | Total %d menit | Rata-rata %.1f menit/sesi\n",
           n, selesai, total_menit, (double)total_menit / n);

    if (sesi_istirahat > 0) {
        printf("[Pengingat] Terdapat %d sesi berdurasi >= 15 menit. Jangan lupa ambil jeda agar tidak blank.\n",
               sesi_istirahat);
    }
}

/* Bubble Sort buatan sendiri (prioritas tertinggi ke terendah) */
void urutkanSesi(Sesi data[], int n) {
    if (n == 0) {
        printf("[Info] Belum ada data untuk diurutkan.\n");
        return;
    }

    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - 1 - i; j++) {
            if (data[j].prioritas < data[j + 1].prioritas) {
                Sesi temp = data[j];
                data[j] = data[j + 1];
                data[j + 1] = temp;
            }
        }
    }
    printf("[OK] Sesi berhasil diurutkan dari prioritas tertinggi (5) ke terendah (1).\n");
}

/* Linear Search buatan sendiri berdasarkan ID */
void cariSesi(const Sesi data[], int n) {
    if (n == 0) {
        printf("[Info] Belum ada data untuk dicari.\n");
        return;
    }

    int cari_id;
    printf("Masukkan ID sesi yang dicari: ");
    if (scanf("%d", &cari_id) != 1) {
        bersihkanBuffer();
        printf("[Validasi] Input ID harus berupa angka.\n");
        return;
    }
    bersihkanBuffer();

    for (int i = 0; i < n; i++) {
        if (data[i].id == cari_id) {
            printf("[Ditemukan] %s (%s) - %d menit | Prioritas %d | Status: %s\n",
                   data[i].judul, data[i].matkul, data[i].menit,
                   data[i].prioritas, data[i].selesai ? "Selesai" : "Belum");
            tampilPengingatIstirahat(data[i].menit, data[i].selesai);
            return;
        }
    }
    printf("[Hasil] Sesi dengan ID %d tidak ditemukan.\n", cari_id);
}

int main(void) {
    Sesi data[20] = {
        {101, "Matriks & Operasi Baris", "Matematika Teknik", 25, 5, 1},
        {102, "Rangkaian Seri & Paralel", "Analisis Rangkaian", 40, 4, 0},
        {103, "Struct, Bubble Sort & Linear Search", "Algoritma dan Pemrograman C", 30, 5, 0},
        {104, "Turunan Parsial Dasar", "Matematika Teknik", 20, 2, 1},
        {105, "Karakteristik Dioda", "Elektronika", 15, 3, 0}
    };
    int maks = (int)(sizeof(data) / sizeof(data[0]));
    int n = 5;
    int pilih;

    do {
        tampilMenu();
        if (scanf("%d", &pilih) != 1) {
            bersihkanBuffer();
            printf("[Validasi] Masukkan angka pilihan 1-6.\n");
            continue;
        }
        bersihkanBuffer();

        if (pilih == 1) tambahSesi(data, &n, maks);
        else if (pilih == 2) tampilRekap(data, n);
        else if (pilih == 3) urutkanSesi(data, n);
        else if (pilih == 4) cariSesi(data, n);
        else if (pilih == 5) {
            tampilJadwalHariIni();
            tampilRekomendasiPrioritas(data, n);
        }
        else if (pilih == 6) printf("Sampai jumpa! Jaga ritme belajarmu dan jangan lupa istirahat.\n");
        else printf("[Validasi] Pilihan menu harus antara 1 sampai 6.\n");
    } while (pilih != 6);

    return 0;
}
