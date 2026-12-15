#ifndef BIOSKOP_H
#define BIOSKOP_H

/*
 * ============================================================================
 * HEADER UTAMA : bioskop.h
 * Proyek Besar : Sistem Pemesanan Tiket Bioskop & Pemilihan Kursi Visual
 * Nama         : Diko Solehandro Hadiatmaja (NIM 40040326630040)
 * Kelas / Kel  : B Teori / Kelompok 3
 * Program Studi: D4 Teknologi Rekayasa Otomasi - Sekolah Vokasi UNDIP
 * ============================================================================
 */

#define JML_STUDIO 3
#define BARIS_KURSI 5   /* Baris A - E */
#define KOLOM_KURSI 8   /* Kolom 1 - 8 (Total 40 kursi per studio) */
#define DB_TIKET "database_tiket_bioskop.txt"

typedef struct {
    int id_studio;
    char judul[48];
    char genre[24];
    char jam_tayang[16];
    int harga_dasar;
    int kursi[BARIS_KURSI][KOLOM_KURSI]; /* 0 = Kosong [A1], 1 = Terisi [XX] */
} StudioFilm;

typedef struct {
    char kode_booking[16];
    char nama_pemesan[40];
    int id_studio;
    char judul_film[48];
    char jam_tayang[16];
    char daftar_kursi[48];
    int jumlah_tiket;
    char kategori_tarif[20];
    int total_bayar;
    int status_checkin; /* 0 = BELUM CHECK-IN, 1 = SUDAH CHECK-IN */
} TiketPesanan;

/* Modul Inisialisasi, Memori Dinamis & File Handling */
void inisialisasiStudio(StudioFilm studio[]);
void muatDataAwalPesanan(TiketPesanan **daftar, int *jumlah, int *kapasitas, StudioFilm studio[]);
int muatDariFile(TiketPesanan **daftar, int *jumlah, int *kapasitas, StudioFilm studio[]);
void simpanKeFile(const TiketPesanan *daftar, int jumlah);
void pastikanKapasitas(TiketPesanan **daftar, int *kapasitas, int jumlah);
void cetakETiketFile(const TiketPesanan *tiket);

/* Modul Visualisasi Kursi & Transaksi Interaktif */
int hitungKursiKosong(const StudioFilm *st);
void tampilkanJadwalStudio(const StudioFilm studio[]);
void tampilkanDenahKursi(const StudioFilm *st);
void pesanTiketBaru(TiketPesanan **daftar, int *jumlah, int *kapasitas, StudioFilm studio[]);
void tampilkanDaftarPesanan(const TiketPesanan *daftar, int jumlah);
void checkInPenonton(TiketPesanan *daftar, int jumlah);
void batalkanPesanan(TiketPesanan *daftar, int *jumlah, StudioFilm studio[]);
void laporanPendapatanDanOkupansi(const TiketPesanan *daftar, int jumlah, const StudioFilm studio[]);

/* Fungsi Utilitas */
void bersihkanBuffer(void);
void keHurufBesar(char *dest, const char *src);
int parseKodeKursi(const char *str, int *barisOut, int *kolomOut);

#endif /* BIOSKOP_H */
