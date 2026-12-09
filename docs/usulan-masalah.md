# Usulan Masalah: Sistem Manajemen Perlombaan Mahasiswa


**Nama : Banu Riyadi**
**Mata Kuliah : Algoritma dan Pemrograman**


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

**Pengalaman pribadi:** Saya pernah ikut sebagai panitia Clavesta (classmeet saat SMA) pada 19 Juni 2025. Ada peserta yang salah menulis nomor induk (NIS) saat mendaftar, sehingga datanya harus diperiksa ulang. Mencari data seorang peserta juga memakan waktu karena daftar harus dicek satu per satu, dan terjadi kesalahan saat mengurutkan peringkat serta menghitung rata-rata, nilai tertinggi, dan nilai terendah. Masalah serupa bisa terjadi pada lomba mahasiswa, di mana nomor induknya adalah NIM. Karena itu saya membuat program yang menolak NIM ganda, mencari peserta berdasarkan NIM, dan menyusun peringkat serta rekap nilai secara otomatis.


Program juga memvalidasi pilihan menu, input angka pada ID dan nilai, ID yang tidak ditemukan, data kosong, dan kapasitas penuh.

## 4. Solusi

Program terminal berbahasa C dengan menu berulang untuk menambah dan menampilkan lomba dan peserta, memberi nilai, menampilkan ranking per lomba, mencari peserta berdasarkan NIM, dan merekap nilai per lomba. NIM ganda ditolak saat pendaftaran.

Program juga memvalidasi pilihan menu, input angka pada ID dan nilai, ID yang tidak ditemukan, data kosong, dan kapasitas penuh.

## 5. Batasan

- Hanya berjalan di terminal.
- Maksimal 100 lomba dan 100 peserta.
- Data tidak disimpan ke file, sehingga hilang saat program ditutup.
- Satu NIM hanya dapat mengikuti satu lomba.
- Belum ada fitur hapus data dan ubah data (kecuali nilai).
- Format tanggal belum divalidasi.

## 6. Rencana 'Struct'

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

Tertera pada baris ke 253-261, saya menggunakan 'Bubble sorting' untuk mengurutkan peserta dari nilai tertinggi ke terendah

## 8. Searching

- Tertera pada baris ke 53-61, saya memakai `cariIndexLomba` untuk mencari posisi data lomba berdasarkan ID Lomba
- Tertera pada baris ke 63-71, saya memakai `cariIndexPeserta` untuk mencari posisi data peserta berdasarkan ID Peserta
- Tertera pada baris ke 276-306, saya memakai `cariPeserta` untuk mencari dan menampilkan informasi peserta berdasarkan NIM