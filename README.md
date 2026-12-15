# Sistem Pemesanan Tiket Bioskop & Pemilihan Kursi Visual (UNDIP Cinema XXI)

Proyek Besar **Jobsheet 7 – Praktikum Algoritma dan Pemrograman**, Program Studi Sarjana Terapan (D4) Teknologi Rekayasa Otomasi, Sekolah Vokasi, Universitas Diponegoro.

Aplikasi berbasis konsol (CLI) dalam bahasa pemrograman **C** yang mensimulasikan operasional pemesanan tiket bioskop secara interaktif dengan visualisasi denah kursi 2 dimensi secara *real-time*, pencetakan E-Tiket otomatis, persistensi database berkas teks (`.txt`), serta penerapan algoritma **Selection Sort** dan **Binary Search** dalam arsitektur pemrograman modular.

---

## Identitas Pengembang (Kelompok 3)

| Atribut | Keterangan |
| :--- | :--- |
| **Nama Mahasiswa** | Diko Solehandro Hadiatmaja |
| **NIM** | 40040326630040 |
| **Kelas / Kelompok** | B Teori / Kelompok 3 |
| **Program Studi** | D4 Teknologi Rekayasa Otomasi – Sekolah Vokasi UNDIP |
| **Mata Kuliah** | Praktikum Algoritma dan Pemrograman (Modul 7 – Proyek Besar) |

---

## Fitur Utama Program

1. **Jadwal Tayang & Visualisasi Denah Kursi 2D (`Menu 1` & `Menu 2`)**
   - Menampilkan daftar studio aktif, genre, jadwal tayang, harga dasar tiket, dan sisa kursi tersedia.
   - Menampilkan layout kursi studio berkapasitas 40 kursi (`Baris A–E`, `Kolom 1–8` dengan lorong tengah). Kursi kosong ditampilkan dengan kode koordinat seperti `[A1]` dan kursi terisi ditandai `[XX]`.
2. **Pemesanan Multi-Kursi & Cetak E-Tiket Otomatis (`Menu 3`)**
   - Mendukung pemesanan hingga 6 tiket dalam satu transaksi dengan validasi anti-bentrok secara *real-time*.
   - Dilengkapi mekanisme *rollback* otomatis (membuka kembali kursi yang terkunci sementara) apabila pembayaran tunai kurang atau dibatalkan.
   - Mendukung tiga kategori tarif: **Reguler**, **Mahasiswa UNDIP (Diskon 15%)**, dan **Weekend/Premier (+Rp 10.000)**.
   - Mencetak bukti transaksi resmi ke berkas `etiket_TIX-xxx.txt` lengkap dengan stempel waktu sistem (`<time.h>`).
3. **Verifikasi Check-In Penonton dengan *Binary Search* (`Menu 4`)**
   - Memverifikasi kode *booking* secara cepat menggunakan pencarian biner iteratif sekaligus menampilkan jumlah langkah perbandingan indeks tengah (`mid`) yang dilakukan program.
   - Dilengkapi proteksi untuk mencegah *double check-in* pada tiket yang sudah digunakan masuk ke studio.
4. **Pengurutan Riwayat Transaksi dengan *Selection Sort* (`Menu 6`, `Menu 7`, & `Menu 8`)**
   - Mengurutkan seluruh struktur data transaksi berdasarkan **Kode Booking (`A–Z`)**, **Total Pembayaran (`Ascending` & `Descending`)**, serta **Nama Pemesan (`A–Z`, *case-insensitive*)**.
5. **Pembatalan Pesanan & Sinkronisasi Kursi (`Menu 9`)**
   - Melacak kode *booking* yang dibatalkan menggunakan *Binary Search*, menghapus data transaksi dari memori, dan otomatis membuka kembali kursi `[XX]` menjadi tersedia di denah studio.
6. **Laporan Pendapatan & Okupansi Studio (`Menu 10`)**
   - Menghitung total transaksi aktif, jumlah penonton yang sudah *check-in*, total tiket terjual, total pendapatan kas, serta persentase keterisian kursi pada setiap studio.

---

## Arsitektur Modular & Struktur Berkas

Program dirancang menggunakan pendekatan pemrograman modular yang memisahkan deklarasi tipe data, antarmuka algoritma, implementasi logika bisnis, dan fungsi utama:

```text
proyek_bioskop_modular/
├── bioskop.h                    # Header utama: konstanta, struct StudioFilm & TiketPesanan, prototipe fungsi
├── algoritma.h                  # Header algoritma: prototipe Selection Sort & Binary Search
├── algoritma.c                  # Implementasi Selection Sort (3 kriteria) & Binary Search iteratif
├── studio_transaksi.c           # Implementasi denah kursi 2D, transaksi, check-in, laporan, & file I/O
├── main.c                       # Fungsi main(), alokasi memori dinamis (calloc), & menu interaktif (0-10)
├── Makefile                     # Otomatisasi kompilasi multi-file menggunakan GCC
├── database_tiket_bioskop.txt   # Berkas database persisten (otomatis dibuat/diperbarui saat runtime)
└── etiket_TIX-xxx.txt           # Berkas struk E-Tiket hasil cetak transaksi baru
```

---

## Konsep Bahasa C & Algoritma yang Diterapkan

- **Struktur Data (`struct` & Array 2D):** Menggunakan `typedef struct StudioFilm` (menyimpan matriks `int kursi[5][8]`) dan `typedef struct TiketPesanan`.
- **Alokasi Memori Dinamis (`calloc` & `realloc`):** Array riwayat pemesanan dialokasikan secara dinamis di memori *heap* dan digandakan kapasitasnya secara otomatis saat jumlah transaksi melebihi kapasitas awal.
- **Algoritma Sorting — *Selection Sort* ($O(n^2)$):** Menyisir elemen yang belum terurut untuk menemukan indeks nilai minimum atau maksimum (`min_idx` / `target_idx`), kemudian menukar seluruh isi `struct` ke posisi terdepan iterasi.
- **Algoritma Searching — *Binary Search* ($O(\log_2 n)$):** Memastikan data terurut berdasarkan `kode_booking` terlebih dahulu, lalu membagi ruang pencarian (`low`, `mid`, `high`) secara berulang hingga kode ditemukan.
- **Persistensi Berkas (`FILE *`):** Menggunakan delimiter karakter pipa (`|`) pada `fprintf` dan `fscanf` agar nama pemesan maupun judul film yang mengandung spasi tetap terbaca utuh.

---

## Cara Kompilasi dan Menjalankan Program

### Prasyarat
- Kompiler **GCC** (mendukung standar C99) atau **Clang** pada sistem operasi Linux / macOS / Windows (MinGW).

### 1. Kompilasi Menggunakan GCC (Manual)
Buka terminal di dalam direktori proyek, lalu jalankan perintah berikut:
```bash
gcc -Wall -Wextra -std=c99 main.c studio_transaksi.c algoritma.c -o tiket_bioskop
./tiket_bioskop
```

### 2. Kompilasi Menggunakan Makefile
Jika utilitas `make` tersedia pada sistem:
```bash
make
./tiket_bioskop
```

Untuk membersihkan berkas hasil kompilasi dan berkas output sementara:
```bash
make clean
```

---

## Skenario Demonstrasi Program

1. Jalankan `./tiket_bioskop` dan pilih **Menu `[2]`** (Studio `1`) untuk menampilkan denah kursi 2D awal.
2. Pilih **Menu `[3]`** untuk memesan tiket baru (misalnya memilih kursi `B5` dan `B6` dengan tarif Mahasiswa), lalu periksa berkas `etiket_TIX-106.txt` yang otomatis tercetak dan lihat perubahan status kursi menjadi `[XX]` pada denah.
3. Pilih **Menu `[4]`** dan masukkan kode `TIX-106` untuk mendemonstrasikan proses verifikasi *Check-In* menggunakan **Binary Search** beserta jumlah langkah perbandingan `mid`.
4. Pilih **Menu `[7]`** untuk mengurutkan seluruh riwayat transaksi berdasarkan nominal pembayaran menggunakan **Selection Sort**.
5. Pilih **Menu `[10]`** untuk menampilkan rekapitulasi pendapatan serta persentase okupansi kursi tiap studio.