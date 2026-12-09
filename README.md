# Sistem Manajemen Perlombaan Mahasiswa Berbasis Terminal

**Tugas Akhir Individu — Mata Kuliah Algoritma dan Pemrograman**

| | |
|---|---|
| **Nama** | Banu Riyadi |
| **Kelas** | MKB 1A |
| **Mata Kuliah** | Algoritma dan Pemrograman |
| **Program Studi** | Mekatronika dan Kecerdasan Buatan |
| **Institusi** | Universitas Pendidikan Indonesia (UPI) Kampus Purwakarta |

---

## Deskripsi Program

Program ini adalah aplikasi berbasis terminal yang saya buat dengan bahasa C untuk mengelola data perlombaan mahasiswa. Fiturnya mulai dari mencatat lomba, mendaftarkan peserta, memberi nilai, sampai menentukan peringkat dan merekap nilai. Data disimpan di array of struct dengan kapasitas 100 lomba dan 100 peserta.

Ide programnya muncul dari masalah yang pernah saya alami sendiri waktu ikut mengadakan event dan perlombaan, yaitu NIM peserta ganda, data peserta yang susah dicari, salah urut peringkat, dan salah hitung rata-rata nilai.


### Fitur Utama

1. **Tambahkan Perlombaan** — menambah nama dan tanggal lomba.
2. **Tampilkan Perlombaan** — menampilkan daftar lomba.
3. **Tambahkan Peserta** — mendaftarkan peserta ke lomba, dengan NIM yang tidak boleh ganda.
4. **Tampilkan Peserta** — menampilkan data peserta, lomba yang diikuti, dan nilainya.
5. **Tambahkan Nilai** — memberi atau mengganti nilai peserta (0-100).
6. **Ranking Peserta** — mengurutkan peserta per lomba dari nilai tertinggi.
7. **Cari Peserta** — mencari peserta berdasarkan NIM.
8. **Rekap Nilai** — menampilkan jumlah peserta, rata-rata, nilai tertinggi, dan nilai terendah per lomba.
9. **Keluar** — menutup program.

## Calon Pengguna

Panitia lomba mahasiswa yang mencatat lomba, peserta, dan nilai, serta peserta lomba yang menerima hasil berupa nilai dan peringkat.


## Pemetaan Konsep

Semua kode ada di `src/main.c`.

| Konsep | Lokasi |
|---|---|
| Fungsi buatan sendiri | 13 fungsi di luar `main`, misalnya `tambahLomba()`, `rankingPeserta()`, dan `samaString()` |
| Struct | `struct Lomba` dan `struct Peserta` (baris 3-16) |
| Array of struct | `lomba[100]` dan `peserta[100]` (baris 18-19) |
| Sorting | Bubble Sort di `rankingPeserta()` (baris 253-261) |
| Searching | `cariIndexLomba()` (baris 53-61), `cariIndexPeserta()` (baris 63-71), `cariPeserta()` (baris 276-306) |
| Perbandingan string | `samaString()` (baris 42-51) |

---
## Cara Menjalankan

### Yang dibutuhkan

Compiler C, misalnya GCC. Kalau pakai Windows, GCC bisa didapat lewat MSYS2 atau MinGW-w64. Cek sudah terpasang atau belum dengan perintah ini di terminal:

```
gcc --version
```

### Lingkungan pengujian

Program ini saya kompilasi dan jalankan memakai GCC 16.2.0 (MSYS2) di Windows 11, lewat terminal PowerShell di VS Code.

### Mengambil kode

Clone repositori ini, atau download lewat tombol **Code** di GitHub, lalu masuk ke folder proyeknya:

```
git clone https://github.com/banuriyadi22/tugas-akhir-alprog-c-banu.git
cd tugas-akhir-alprog-c-banu
```

### Kompilasi

Jalankan perintah ini dari folder utama proyek (yang ada folder `src`-nya):

```
gcc src/main.c -o src/main.exe
```

Kalau pakai Linux atau Mac, hasilnya tidak perlu berakhiran `.exe`:

```
gcc src/main.c -o src/main
```

File hasil kompilasi (`main.exe`) sengaja tidak diunggah ke repositori, jadi kode perlu dikompilasi dulu sebelum dijalankan.

### Menjalankan program

Windows (PowerShell):

```
.\src\main.exe
```

Windows (CMD):

```
src\main.exe
```

Linux atau Mac:

```
./src/main
```

Setelah jalan, menu utama akan muncul dan terus tampil berulang sampai kamu memilih menu **9 (Keluar)**.

### Cara pakai

1. Pilih menu **1** untuk menambah lomba (isi nama lomba dan tanggal, contohnya `10-12-2026`).
2. Pilih menu **3** untuk mendaftarkan peserta: pilih ID lomba, lalu isi nama dan NIM. NIM tidak boleh sama dengan peserta lain.
3. Pilih menu **5** untuk memberi nilai: pilih ID peserta, lalu isi nilai 0 sampai 100.
4. Pilih menu **6** untuk melihat ranking per lomba.
5. Pilih menu **7** untuk mencari peserta lewat NIM.
6. Pilih menu **8** untuk melihat rekap nilai tiap lomba.
7. Pilih menu **9** untuk keluar dari program.

Data cuma tersimpan selama program berjalan, jadi akan hilang kalau program ditutup.

---



## Contoh Tampilan

Menu utama:

```
==============================================
   SISTEM MANAJEMEN PERLOMBAAN MAHASISWA
==============================================
1. Tambahkan Perlombaan
2. Tampilkan Perlombaan
3. Tambahkan Peserta
4. Tampilkan Peserta
5. Tambahkan Nilai
6. Ranking Peserta
7. Cari Peserta (NIM)
8. Rekap Nilai
9. Keluar
Pilih menu:
```

Ranking peserta (nilai yang sama dapat peringkat yang sama):

```
Ranking lomba: Lomba Coding
Peringkat  Nama                   NIM        Nilai
-----------------------------------------------------
1          Bagas                  2604554    92.00
1          Siti Aisyah            2501002    92.00
3          Andi Pratama           2501001    85.50
4          Rizky Fadillah         2501005    83.50
```

Rekap nilai per lomba:

```
Lomba           : Lomba Coding
Jumlah peserta  : 4
Sudah dinilai   : 4
Rata-rata nilai : 88.25
Nilai tertinggi : 92.00
Nilai terendah  : 83.50
```

---

## Struktur Data

Data disimpan di dua struct, masing-masing dalam array berkapasitas 100.

```c
struct Lomba {
    int id;
    char nama[50];
    char tanggal[20];
};

struct Peserta {
    int id;
    char nama[50];
    char nim[20];
    int idLomba;
    float nilai;
    int sudahDinilai;
};
```

- `idLomba` di struct `Peserta` menghubungkan peserta ke lomba yang dia ikuti (satu lomba bisa punya banyak peserta).
- `sudahDinilai` dipakai supaya peserta yang belum dinilai bisa dibedakan dari peserta yang dapat nilai 0.
- ID lomba dan ID peserta dibuat otomatis oleh program.

---

## Algoritma yang Dipakai

- **Searching:** Linear Search, dipakai untuk mencari lomba dan peserta berdasarkan ID, serta peserta berdasarkan NIM.
- **Sorting:** Bubble Sort (urut menurun) pada array indeks `urut[]`, jadi urutan data aslinya tidak ikut berubah. Peserta dengan nilai sama dapat peringkat yang sama.
- **Perbandingan string:** fungsi `samaString()` saya tulis sendiri, dipakai untuk mengecek NIM ganda dan mencocokkan NIM saat pencarian.
- **Pengolahan data:** rekap nilai menghitung rata-rata, nilai tertinggi, dan nilai terendah per lomba, hanya dari peserta yang sudah dinilai.

Semua searching dan sorting saya buat sendiri, tanpa fungsi siap pakai.

---

## Validasi Input

- Pilihan menu yang salah (huruf atau angka di luar 1-9) ditolak, lalu menu tampil lagi.
- Input ID dan nilai yang bukan angka diminta ulang sampai valid.
- Kalau data lomba atau peserta masih kosong, muncul pesan lalu kembali ke menu.
- Kalau kapasitas penuh (100 data), data baru ditolak dengan pesan.
- Kalau ID lomba atau ID peserta tidak ditemukan, prosesnya dibatalkan.
- NIM ganda ditolak saat mendaftar.
- Nilai di luar rentang 0-100 ditolak.

---

## Batasan Program

- Data belum tersimpan permanen (belum ada penyimpanan ke file).
- Kapasitas tetap, yaitu 100 lomba dan 100 peserta.
- Belum ada fitur ubah dan hapus data lomba atau peserta (yang bisa diganti cuma nilai).
- Satu NIM cuma bisa ikut satu lomba.
- Format tanggal belum divalidasi.
- Kalau teks yang diketik melebihi batas (nama 49 karakter, NIM dan tanggal 19 karakter), sisa karakternya terbaca sebagai input berikutnya.
- Kalau input habis di tengah program (EOF, misalnya Ctrl+D), program jadi berputar terus. Kalau dipakai biasa lewat keyboard, hal ini tidak terjadi.

---

## Sumber Pustaka dan Kode

Program hanya memakai pustaka C (`<stdio.h>`) dan tidak memakai kode dari pihak lain. Bantuan AI yang saya pakai dijelaskan di [penggunaan-ai.md](docs/penggunaan-ai.md).

## Struktur Folder

```
tugas-akhir-alprog-c-banu/
├── docs/
│   ├── usulan-masalah.md
│   ├── rancangan.md
│   ├── catatan-proses.md
│   ├── pengujian.md
│   ├── penggunaan-ai.md
│   └── laporan.md
├── src/
│   └── main.c
├── .gitignore
└── README.md
```

| Dokumen | Isi |
|---|---|
| [usulan-masalah.md](docs/usulan-masalah.md) | Latar belakang dan masalah yang diangkat |
| [rancangan.md](docs/rancangan.md) | Rancangan program & fungsi yang dipakai |
| [catatan-proses.md](docs/catatan-proses.md) | Catatan proses pengerjaan |
| [pengujian.md](docs/pengujian.md) | Hasil pengujian |
| [penggunaan-ai.md](docs/penggunaan-ai.md) | Laporan penggunaan AI |
| [laporan.md](docs/laporan.md) | Laporan proyek akhir |

---

## Link Tautan Video

[Video Desmonstrasi melalui Instagram](https://www.instagram.com/reel/DguVWhzz3Fj/?avpt=MWNybjFsNG0za2xqeA==) 