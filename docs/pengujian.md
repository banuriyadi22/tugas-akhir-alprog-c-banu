# Laporan Pengujian
## Sistem Manajemen Perlombaan Mahasiswa


**Nama : Banu Riyadi**
**Mata Kuliah : Algoritma dan Pemrograman**


### 1. Tujuan Pengujian

Pengujian ini dibuat untuk memastikan semua fitur di program Sistem Manajemen Perlombaan Mahasiswa berjalan sesuai fungsinya. Yang diuji meliputi pengelolaan data lomba dan peserta, pemberian nilai, pencarian peserta, ranking, dan rekap nilai.

### 2. Ruang Lingkup Pengujian

Fitur yang diuji:

- Menambah dan menampilkan data perlombaan.
- Menambah dan menampilkan data peserta.
- Menambah dan memperbarui nilai peserta.
- Mencari peserta berdasarkan NIM.
- Mengurutkan ranking peserta berdasarkan nilai.
- Menampilkan rekap nilai tiap perlombaan.
- Menangani input yang tidak valid dan kondisi data kosong.

### 3. Hasil Pengujian

Kolom "Keterangan dari kode" berisi hasil penelusuran saya pada kode program. Kolom "Hasil uji" diisi setelah skenario benar-benar dijalankan di terminal.

| No | Input | Hasil yang diharapkan | Keterangan dari kode | Hasil uji |
|---|---|---|---|---|
| 1 | Tambah perlombaan dengan nama dan tanggal yang valid | Data lomba tersimpan dengan ID otomatis dan muncul pesan berhasil | Data masuk ke array `lomba`, lalu `jumlahLomba` bertambah satu | Berhasil |
| 2 | Pilih menu tampil perlombaan setelah ada data | Daftar lomba menampilkan ID, nama, dan tanggal | `tampilLomba()` menampilkan semua data yang tersimpan | Berhasil |
| 3 | Pilih menu tampil perlombaan saat data masih kosong | Muncul pesan bahwa belum ada data lomba | Kode mengecek `jumlahLomba == 0` lalu menampilkan pesan | Berhasil |
| 4 | Tambah peserta saat belum ada perlombaan | Peserta tidak ditambahkan dan pengguna diminta menambah lomba dulu | `tambahPeserta()` berhenti jika `jumlahLomba == 0` | Berhasil |
| 5 | Tambah peserta dengan ID lomba valid, nama, dan NIM baru | Peserta tersimpan dengan ID otomatis, terhubung ke lomba, dan berstatus belum dinilai | Data peserta diisi, `nilai = 0` dan `sudahDinilai = 0`, lalu `jumlahPeserta` bertambah | Berhasil |
| 6 | Tambah peserta dengan ID lomba yang tidak ada | Peserta tidak ditambahkan dan muncul pesan ID lomba tidak ditemukan | Proses dibatalkan jika `cariIndexLomba()` mengembalikan `-1` | Berhasil |
| 7 | Tambah peserta dengan NIM yang sudah terdaftar | Peserta ditolak dan muncul pesan NIM sudah terdaftar | NIM dibandingkan dengan `samaString()`, penambahan dibatalkan jika ada yang cocok | Berhasil |