/*
 * ============================================================================
 * PROGRAM UTAMA (MAIN) : main.c
 * Proyek Besar - Jobsheet 7 Praktikum Algoritma dan Pemrograman
 * Judul        : Sistem Pemesanan Tiket Bioskop & Pemilihan Kursi Visual
 * Nama         : Diko Solehandro Hadiatmaja (NIM 40040326630040)
 * Kelas : B Praktek
 * ============================================================================
 */

#include <stdio.h>
#include <stdlib.h>
#include "bioskop.h"
#include "algoritma.h"

int main(void) {
    StudioFilm studio[JML_STUDIO];
    int kapasitas = 15;
    int jumlah = 0;
    TiketPesanan *daftar = (TiketPesanan *)calloc(kapasitas, sizeof(TiketPesanan));

    if (daftar == NULL) {
        printf("Gagal mengalokasikan memori!\n");
        return 1;
    }

    inisialisasiStudio(studio);

    if (!muatDariFile(&daftar, &jumlah, &kapasitas, studio)) {
        muatDataAwalPesanan(&daftar, &jumlah, &kapasitas, studio);
        selectionSortKodeBooking(daftar, jumlah);
        simpanKeFile(daftar, jumlah);
    }

    int pilihan;
    do {
        printf("\n===========================================================================\n");
        printf("      SISTEM PEMESANAN TIKET BIOSKOP & KURSI VISUAL (UNDIP CINEMA XXI)\n");
        printf("      Kelompok 3 | Diko Solehandro Hadiatmaja (NIM 40040326630040)\n");
        printf("===========================================================================\n");
        printf(" [1] Lihat Jadwal Film & Ketersediaan Kursi Studio\n");
        printf(" [2] Lihat Denah Kursi Studio 2D ([A1] Kosong / [XX] Terisi)\n");
        printf(" [3] Pesan Tiket Baru & Pilih Kursi Visual (Cetak E-Tiket .txt)\n");
        printf(" [4] Check-In Penonton - Binary Search (Verifikasi Kode Booking)\n");
        printf(" [5] Tampilkan Semua Riwayat Pemesanan Tiket\n");
        printf(" [6] Urutkan Transaksi - Selection Sort (Berdasarkan Kode Booking A-Z)\n");
        printf(" [7] Urutkan Transaksi - Selection Sort (Berdasarkan Total Pembayaran)\n");
        printf(" [8] Urutkan Transaksi - Selection Sort (Berdasarkan Nama Pemesan A-Z)\n");
        printf(" [9] Batalkan Pesanan & Bebaskan Kursi Studio (Binary Search)\n");
        printf("[10] Laporan Pendapatan & Okupansi Kursi per Studio\n");
        printf(" [0] Simpan & Keluar\n");
        printf("---------------------------------------------------------------------------\n");
        printf("Pilih menu (0-10): ");

        if (scanf("%d", &pilihan) != 1) {
            bersihkanBuffer();
            printf("Input tidak valid! Masukkan angka 0 sampai 10.\n");
            pilihan = -1;
            continue;
        }
        bersihkanBuffer();

        switch (pilihan) {
            case 1:
                tampilkanJadwalStudio(studio);
                break;

            case 2: {
                tampilkanJadwalStudio(studio);
                int idSt;
                printf("Pilih Nomor Studio (1-%d) untuk melihat denah kursi: ", JML_STUDIO);
                if (scanf("%d", &idSt) == 1 && idSt >= 1 && idSt <= JML_STUDIO) {
                    bersihkanBuffer();
                    tampilkanDenahKursi(&studio[idSt - 1]);
                } else {
                    bersihkanBuffer();
                    printf("Nomor studio tidak valid!\n");
                }
                break;
            }

            case 3:
                pesanTiketBaru(&daftar, &jumlah, &kapasitas, studio);
                simpanKeFile(daftar, jumlah);
                break;

            case 4:
                checkInPenonton(daftar, jumlah);
                simpanKeFile(daftar, jumlah);
                break;

            case 5:
                tampilkanDaftarPesanan(daftar, jumlah);
                break;

            case 6:
                selectionSortKodeBooking(daftar, jumlah);
                printf("\n[SELECTION SORT] Data berhasil diurutkan berdasarkan Kode Booking (A-Z):\n");
                tampilkanDaftarPesanan(daftar, jumlah);
                simpanKeFile(daftar, jumlah);
                break;

            case 7: {
                int mode;
                printf("\nUrutkan Total Bayar: [1] Termurah -> Termahal (Asc) | [2] Termahal -> Termurah (Desc): ");
                if (scanf("%d", &mode) == 1 && (mode == 1 || mode == 2)) {
                    bersihkanBuffer();
                    selectionSortHarga(daftar, jumlah, mode == 1);
                    printf("\n[SELECTION SORT] Data berhasil diurutkan berdasarkan Total Bayar (%s):\n",
                           mode == 1 ? "Ascending" : "Descending");
                    tampilkanDaftarPesanan(daftar, jumlah);
                    simpanKeFile(daftar, jumlah);
                } else {
                    bersihkanBuffer();
                    printf("Pilihan mode pengurutan tidak valid.\n");
                }
                break;
            }

            case 8:
                selectionSortNama(daftar, jumlah);
                printf("\n[SELECTION SORT] Data berhasil diurutkan berdasarkan Nama Pemesan (A-Z):\n");
                tampilkanDaftarPesanan(daftar, jumlah);
                simpanKeFile(daftar, jumlah);
                break;

            case 9:
                batalkanPesanan(daftar, &jumlah, studio);
                simpanKeFile(daftar, jumlah);
                break;

            case 10:
                laporanPendapatanDanOkupansi(daftar, jumlah, studio);
                break;

            case 0:
                simpanKeFile(daftar, jumlah);
                printf("\nSeluruh data tiket tersimpan di '%s'. Terima kasih!\n", DB_TIKET);
                break;

            default:
                printf("Menu tidak tersedia. Pilih angka 0-10.\n");
        }
    } while (pilihan != 0);

    free(daftar);
    return 0;
}
