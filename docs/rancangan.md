# Pseudocode: Sistem Manajemen Perlombaan Mahasiswa

## Struktur Data

```text
STRUCT Lomba   : id, nama, tanggal
STRUCT Peserta : id, nama, nim, idLomba, nilai, sudahDinilai

lomba[100], peserta[100]
jumlahLomba <- 0
jumlahPeserta <- 0
```

## Program Utama

```text
MULAI
    ULANGI
        TAMPILKAN menu 1 sampai 9
        BACA pilihan
        JIKA pilihan bukan angka MAKA pilihan <- 0, buang sisa input

        PILIH pilihan
            1 : tambahLomba()
            2 : tampilLomba()
            3 : tambahPeserta()
            4 : tampilPeserta()
            5 : tambahNilai()
            6 : rankingPeserta()
            7 : cariPeserta()
            8 : rekapNilai()
            9 : TAMPILKAN "Terima kasih"
            LAINNYA : TAMPILKAN "Pilihan tidak valid"
    SAMPAI pilihan == 9
SELESAI
```