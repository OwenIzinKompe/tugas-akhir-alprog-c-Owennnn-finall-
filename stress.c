#include <stdio.h>
#include <string.h>

#define MAKS 20

typedef struct {
    int id;
    char judul[50];
    char matkul[35];
    int menit;
    int prioritas; /* 1 sampai 5 */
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

void tampilMenu(void) {
    printf("\n=== PELACAK SESI BELAJAR ===\n");
    printf("1. Tambah Sesi\n");
    printf("2. Tampil & Rekap\n");
    printf("3. Urutkan (Prioritas)\n");
    printf("4. Cari (ID)\n");
    printf("5. Keluar\n");
    printf("Pilih: ");
}

void tambahSesi(Sesi data[], int *n) {
    if (*n >= MAKS) {
        printf("[Validasi] Data sudah penuh (maks %d).\n", MAKS);
        return;
    }

    Sesi baru;
    printf("ID (angka > 0): ");
    if (scanf("%d", &baru.id) != 1 || baru.id <= 0) {
        bersihkanBuffer();
        printf("[Validasi] ID harus angka positif.\n");
        return;
    }
    bersihkanBuffer();

    printf("Judul sesi: ");
    bacaTeks(baru.judul, sizeof(baru.judul));

    printf("Mata kuliah: ");
    bacaTeks(baru.matkul, sizeof(baru.matkul));

    printf("Durasi menit (1-300): ");
    if (scanf("%d", &baru.menit) != 1 || baru.menit < 1 || baru.menit > 300) {
        bersihkanBuffer();
        printf("[Validasi] Durasi harus 1-300 menit.\n");
        return;
    }

    printf("Prioritas (1-5): ");
    if (scanf("%d", &baru.prioritas) != 1 || baru.prioritas < 1 || baru.prioritas > 5) {
        bersihkanBuffer();
        printf("[Validasi] Prioritas harus 1-5.\n");
        return;
    }

    printf("Status (0=Belum, 1=Selesai): ");
    if (scanf("%d", &baru.selesai) != 1 || (baru.selesai != 0 && baru.selesai != 1)) {
        bersihkanBuffer();
        printf("[Validasi] Status harus 0 atau 1.\n");
        return;
    }
    bersihkanBuffer();

    data[*n] = baru;
    (*n)++;
    printf("[OK] Sesi berhasil ditambahkan.\n");
}

void tampilRekap(const Sesi data[], int n) {
    if (n == 0) {
        printf("[Info] Belum ada data.\n");
        return;
    }

    int total_menit = 0;
    int selesai = 0;

    printf("\nID   | Judul                          | Matkul               | Menit | Prio | Status\n");
    for (int i = 0; i < n; i++) {
        printf("%-4d | %-30.30s | %-20.20s | %-5d | %-4d | %s\n",
               data[i].id, data[i].judul, data[i].matkul,
               data[i].menit, data[i].prioritas,
               data[i].selesai ? "Selesai" : "Belum");
        total_menit += data[i].menit;
        if (data[i].selesai) selesai++;
    }

    printf("\nTotal Sesi: %d | Selesai: %d | Total Menit: %d | Rata-rata: %.1f mnt\n",
           n, selesai, total_menit, (double)total_menit / n);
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
    printf("[OK] Data diurutkan berdasarkan prioritas (tertinggi dulu).\n");
}

/* Linear Search buatan sendiri berdasarkan ID */
void cariSesi(const Sesi data[], int n) {
    if (n == 0) {
        printf("[Info] Belum ada data untuk dicari.\n");
        return;
    }

    int cari_id;
    printf("Masukkan ID yang dicari: ");
    if (scanf("%d", &cari_id) != 1) {
        bersihkanBuffer();
        printf("[Validasi] Input harus angka.\n");
        return;
    }
    bersihkanBuffer();

    for (int i = 0; i < n; i++) {
        if (data[i].id == cari_id) {
            printf("[Ditemukan] %s (%s) - %d menit, Prio %d, %s\n",
                   data[i].judul, data[i].matkul, data[i].menit,
                   data[i].prioritas, data[i].selesai ? "Selesai" : "Belum");
            return;
        }
    }
    printf("[Hasil] Data dengan ID %d tidak ditemukan.\n", cari_id);
}

int main(void) {
    Sesi data[MAKS] = {
        {101, "Latihan Matriks", "Matematika Teknik", 25, 5, 1},
        {102, "Rangkaian Seri Paralel", "Analisis Rangkaian", 40, 4, 0},
        {103, "Array dan Struct C", "Algoritma C", 30, 5, 0},
        {104, "Turunan Parsial", "Matematika Teknik", 20, 2, 1},
        {105, "Dioda Semikonduktor", "Elektronika", 35, 3, 0}
    };
    int n = 5;
    int pilih;

    do {
        tampilMenu();
        if (scanf("%d", &pilih) != 1) {
            bersihkanBuffer();
            printf("[Validasi] Masukkan angka 1-5.\n");
            continue;
        }
        bersihkanBuffer();

        if (pilih == 1) tambahSesi(data, &n);
        else if (pilih == 2) tampilRekap(data, n);
        else if (pilih == 3) urutkanSesi(data, n);
        else if (pilih == 4) cariSesi(data, n);
        else if (pilih == 5) printf("Keluar dari program.\n");
        else printf("[Validasi] Pilihan harus 1-5.\n");
    } while (pilih != 5);

    return 0;
}