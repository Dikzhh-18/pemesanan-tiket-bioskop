#ifndef ALGORITMA_H
#define ALGORITMA_H

/*
 * ============================================================================
 * HEADER ALGORITMA : algoritma.h
 * Deklarasi fungsi Sorting (Selection Sort) dan Searching (Binary Search)
 * sesuai Flowchart Tugas Pendahuluan Jobsheet 7.
 * ============================================================================
 */

#include "bioskop.h"

/* Algoritma Sorting: Selection Sort */
void selectionSortKodeBooking(TiketPesanan *daftar, int jumlah);
void selectionSortHarga(TiketPesanan *daftar, int jumlah, int ascending);
void selectionSortNama(TiketPesanan *daftar, int jumlah);

/* Algoritma Searching: Binary Search (Iteratif) */
int binarySearchBooking(const TiketPesanan *daftar, int jumlah, const char *targetKode, int *langkahOut);

#endif /* ALGORITMA_H */
