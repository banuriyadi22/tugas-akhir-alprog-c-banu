# Usulan Masalah: Sistem Manajemen Perlombaan Mahasiswa

## 1. Masalah

Panitia perlombaan mahasiswa perlu mengelola data lomba, peserta, dan nilai. Jika dicatat secara manual, dapat terjadi:

- Kesalahan peserta yang menggunakan NIM yang sama dengan peserta lain
- Pencarian data peserta yang memakan waktu lebih lama
- Kesalahan ketika mengurutkan peringkat peserta
- Kesalahan pada saat menghitung rata-rata, nilai tertinggi, dan nilai terendah

## 2. Pengguna

| Pengguna | Peran |
|----------|-------|
| Panitia lomba | Operator program: memasukkan data lomba, peserta, dan nilai |
| Peserta lomba | Penerima hasil: informasi nilai dan peringkat |

## 3. Bukti Konteks

**Skenario:** satu kegiatan mahasiswa mengadakan beberapa lomba. Panitia harus mendaftarkan peserta, mencatat nilai, lalu mengumumkan peringkat tiap lomba. Semakin banyak peserta, semakin besar risiko salah catat dan salah urut jika dikerjakan manual.

**Pengalaman pribadi:** Saya pernah mengalami kendala saat mengadakan event
perlombaan. Ada peserta yang menggunakan NIM yang sama dengan peserta lain,
sehingga data harus diperiksa ulang. Mencari data seorang peserta juga memakan waktu
lama karena daftar harus dicek satu per satu. Selain itu, terjadi kesalahan
saat mengurutkan peringkat serta saat menghitung rata-rata, nilai tertinggi, dan
nilai terendah. Dari pengalaman tersebut, saya merancang program yang dapat menolak
NIM ganda, mencari peserta berdasarkan NIM, dan menyusun peringkat serta rekap nilai
secara otomatis.

**Nama kegiatan dan waktu:** Clavesta (Classmeet pada saat SMA), 19 Juni 2025

## 4. Solusi

Program terminal berbahasa C dengan menu berulang:

1. Tambahkan perlombaan
2. Tampilkan perlombaan
3. Tambahkan peserta (NIM ganda ditolak)
4. Tampilkan peserta
5. Tambahkan nilai (rentang 0-100)
6. Ranking peserta per lomba
7. Cari peserta berdasarkan NIM
8. Rekap nilai per lomba
9. Keluar

Program juga memvalidasi pilihan menu, input angka pada ID dan nilai, ID yang tidak ditemukan, data kosong, dan kapasitas penuh.

## 5. Batasan

- Hanya berjalan di terminal.
- Maksimal 100 lomba dan 100 peserta.
- Data tidak disimpan ke file, sehingga hilang saat program ditutup.
- Satu NIM hanya dapat mengikuti satu lomba.
- Belum ada fitur hapus data dan ubah data (kecuali nilai).
- Format tanggal belum divalidasi.

## 6. Rencana Data

Data disimpan dalam array of struct: `lomba[100]` dan `peserta[100]`. Keduanya dihubungkan lewat `idLomba`.

| Struct | Atribut | Tipe | Keterangan |
|--------|---------|------|------------|
| Lomba | id | int | Nomor urut otomatis |
| Lomba | nama | char[50] | Nama lomba |
| Lomba | tanggal | char[20] | Format dd-mm-yyyy |
| Peserta | id | int | Nomor urut otomatis |
| Peserta | nama | char[50] | Nama peserta |
| Peserta | nim | char[20] | Tidak boleh ganda |
| Peserta | idLomba | int | Lomba yang diikuti |
| Peserta | nilai | float | 0-100 |
| Peserta | sudahDinilai | int | 0 = belum, 1 = sudah |

## 7. Sorting

## 8. Searching