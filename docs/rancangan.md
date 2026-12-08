# Pseudocode: Sistem Manajemen Perlombaan Mahasiswa

## Deklarasi Global

```text
STRUKTUR Lomba
    id       : integer
    nama     : string[50]
    tanggal  : string[20]
AKHIR STRUKTUR

STRUKTUR Peserta
    id           : integer
    nama         : string[50]
    nim          : string[20]
    idLomba      : integer
    nilai        : float
    sudahDinilai : integer
AKHIR STRUKTUR

DEKLARASIKAN:
    lomba[100]   : array of Lomba
    peserta[100] : array of Peserta

    jumlahLomba   <- 0
    jumlahPeserta <- 0
```

## Program Utama

```text
PROGRAM SistemManajemenPerlombaan
DEKLARASIKAN:
    pilihan : integer
ALGORITMA
    ULANGI
        TAMPILKAN menu 1 sampai 9
        BACA pilihan
        JIKA input bukan angka MAKA
            pilihan <- 0
            buang sisa baris input
        AKHIR JIKA
        PILIH pilihan DARI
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
        AKHIR PILIH
    SAMPAI pilihan = 9
AKHIR PROGRAM
```
