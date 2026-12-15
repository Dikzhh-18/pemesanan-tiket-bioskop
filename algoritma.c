/*
 * ============================================================================
 * IMPLEMENTASI ALGORITMA : algoritma.c
 * Berisi implementasi Selection Sort dan Binary Search untuk data TiketPesanan
 * ============================================================================
 */

#include <string.h>
#include "algoritma.h"

/* Selection Sort berdasarkan Kode Booking (Ascending A-Z) */
void selectionSortKodeBooking(TiketPesanan *daftar, int jumlah) {
    TiketPesanan temp;
    for (int i = 0; i < jumlah - 1; i++) {
        int min_idx = i;
        for (int j = i + 1; j < jumlah; j++) {
            if (strcmp(daftar[j].kode_booking, daftar[min_idx].kode_booking) < 0) {
                min_idx = j;
            }
        }
        if (min_idx != i) {
            temp = daftar[i];
            daftar[i] = daftar[min_idx];
            daftar[min_idx] = temp;
        }
    }
}

/* Selection Sort berdasarkan Total Bayar (Ascending atau Descending) */
void selectionSortHarga(TiketPesanan *daftar, int jumlah, int ascending) {
    TiketPesanan temp;
    for (int i = 0; i < jumlah - 1; i++) {
        int target_idx = i;
        for (int j = i + 1; j < jumlah; j++) {
            int kondisi = ascending ? (daftar[j].total_bayar < daftar[target_idx].total_bayar)
                                    : (daftar[j].total_bayar > daftar[target_idx].total_bayar);
            if (kondisi) {
                target_idx = j;
            }
        }
        if (target_idx != i) {
            temp = daftar[i];
            daftar[i] = daftar[target_idx];
            daftar[target_idx] = temp;
        }
    }
}

/* Selection Sort berdasarkan Nama Pemesan (Ascending A-Z, case-insensitive) */
void selectionSortNama(TiketPesanan *daftar, int jumlah) {
    TiketPesanan temp;
    for (int i = 0; i < jumlah - 1; i++) {
        int min_idx = i;
        for (int j = i + 1; j < jumlah; j++) {
            char a[40], b[40];
            keHurufBesar(a, daftar[j].nama_pemesan);
            keHurufBesar(b, daftar[min_idx].nama_pemesan);
            if (strcmp(a, b) < 0) {
                min_idx = j;
            }
        }
        if (min_idx != i) {
            temp = daftar[i];
            daftar[i] = daftar[min_idx];
            daftar[min_idx] = temp;
        }
    }
}

/* Binary Search Iteratif pada array terurut berdasarkan kode_booking */
int binarySearchBooking(const TiketPesanan *daftar, int jumlah, const char *targetKode, int *langkahOut) {
    char targetUpper[16];
    keHurufBesar(targetUpper, targetKode);

    int low = 0;
    int high = jumlah - 1;
    int langkah = 0;

    while (low <= high) {
        langkah++;
        int mid = (low + high) / 2;
        int cmp = strcmp(daftar[mid].kode_booking, targetUpper);

        if (cmp == 0) {
            if (langkahOut != NULL) *langkahOut = langkah;
            return mid;
        } else if (cmp < 0) {
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }

    if (langkahOut != NULL) *langkahOut = langkah;
    return -1;
}
