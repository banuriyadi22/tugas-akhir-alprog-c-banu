# Laporan Penggunaan AI
## Proyek Akhir: Sistem Manajemen Perlombaan Mahasiswa

**Nama : Banu Riyadi**
**Mata Kuliah : Algoritma dan Pemrograman**
**AI yang digunakan : Claude**


## Pendahuluan

Di proyek ini saya memakai AI sebagai teman belajar dan pengecek, bukan untuk menggantikan proses mengerjakan. saya juga menggunakan AI untuk memahami konsep, menyusun rancangan, dan memeriksa hasil implementasi. dengan menanyakan beberapa pertanyaan seperti penjelasan syntax Markdown, struktur awal projek sistem manajemen perlombaan mahasiswa, dan juga saran pengganti scanf agar bisa membaca spasi.


## 1. Penjelasan Syntax Markdown

### Pertanyaan ke AI

*"Syntax apa saja yang digunakan didalam Markdown"*

### Keluaran AI 

AI menjelaskan syntax Markdown yang dipakai di laporan:

| Elemen | Cara menulis | Hasil |
|---|---|---|
| Judul | `# Judul`, `## Subjudul`, `### Sub-subjudul` | Jumlah `#` menentukan tingkat judul (1 sampai 6) |
| Teks tebal | `**teks**` | **teks** |
| Teks miring | `*teks*` | *teks* |
| Kode satu baris | `` `kode` `` (diapit satu backtick) | `kode` |
| Blok kode | tiga backtick, lalu nama bahasa, misalnya `c` | Kode tampil dalam kotak dengan warna syntax |
| Daftar poin | `- item` | Daftar dengan tanda titik |
| Daftar bernomor | `1. item` | Daftar urut angka |
| Tabel | Baris header dipisah `\|`, lalu baris pemisah `\|---\|---\|` | Tabel dengan kolom |
| Garis pemisah | `---` | Garis horizontal |
| Tautan | `[teks](https://alamat)` | Teks yang bisa diklik |
| Gambar | `![keterangan](nama-file.png)` | Gambar muncul di dokumen |

Selain tabel di atas, AI juga menjelaskan empat hal yang sering bikin tampilan rusak:

1. Tabel wajib punya baris pemisah (`|---|---|`) setelah header.
2. Tanda `|` di dalam isi tabel harus ditulis `\|`.
3. Blok kode yang di dalamnya ada tiga backtick perlu dibungkus dengan pembuka empat backtick.
4. Harus ada baris kosong sebelum daftar dan tabel.

### Bagian yang saya ambil

- Seluruh syntax di tabel di atas saya pakai untuk menulis laporan proyek, laporan pengujian, dan laporan ini.
- Aturan nomor 2 saya pakai waktu menulis kondisi `nilai < 0 || nilai > 100` di tabel pengujian, supaya tanda `||` tidak merusak kolom.
- Aturan nomor 3 saya pakai waktu menaruh contoh kode di dalam laporan `.md`.
- Setelah itu saya cek tampilannya dengan shortcut **CTRL + Shift + V**

## 2. Struktur Awal Proyek Sistem Manajemen Perlombaan

### Pertanyaan ke AI

*"Saran Struktur yang digunakan pada sistem manajemen perlombaan"*

### Keluaran AI 

AI menyarankan langkah berpikir berikut:

1. Tentukan dulu data apa yang perlu disimpan (perlombaan dan peserta).
2. Tentukan hubungan antar data (satu lomba punya banyak peserta, jadi peserta menyimpan `idLomba`).
3. Tentukan tempat penyimpanan (array of struct dengan variabel penghitung jumlah).
4. Tentukan fungsi yang dibutuhkan (satu fitur menu satu fungsi, plus fungsi bantu).
5. Buat menu utama dengan `do-while` dan `switch`.
6. Tambahkan validasi belakangan setelah alur dasar jalan.

AI juga memberi kerangka awal:

```c
#include <stdio.h>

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

struct Lomba lomba[100];
struct Peserta peserta[100];
int jumlahLomba = 0;
int jumlahPeserta = 0;

// fungsi bantu: bacaInt, bacaFloat, samaString, cariIndexLomba, cariIndexPeserta
// fungsi fitur : tambahLomba, tampilLomba, tambahPeserta, tampilPeserta,
//                tambahNilai, rankingPeserta, cariPeserta, rekapNilai

int main() {
    int pilihan;
    do {
        // tampilkan menu 1-9, baca pilihan
        // switch (pilihan) { ... }
    } while (pilihan != 9);
    return 0;
}
```

Beserta alasan rancangannya:

- Dua struct dipisah supaya data lomba tidak ditulis berulang di tiap peserta.
- Field `sudahDinilai` dipakai karena nilai 0 bisa saja nilai yang sah.
- ID dibuat otomatis supaya tidak ada ID kembar.
- Ranking diurutkan lewat array indeks `urut[]`, bukan memindahkan struct, supaya urutan data asli tidak berubah.

### Bagian yang saya ambil

- **Saya ambil:** pembagian dua struct (`Lomba` dan `Peserta`), `idLomba` sebagai penghubung, array of struct dengan penghitung jumlah, dan pola menu `do-while` dengan `switch`.
- **Saya kerjakan sendiri:** isi semua fungsi, validasi input, pengecekan NIM ganda, fitur rekap nilai, dan penyesuaian dengan ketentuan tugas (jumlah fungsi, kapasitas minimal, pengolahan data). 
- **Yang saya ubah dari kerangka awal:** menambahkan fungsi `samaString` untuk membandingkan **NIM**


## 3. Saran Pengganti `scanf` agar Bisa Membaca Spasi

### Pertanyaan ke AI

*"Saran lain selain scanf supaya bisa membaca nama yang di spasi"*

Masalah yang saya alami: waktu input nama pakai `scanf("%s", nama)`, "Budi Santoso" cuma tersimpan "Budi", dan "Santoso" tertinggal di buffer lalu terbaca sebagai input berikutnya.

### Keluaran AI

**Penyebab:** `%s` berhenti membaca saat ketemu spasi, tab, atau baris baru, jadi cuma cocok untuk satu kata.

**Pilihan A: `scanf` dengan `%[^\n]`**

```c
scanf(" %49[^\n]", nama);
```

- Spasi sebelum `%` melewati sisa baris baru dari input sebelumnya.
- `%[^\n]` membaca semua karakter sampai baris baru, termasuk spasi.
- Angka `49` membatasi jumlah karakter supaya tidak melebihi `char nama[50]`.

**Pilihan B: `fgets`**

```c
fgets(nama, sizeof(nama), stdin);
// buang karakter '\n' di akhir (fgets ikut menyimpannya)
int i = 0;
while (nama[i] != '\0' && nama[i] != '\n') {
    i++;
}
nama[i] = '\0';
```

**Perbandingan:**

| Aspek | `scanf("%s")` | `scanf(" %49[^\n]")` | `fgets` |
|---|---|---|---|
| Bisa membaca spasi | Tidak | Ya | Ya |
| Batas panjang | Tidak ada | Ada (49) | Ada (sesuai ukuran array) |
| Karakter `\n` | Tertinggal di buffer | Tertinggal di buffer | Ikut tersimpan, harus dibuang |
| Dipakai bareng `scanf("%d")` | Bisa | Bisa (karena spasi di depan) | Rawan, sisa `\n` bisa terbaca sebagai baris kosong |

### Bagian yang saya ambil

- Saya menggunakan `scanf(" %49[^\n]", nama)` untuk membaca nama lomba dan nama peserta yang mengandung spasi. Untuk tanggal dan NIM, saya menyesuaikan batas karakter dengan ukuran array yang digunakan. Dengan adanya spasi di awal format, sisa baris baru dari input sebelumnya bisa dilewati, sehingga saya tidak perlu menambahkan kode untuk membersihkan buffer setiap kali membaca teks.

- Kalau menggunakan `fgets()`, saya perlu menangani sisa karakter baris baru dari input sebelumnya agar tidak terbaca sebagai input teks berikutnya. Jadi, saya memilih `scanf()` karena lebih sesuai dengan cara input yang sudah dipakai dalam program saya.

### Hasil dan kekurangan yang ditemukan

Setelah diterapkan, nama yang ada spasinya (misalnya "Andi Pratama") tersimpan utuh dan terbaca benar di semua menu. Waktu pengujian, ketemu satu kekurangan: kalau nama diketik **lebih dari 49 karakter**, array memang aman dari overflow, tapi karakter sisanya tertinggal di buffer dan terbaca sebagai input berikutnya (misalnya sebagai tanggal), sehingga urutan input berantakan. Saran perbaikannya:

```c
scanf(" %49[^\n]", nama);
while (getchar() != '\n');   // buang sisa karakter di baris yang sama
```

Kalau nama kurang dari 50 karakter (pemakaian normal), masalah ini tidak muncul, jadi saya mencatatnya sebagai batasan program.

## Sumber belajar & referensi

1. Mengenal 'fungsi' pada bahasa c
(https://docs.google.com/presentation/d/1BQ1UqVSLNM3Z_SrKngb8Ko930a2yAMQB6wavJGtcjQs/edit?slide=id.p#slide=id.p)
2. Mengenal tipe data enum pada c 
(https://www.petanikode.com/c-enum/)
3. Mengenal tipe data struct
(https://www.petanikode.com/c-struct/)
4. Belajar alforitma searching 
(https://docs.google.com/presentation/d/1GNXZnHHLizWjOevQxcaU_IN1dMjkJvGm/edit)
5. Belajar algoritma sorting 
(https://docs.google.com/presentation/d/1rXBoUOdP7Kqm_fVMWT0UfAi24Sr15YDh/edit?slide=id.p1#slide=id.p1)