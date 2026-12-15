/*
 * ============================================================================
 * IMPLEMENTASI MODUL STUDIO & TRANSAKSI : studio_transaksi.c
 * Berisi fungsi manajemen denah kursi 2D, pemesanan tiket, check-in,
 * pembatalan pesanan, laporan okupansi, serta operasi file (.txt).
 * ============================================================================
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include "bioskop.h"
#include "algoritma.h"

void bersihkanBuffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {}
}

void keHurufBesar(char *dest, const char *src) {
    int i = 0;
    while (src[i] != '\0') {
        dest[i] = (char)toupper((unsigned char)src[i]);
        i++;
    }
    dest[i] = '\0';
}

void pastikanKapasitas(TiketPesanan **daftar, int *kapasitas, int jumlah) {
    if (jumlah >= *kapasitas) {
        *kapasitas *= 2;
        TiketPesanan *temp = (TiketPesanan *)realloc(*daftar, (*kapasitas) * sizeof(TiketPesanan));
        if (temp != NULL) {
            *daftar = temp;
        }
    }
}

void inisialisasiStudio(StudioFilm studio[]) {
    studio[0].id_studio = 1;
    strcpy(studio[0].judul, "Interstellar: IMAX Re-Release");
    strcpy(studio[0].genre, "Sci-Fi / Adventure");
    strcpy(studio[0].jam_tayang, "14:30 WIB");
    studio[0].harga_dasar = 50000;

    studio[1].id_studio = 2;
    strcpy(studio[1].judul, "Dune: Part Two");
    strcpy(studio[1].genre, "Sci-Fi / Action");
    strcpy(studio[1].jam_tayang, "17:00 WIB");
    studio[1].harga_dasar = 45000;

    studio[2].id_studio = 3;
    strcpy(studio[2].judul, "Oppenheimer");
    strcpy(studio[2].genre, "Biography / Drama");
    strcpy(studio[2].jam_tayang, "19:30 WIB");
    studio[2].harga_dasar = 40000;

    for (int s = 0; s < JML_STUDIO; s++) {
        for (int r = 0; r < BARIS_KURSI; r++) {
            for (int c = 0; c < KOLOM_KURSI; c++) {
                studio[s].kursi[r][c] = 0;
            }
        }
    }
}

int parseKodeKursi(const char *str, int *barisOut, int *kolomOut) {
    if (strlen(str) < 2) return 0;
    char huruf = (char)toupper((unsigned char)str[0]);
    if (huruf < 'A' || huruf >= 'A' + BARIS_KURSI) return 0;

    int nomor = atoi(str + 1);
    if (nomor < 1 || nomor > KOLOM_KURSI) return 0;

    *barisOut = huruf - 'A';
    *kolomOut = nomor - 1;
    return 1;
}

static void tandaiKursiDariString(StudioFilm *st, const char *daftarKursi, int nilai) {
    char salinan[48];
    strncpy(salinan, daftarKursi, sizeof(salinan) - 1);
    salinan[sizeof(salinan) - 1] = '\0';

    char *token = strtok(salinan, ", ");
    while (token != NULL) {
        int r, c;
        if (parseKodeKursi(token, &r, &c)) {
            st->kursi[r][c] = nilai;
        }
        token = strtok(NULL, ", ");
    }
}

void muatDataAwalPesanan(TiketPesanan **daftar, int *jumlah, int *kapasitas, StudioFilm studio[]) {
    TiketPesanan awal[] = {
        {"TIX-103", "Aditya Mardohar", 1, "Interstellar: IMAX Re-Release", "14:30 WIB", "C4,C5", 2, "Mahasiswa (-15%)", 85000, 1},
        {"TIX-101", "Diko Solehandro", 1, "Interstellar: IMAX Re-Release", "14:30 WIB", "B3,B4", 2, "Reguler", 100000, 0},
        {"TIX-105", "Nadia Putri", 2, "Dune: Part Two", "17:00 WIB", "D2,D3,D4", 3, "Reguler", 135000, 0},
        {"TIX-102", "Raka Pratama", 3, "Oppenheimer", "19:30 WIB", "A5", 1, "Mahasiswa (-15%)", 34000, 1},
        {"TIX-104", "Salsabila Azzahra", 2, "Dune: Part Two", "17:00 WIB", "C6,C7", 2, "Weekend (+10rb)", 110000, 0}
    };

    int n = (int)(sizeof(awal) / sizeof(awal[0]));
    for (int i = 0; i < n; i++) {
        pastikanKapasitas(daftar, kapasitas, *jumlah);
        (*daftar)[*jumlah] = awal[i];
        (*jumlah)++;
        tandaiKursiDariString(&studio[awal[i].id_studio - 1], awal[i].daftar_kursi, 1);
    }
}

int muatDariFile(TiketPesanan **daftar, int *jumlah, int *kapasitas, StudioFilm studio[]) {
    FILE *fp = fopen(DB_TIKET, "r");
    if (fp == NULL) return 0;

    TiketPesanan t;
    while (fscanf(fp, "%15[^|]|%39[^|]|%d|%47[^|]|%15[^|]|%47[^|]|%d|%19[^|]|%d|%d\n",
                  t.kode_booking, t.nama_pemesan, &t.id_studio, t.judul_film,
                  t.jam_tayang, t.daftar_kursi, &t.jumlah_tiket,
                  t.kategori_tarif, &t.total_bayar, &t.status_checkin) == 10) {
        pastikanKapasitas(daftar, kapasitas, *jumlah);
        (*daftar)[*jumlah] = t;
        (*jumlah)++;
        if (t.id_studio >= 1 && t.id_studio <= JML_STUDIO) {
            tandaiKursiDariString(&studio[t.id_studio - 1], t.daftar_kursi, 1);
        }
    }
    fclose(fp);
    return (*jumlah > 0);
}

void simpanKeFile(const TiketPesanan *daftar, int jumlah) {
    FILE *fp = fopen(DB_TIKET, "w");
    if (fp == NULL) return;

    for (int i = 0; i < jumlah; i++) {
        fprintf(fp, "%s|%s|%d|%s|%s|%s|%d|%s|%d|%d\n",
                daftar[i].kode_booking, daftar[i].nama_pemesan, daftar[i].id_studio,
                daftar[i].judul_film, daftar[i].jam_tayang, daftar[i].daftar_kursi,
                daftar[i].jumlah_tiket, daftar[i].kategori_tarif,
                daftar[i].total_bayar, daftar[i].status_checkin);
    }
    fclose(fp);
}

int hitungKursiKosong(const StudioFilm *st) {
    int kosong = 0;
    for (int r = 0; r < BARIS_KURSI; r++) {
        for (int c = 0; c < KOLOM_KURSI; c++) {
            if (st->kursi[r][c] == 0) kosong++;
        }
    }
    return kosong;
}

void tampilkanJadwalStudio(const StudioFilm studio[]) {
    printf("\n+--------+-------------------------------+--------------------+------------+-------------+----------+\n");
    printf("| Studio | Judul Film                    | Genre              | Jam Tayang | Harga Dasar | Tersedia |\n");
    printf("+--------+-------------------------------+--------------------+------------+-------------+----------+\n");
    for (int i = 0; i < JML_STUDIO; i++) {
        int kosong = hitungKursiKosong(&studio[i]);
        printf("|   %d    | %-29s | %-18s | %-10s | Rp %8d | %2d / %2d  |\n",
               studio[i].id_studio, studio[i].judul, studio[i].genre,
               studio[i].jam_tayang, studio[i].harga_dasar,
               kosong, BARIS_KURSI * KOLOM_KURSI);
    }
    printf("+--------+-------------------------------+--------------------+------------+-------------+----------+\n");
}

void tampilkanDenahKursi(const StudioFilm *st) {
    printf("\n==============================================================\n");
    printf("   DENAH KURSI STUDIO %d : %s (%s)\n", st->id_studio, st->judul, st->jam_tayang);
    printf("==============================================================\n");
    printf("          [================ LAYAR BIOSKOP ================]\n\n");
    printf("            1    2    3    4       5    6    7    8\n");

    for (int r = 0; r < BARIS_KURSI; r++) {
        char labelBaris = (char)('A' + r);
        printf("   Baris %c ", labelBaris);
        for (int c = 0; c < KOLOM_KURSI; c++) {
            if (c == 4) printf("   "); /* Lorong tengah studio */
            if (st->kursi[r][c] == 0) {
                printf("[%c%d] ", labelBaris, c + 1);
            } else {
                printf("[XX] ");
            }
        }
        printf("\n");
    }
    printf("\n   Keterangan: [A1] = Kursi Kosong (Tersedia) | [XX] = Sudah Dipesan\n");
    printf("==============================================================\n");
}

void cetakETiketFile(const TiketPesanan *tiket) {
    char namaFile[40];
    snprintf(namaFile, sizeof(namaFile), "etiket_%s.txt", tiket->kode_booking);

    time_t sekarang = time(NULL);
    struct tm *tmInfo = localtime(&sekarang);
    char waktuCetak[32];
    strftime(waktuCetak, sizeof(waktuCetak), "%d-%m-%Y %H:%M:%S", tmInfo);

    FILE *fp = fopen(namaFile, "w");
    if (fp != NULL) {
        fprintf(fp, "====================================================\n");
        fprintf(fp, "            UNDIP CINEMA XXI - E-TICKET             \n");
        fprintf(fp, "====================================================\n");
        fprintf(fp, " Kode Booking   : %s\n", tiket->kode_booking);
        fprintf(fp, " Nama Pemesan   : %s\n", tiket->nama_pemesan);
        fprintf(fp, " Studio / Film  : Studio %d - %s\n", tiket->id_studio, tiket->judul_film);
        fprintf(fp, " Jadwal Tayang  : %s\n", tiket->jam_tayang);
        fprintf(fp, " Nomor Kursi    : %s (%d Tiket)\n", tiket->daftar_kursi, tiket->jumlah_tiket);
        fprintf(fp, " Kategori Tarif : %s\n", tiket->kategori_tarif);
        fprintf(fp, " Total Dibayar  : Rp %d\n", tiket->total_bayar);
        fprintf(fp, " Waktu Cetak    : %s\n", waktuCetak);
        fprintf(fp, "----------------------------------------------------\n");
        fprintf(fp, " Tunjukkan Kode Booking saat Check-In di pintu masuk\n");
        fprintf(fp, "====================================================\n");
        fclose(fp);
        printf(" -> E-Tiket resmi berhasil dicetak ke file '%s'!\n", namaFile);
    }
}

void pesanTiketBaru(TiketPesanan **daftar, int *jumlah, int *kapasitas, StudioFilm studio[]) {
    tampilkanJadwalStudio(studio);
    int idSt;
    printf("Pilih Nomor Studio (1-%d): ", JML_STUDIO);
    if (scanf("%d", &idSt) != 1 || idSt < 1 || idSt > JML_STUDIO) {
        bersihkanBuffer();
        printf("Pilihan studio tidak valid!\n");
        return;
    }
    bersihkanBuffer();

    StudioFilm *st = &studio[idSt - 1];
    int sisa = hitungKursiKosong(st);
    if (sisa == 0) {
        printf("Maaf, seluruh kursi di Studio %d sudah penuh!\n", idSt);
        return;
    }

    tampilkanDenahKursi(st);

    TiketPesanan baru;
    baru.id_studio = idSt;
    strcpy(baru.judul_film, st->judul);
    strcpy(baru.jam_tayang, st->jam_tayang);
    baru.status_checkin = 0;

    printf("Nama Pemesan           : ");
    fgets(baru.nama_pemesan, sizeof(baru.nama_pemesan), stdin);
    baru.nama_pemesan[strcspn(baru.nama_pemesan, "\n")] = '\0';
    if (strlen(baru.nama_pemesan) == 0) {
        strcpy(baru.nama_pemesan, "Tamu");
    }

    printf("Jumlah Tiket (1-%d)    : ", sisa > 6 ? 6 : sisa);
    if (scanf("%d", &baru.jumlah_tiket) != 1 || baru.jumlah_tiket < 1 || baru.jumlah_tiket > sisa || baru.jumlah_tiket > 6) {
        bersihkanBuffer();
        printf("Jumlah tiket tidak valid (maksimal 6 tiket per transaksi)!\n");
        return;
    }
    bersihkanBuffer();

    int rDipilih[6], cDipilih[6];
    baru.daftar_kursi[0] = '\0';

    for (int k = 0; k < baru.jumlah_tiket; k++) {
        char kodeKursi[8];
        int r, c;
        while (1) {
            printf("  Pilih Kursi ke-%d (contoh B4): ", k + 1);
            fgets(kodeKursi, sizeof(kodeKursi), stdin);
            kodeKursi[strcspn(kodeKursi, "\n")] = '\0';

            if (!parseKodeKursi(kodeKursi, &r, &c)) {
                printf("  [!] Format kursi salah. Gunakan baris A-E dan kolom 1-8 (misal C5).\n");
                continue;
            }
            if (st->kursi[r][c] == 1) {
                printf("  [!] Kursi %c%d sudah terisi [XX]! Silakan pilih kursi lain.\n",
                       (char)('A' + r), c + 1);
                continue;
            }
            st->kursi[r][c] = 1;
            rDipilih[k] = r;
            cDipilih[k] = c;

            char fmt[16];
            snprintf(fmt, sizeof(fmt), "%s%c%d", (k > 0 ? "," : ""), (char)('A' + r), c + 1);
            strcat(baru.daftar_kursi, fmt);
            break;
        }
    }

    printf("\nPilih Kategori Tarif:\n");
    printf("  [1] Reguler (Rp %d / tiket)\n", st->harga_dasar);
    printf("  [2] Mahasiswa UNDIP - Diskon 15%%\n");
    printf("  [3] Weekend / Premier (+Rp 10.000 / tiket)\n");
    printf("Pilihan tarif (1-3): ");
    int jenisTarif;
    if (scanf("%d", &jenisTarif) != 1 || jenisTarif < 1 || jenisTarif > 3) {
        jenisTarif = 1;
    }
    bersihkanBuffer();

    int hargaSatuan = st->harga_dasar;
    if (jenisTarif == 2) {
        hargaSatuan = (int)(st->harga_dasar * 0.85);
        strcpy(baru.kategori_tarif, "Mahasiswa (-15%)");
    } else if (jenisTarif == 3) {
        hargaSatuan = st->harga_dasar + 10000;
        strcpy(baru.kategori_tarif, "Weekend (+10rb)");
    } else {
        strcpy(baru.kategori_tarif, "Reguler");
    }

    baru.total_bayar = hargaSatuan * baru.jumlah_tiket;

    selectionSortKodeBooking(*daftar, *jumlah);
    int nomorUrut = 101 + (*jumlah);
    int langkahDummy = 0;
    do {
        snprintf(baru.kode_booking, sizeof(baru.kode_booking), "TIX-%03d", nomorUrut++);
    } while (binarySearchBooking(*daftar, *jumlah, baru.kode_booking, &langkahDummy) != -1);

    printf("\n------------------------------------------------------------\n");
    printf(" Ringkasan Tagihan (%s - Kursi %s): Rp %d\n",
           baru.judul_film, baru.daftar_kursi, baru.total_bayar);
    printf(" Masukkan Uang Pembayaran (Rp) : ");
    int bayar;
    if (scanf("%d", &bayar) != 1 || bayar < baru.total_bayar) {
        bersihkanBuffer();
        for (int k = 0; k < baru.jumlah_tiket; k++) {
            st->kursi[rDipilih[k]][cDipilih[k]] = 0;
        }
        printf(" [!] Pembayaran kurang atau tidak valid. Pemesanan dibatalkan & kursi dibuka kembali.\n");
        return;
    }
    bersihkanBuffer();

    int kembalian = bayar - baru.total_bayar;
    pastikanKapasitas(daftar, kapasitas, *jumlah);
    (*daftar)[*jumlah] = baru;
    (*jumlah)++;

    selectionSortKodeBooking(*daftar, *jumlah);

    printf("\n[TRANSAKSI BERHASIL]\n");
    printf(" Kode Booking  : %s\n", baru.kode_booking);
    printf(" Kursi Terkunci: %s (Studio %d)\n", baru.daftar_kursi, baru.id_studio);
    printf(" Kembalian     : Rp %d\n", kembalian);
    cetakETiketFile(&baru);
    tampilkanDenahKursi(st);
}

void tampilkanDaftarPesanan(const TiketPesanan *daftar, int jumlah) {
    if (jumlah == 0) {
        printf("\nBelum ada data pemesanan tiket.\n");
        return;
    }
    printf("\n+----+----------+--------------------+--------+-------------+--------------+------------+---------------+\n");
    printf("| No | Booking  | Nama Pemesan       | Studio | Kursi       | Kategori     | Total Bayar| Status        |\n");
    printf("+----+----------+--------------------+--------+-------------+--------------+------------+---------------+\n");
    for (int i = 0; i < jumlah; i++) {
        printf("| %2d | %-8s | %-18s |   %d    | %-11s | %-12s | Rp %7d | %-13s |\n",
               i + 1,
               daftar[i].kode_booking,
               daftar[i].nama_pemesan,
               daftar[i].id_studio,
               daftar[i].daftar_kursi,
               daftar[i].kategori_tarif,
               daftar[i].total_bayar,
               daftar[i].status_checkin ? "CHECKED-IN" : "BELUM MASUK");
    }
    printf("+----+----------+--------------------+--------+-------------+--------------+------------+---------------+\n");
}

void checkInPenonton(TiketPesanan *daftar, int jumlah) {
    if (jumlah == 0) {
        printf("\nBelum ada data pemesanan untuk di-check-in.\n");
        return;
    }

    selectionSortKodeBooking(daftar, jumlah);

    char kodeCari[16];
    printf("\nMasukkan Kode Booking untuk Check-In (contoh: TIX-101): ");
    fgets(kodeCari, sizeof(kodeCari), stdin);
    kodeCari[strcspn(kodeCari, "\n")] = '\0';

    int langkah = 0;
    int idx = binarySearchBooking(daftar, jumlah, kodeCari, &langkah);

    if (idx == -1) {
        printf("\n[BINARY SEARCH - %d langkah] Kode Booking '%s' TIDAK DITEMUKAN!\n",
               langkah, kodeCari);
        return;
    }

    printf("\n[BINARY SEARCH - Ditemukan dalam %d langkah perbandingan mid!]\n", langkah);
    printf("  Kode Booking : %s\n", daftar[idx].kode_booking);
    printf("  Nama Pemesan : %s\n", daftar[idx].nama_pemesan);
    printf("  Film / Studio: Studio %d - %s (%s)\n",
           daftar[idx].id_studio, daftar[idx].judul_film, daftar[idx].jam_tayang);
    printf("  Nomor Kursi  : %s (%d Tiket)\n", daftar[idx].daftar_kursi, daftar[idx].jumlah_tiket);

    if (daftar[idx].status_checkin == 1) {
        printf("  [PERINGATAN] Tiket ini SUDAH pernah melakukan Check-In sebelumnya!\n");
    } else {
        daftar[idx].status_checkin = 1;
        printf("  [SUKSES] Status diperbarui menjadi: CHECKED-IN. Silakan masuk studio!\n");
    }
}

void batalkanPesanan(TiketPesanan *daftar, int *jumlah, StudioFilm studio[]) {
    if (*jumlah == 0) {
        printf("\nTidak ada data pemesanan.\n");
        return;
    }

    selectionSortKodeBooking(daftar, *jumlah);

    char kodeCari[16];
    printf("\nMasukkan Kode Booking yang akan dibatalkan (contoh: TIX-104): ");
    fgets(kodeCari, sizeof(kodeCari), stdin);
    kodeCari[strcspn(kodeCari, "\n")] = '\0';

    int langkah = 0;
    int idx = binarySearchBooking(daftar, *jumlah, kodeCari, &langkah);
    if (idx == -1) {
        printf("[BINARY SEARCH] Kode Booking '%s' tidak ditemukan.\n", kodeCari);
        return;
    }

    int idSt = daftar[idx].id_studio;
    if (idSt >= 1 && idSt <= JML_STUDIO) {
        tandaiKursiDariString(&studio[idSt - 1], daftar[idx].daftar_kursi, 0);
    }

    printf("Membatalkan tiket %s atas nama %s (Kursi %s di Studio %d dibuka kembali)...\n",
           daftar[idx].kode_booking, daftar[idx].nama_pemesan,
           daftar[idx].daftar_kursi, idSt);

    for (int i = idx; i < (*jumlah) - 1; i++) {
        daftar[i] = daftar[i + 1];
    }
    (*jumlah)--;
    printf("Pembatalan selesai!\n");
}

void laporanPendapatanDanOkupansi(const TiketPesanan *daftar, int jumlah, const StudioFilm studio[]) {
    int totalTiket = 0;
    int totalPendapatan = 0;
    int totalCheckIn = 0;

    for (int i = 0; i < jumlah; i++) {
        totalTiket += daftar[i].jumlah_tiket;
        totalPendapatan += daftar[i].total_bayar;
        if (daftar[i].status_checkin == 1) totalCheckIn++;
    }

    printf("\n==================== LAPORAN PENJUALAN & OKUPANSI BIOSKOP ====================\n");
    printf(" Total Transaksi Aktif : %d transaksi (%d sudah Check-In)\n", jumlah, totalCheckIn);
    printf(" Total Tiket Terjual   : %d lembar tiket\n", totalTiket);
    printf(" Total Pendapatan      : Rp %d\n", totalPendapatan);
    printf("------------------------------------------------------------------------------\n");
    for (int s = 0; s < JML_STUDIO; s++) {
        int kapasitasStudio = BARIS_KURSI * KOLOM_KURSI;
        int terisi = kapasitasStudio - hitungKursiKosong(&studio[s]);
        float persen = (float)terisi / (float)kapasitasStudio * 100.0f;
        printf(" Studio %d (%-27s) : %2d / %2d kursi terisi (%.1f%%)\n",
               studio[s].id_studio, studio[s].judul, terisi, kapasitasStudio, persen);
    }
    printf("==============================================================================\n");
}
