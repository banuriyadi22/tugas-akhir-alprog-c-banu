# LAPORAN PROYEK AKHIR
## Sistem Manajemen Perlombaan Mahasiswa (Program Terminal Bahasa C)


**Nama : Banu Riyadi**
**Mata Kuliah : Algoritma dan Pemrograman**


## 1. Analisis Masalah dan Bukti Empathize

### 1.1 Latar Belakang

Di sekolah ataupun kampus lomba biasanya diurus oleh panitia dari osis, eskul, himpunan atau UKM. Pendataan pesertanya sering dilakukan seadanya, misalnya dicatat di chat grup, buku catatan, atau spreadsheet yang formatnya berubah-ubah tergantung siapa yang mengisi. Selama pesertanya masih sedikit, cara ini masih bisa jalan. Masalah mulai muncul waktu peserta bertambah dan nilai harus direkap dengan cepat.

Saya sendiri beberapa kali ikut mengadakan event dan perlombaan, dan masalah-masalah itu betul-betul saya alami. Karena itu saya memilih topik ini untuk proyek akhir.

### 1.2 Hasil Empathize

Dari pengalaman saya sebagai panitia, ada empat masalah yang paling sering muncul:

1. **Nomor induk ganda.** Ada peserta yang terdaftar dua kali, sehingga jumlah peserta di data tidak sama dengan jumlah peserta sebenarnya.
2. **Susah mencari data peserta lama.** Kalau ada yang bertanya soal statusnya, kami harus menggulir daftar satu per satu sampai ketemu.
3. **Salah urut peringkat.** Mengurutkan nilai secara manual gampang keliru, apalagi kalau ada peserta dengan nilai yang sama.
4. **Salah hitung rekap.** Rata-rata, nilai tertinggi, dan nilai terendah per lomba dihitung dengan tangan atau kalkulator, dan beberapa kali hasilnya meleset.

Pihak yang terdampak adalah panitia (yang mendata dan merekap), juri (yang nilainya harus dipindahkan lagi oleh panitia), dan peserta (yang bisa menerima peringkat yang salah).

### 1.3 Rumusan Masalah

Dari temuan di atas, saya merumuskan beberapa pertanyaan yang harus dijawab oleh program:

1. Bagaimana caranya agar satu peserta tidak bisa terdaftar dua kali?
2. Bagaimana mencari data peserta dengan cepat?
3. Bagaimana membuat peringkat yang benar, termasuk kalau ada nilai yang sama?
4. Bagaimana menghitung rata-rata, nilai tertinggi, dan nilai terendah tiap lomba secara otomatis?
5. Bagaimana supaya input yang salah (menu tidak valid, nilai di luar rentang, data kosong, kapasitas penuh) tidak membuat program error?

## 2. Solusi

Solusi yang saya buat adalah program terminal berbahasa C untuk mengelola data lomba, peserta, dan nilai. Programnya memakai menu yang terus berulang sampai pengguna memilih keluar.

### 2.1 Fitur Program

Menu yang tersedia:

1. **Tambahkan Perlombaan** (`tambahLomba`): menambah lomba baru, ID dibuat otomatis.
2. **Tampilkan Perlombaan** (`tampilLomba`): menampilkan semua lomba dalam bentuk tabel.
3. **Tambahkan Peserta** (`tambahPeserta`): mendaftarkan peserta ke sebuah lomba, sekaligus mengecek apakah NIM sudah pernah dipakai.
4. **Tampilkan Peserta** (`tampilPeserta`): menampilkan semua peserta beserta lomba dan nilainya.
5. **Tambahkan Nilai** (`tambahNilai`): mengisi nilai peserta dengan batas 0 sampai 100.
6. **Ranking Peserta** (`rankingPeserta`): mengurutkan peserta dalam satu lomba dari nilai tertinggi.
7. **Cari Peserta (NIM)** (`cariPeserta`): mencari peserta berdasarkan NIM.
8. **Rekap Nilai** (`rekapNilai`): menghitung statistik nilai tiap lomba.
9. **Keluar**: mengakhiri program.

### 2.2 Algoritma yang Dipakai

**Pencarian.** Saya memakai linear search di `cariIndexLomba()`, `cariIndexPeserta()`, dan `cariPeserta()`. Array dicek dari indeks pertama sampai data yang dicari ketemu. Kalau tidak ketemu, fungsi mengembalikan `-1` atau menampilkan pesan bahwa data tidak ditemukan. Karena datanya paling banyak 100, cara ini sudah cukup cepat dan kodenya juga mudah dipahami.

**Pengurutan.** Untuk ranking, saya memakai bubble sort dengan urutan menurun. Yang diurutkan bukan array `peserta` langsung, tetapi array bantu `urut[]` yang menyimpan indeks peserta. Jadi urutan data aslinya tetap aman dan ID peserta tidak berubah.

**Peringkat kembar.** Kalau dua peserta punya nilai yang sama, keduanya diberi peringkat yang sama, dan peringkat berikutnya melompat. Misalnya hasilnya 1, 1, 3, bukan 1, 1, 2. Caranya dengan membandingkan nilai peserta saat ini dengan nilai peserta sebelumnya.

**Perbandingan string.** Saya menulis fungsi `samaString()` sendiri untuk membandingkan dua string karakter demi karakter. Fungsi ini dipakai saat mengecek NIM ganda dan saat mencari peserta berdasarkan NIM.

**Rekap nilai.** Fungsi `rekapNilai()` menghitung jumlah peserta, jumlah yang sudah dinilai, rata-rata, nilai tertinggi, dan nilai terendah untuk setiap lomba. Rata-rata hanya dihitung dari peserta yang sudah punya nilai, supaya peserta yang belum dinilai tidak menurunkan rata-rata.

### 2.3 Validasi Input

- **Pilihan menu bukan angka atau di luar 1 sampai 9:** muncul pesan "Pilihan tidak valid", lalu menu ditampilkan lagi.
- **ID atau nilai yang diinput bukan angka:** `bacaInt()` dan `bacaFloat()` meminta input diulang sampai valid.
- **Data lomba kosong** saat tambah peserta, ranking, atau rekap: muncul pesan, lalu kembali ke menu.
- **Data peserta kosong** saat tambah nilai atau cari peserta: muncul pesan, lalu kembali ke menu.
- **Kapasitas penuh (100 data):** data baru ditolak.
- **ID lomba atau ID peserta tidak ditemukan:** proses dibatalkan.
- **NIM sudah terdaftar:** peserta tidak ditambahkan.
- **Nilai di luar 0 sampai 100:** nilai ditolak.
- **Nilai yang sudah pernah diisi:** program memberi tahu bahwa nilai lama akan diganti.


## 3. Manfaat dan Batasan Program

### 3.1 Manfaat

- Data lomba dan peserta jadi lebih rapi karena tersimpan dengan struktur yang jelas.
- NIM ganda otomatis ditolak, jadi data peserta lebih bisa dipercaya.
- Mencari peserta cukup dengan memasukkan NIM.
- Peringkat dihitung oleh program, jadi risiko salah urut berkurang, termasuk untuk nilai yang sama.
- Rata-rata, nilai tertinggi, dan nilai terendah per lomba keluar otomatis tanpa hitung manual.
- Input yang salah tidak membuat program berhenti mendadak.
- Programnya ringan dan berjalan di terminal, tanpa perlu instal apa-apa selain compiler C.

### 3.2 Batasan

- **Data tidak disimpan permanen.** Semua data ada di memori, jadi hilang kalau program ditutup. Belum ada fitur simpan ke file.
- **Kapasitas tetap.** Maksimal 100 lomba dan 100 peserta, karena memakai array.
- **Belum ada fitur edit dan hapus** untuk data lomba dan peserta. Yang bisa diubah hanya nilai peserta.
- **Satu NIM hanya bisa ikut satu lomba**, karena NIM harus unik di seluruh data.
- **Tanggal tidak divalidasi.** Format `dd-mm-yyyy` hanya sebagai petunjuk, dan disimpan sebagai teks biasa.
- **Panjang teks dibatasi.** Nama maksimal 49 karakter, sedangkan NIM dan tanggal maksimal 19 karakter.
- **Tidak ada login.** Siapa pun yang menjalankan program bisa menambah atau mengubah data.
- **Tampilannya masih teks di terminal**, belum ada antarmuka grafis.

## 4. Rancangan Struktur Data

### 4.1 Struct

Saya membuat dua struct, yaitu `Lomba` dan `Peserta`.

**struct Lomba**

- `int id` : ID lomba, dibuat otomatis dari `jumlahLomba + 1`
- `char nama[50]` : nama lomba
- `char tanggal[20]` : tanggal pelaksanaan

**struct Peserta**

- `int id` : ID peserta, dibuat otomatis dari `jumlahPeserta + 1`
- `char nama[50]` : nama peserta
- `char nim[20]` : NIM peserta, tidak boleh sama dengan peserta lain
- `int idLomba` : ID lomba yang diikuti (penghubung ke struct `Lomba`)
- `float nilai` : nilai peserta, 0 sampai 100
- `int sudahDinilai` : penanda, `0` berarti belum dinilai dan `1` berarti sudah

### 4.2 Variabel Global

```c
struct Lomba lomba[100];
struct Peserta peserta[100];

int jumlahLomba = 0;
int jumlahPeserta = 0;
```

Array `lomba` dan `peserta` adalah array of struct untuk menyimpan data. `jumlahLomba` dan `jumlahPeserta` menyimpan banyaknya data saat ini, sekaligus menunjukkan indeks kosong berikutnya. Selain itu, di dalam `rankingPeserta()` ada array lokal `urut[100]` yang dipakai untuk mengurutkan indeks peserta.

### 4.3 Hubungan Antar Data

Satu lomba bisa punya banyak peserta, tetapi satu peserta hanya terdaftar di satu lomba. Hubungannya lewat `idLomba` di struct `Peserta` yang menunjuk ke `id` di struct `Lomba`.

### 4.4 Alasan Memilih Struktur Ini

- **Struct** dipakai karena data lomba dan peserta terdiri dari beberapa tipe yang berbeda (teks, bilangan bulat, desimal), dan lebih enak kalau dikelompokkan per entitas.
- **Array of struct** dipilih karena jumlah datanya kecil dan mudah diakses lewat indeks, sesuai dengan materi yang kami pelajari di kelas.
- **Dua struct terpisah** dipilih supaya nama dan tanggal lomba tidak perlu ditulis berulang di setiap peserta. Selain itu, pengelompokan peserta per lomba untuk ranking dan rekap jadi lebih mudah.
- **Field `sudahDinilai`** saya tambahkan karena nilai `0` bisa saja nilai yang sah. Tanpa penanda ini, saya tidak bisa membedakan peserta yang dapat nilai 0 dengan peserta yang belum dinilai.
- **Array indeks `urut[]`** dipakai agar saat sorting tidak perlu memindahkan struct yang ukurannya besar, dan urutan data asli tetap utuh.

### 4.5 Daftar Fungsi

- `bacaInt()` : membaca bilangan bulat dan mengulang input kalau salah
- `bacaFloat()` : membaca bilangan desimal dan mengulang input kalau salah
- `samaString()` : membandingkan dua string, hasilnya 1 kalau sama dan 0 kalau beda
- `cariIndexLomba()` : mencari indeks lomba berdasarkan ID
- `cariIndexPeserta()` : mencari indeks peserta berdasarkan ID
- `tambahLomba()`, `tampilLomba()` : mengelola data lomba
- `tambahPeserta()`, `tampilPeserta()` : mengelola data peserta
- `tambahNilai()` : mengisi atau mengganti nilai
- `rankingPeserta()` : mengurutkan dan menentukan peringkat
- `cariPeserta()` : mencari peserta berdasarkan NIM
- `rekapNilai()` : menghitung statistik nilai per lomba
- `main()` : menampilkan menu berulang dengan `do-while` dan `switch`


## 5. Kendala yang Dialami

Saat pertama kali membuat input nama, saya memakai `scanf("%s")`. Ternyata nama yang punya spasi jadi terpotong, misalnya "Budi Santoso" hanya tersimpan sebagai "Budi". Saya mengatasinya dengan mengganti formatnya menjadi `scanf(" %49[^\n]", )` supaya satu baris dibaca penuh. Angka 49 juga membatasi jumlah karakter agar tidak melebihi ukuran array. Beberapa kali code error dikarenakan kesalahan kecil seperti lupa menambahkan `;` ataupun `""`.

## 6. Penutup

Program ini dibuat untuk menjawab masalah yang saya temui langsung saat mengurus lomba, yaitu Nomor induk ganda, pencarian data yang lama, salah urut peringkat, dan salah hitung rekap. Untuk pengembangan berikutnya, program bisa ditambah fitur simpan ke file, edit dan hapus data, serta dukungan agar satu peserta bisa mengikuti lebih dari satu lomba.

Link GitHub : [Github banuriyadi22](https://github.com/banuriyadi22/tugas-akhir-alprog-c-banu)

Link video demo : [Video Demonstrasi melalui Instagram](https://www.instagram.com/reel/DguVWhzz3Fj/?avpt=MWNybjFsNG0za2xqeA==) 