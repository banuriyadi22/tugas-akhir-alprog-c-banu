# Pseudocode: Sistem Manajemen Perlombaan Mahasiswa


**Nama : Banu Riyadi**
**Mata Kuliah : Algoritma dan Pemrograman**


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

## Fungsi Bantu

```text
FUNGSI bacaInt() -> integer
DEKLARASIKAN:
    x : integer
ALGORITMA
    SELAMA input ke x gagal LAKUKAN
        buang sisa baris input
        TAMPILKAN "Input harus berupa angka"
    AKHIR SELAMA
    KEMBALIKAN x
AKHIR FUNGSI

FUNGSI bacaFloat() -> float
DEKLARASIKAN:
    x : float
ALGORITMA
    SELAMA input ke x gagal LAKUKAN
        buang sisa baris input
        TAMPILKAN "Input harus berupa angka"
    AKHIR SELAMA
    KEMBALIKAN x
AKHIR FUNGSI

FUNGSI samaString(a, b : string) -> integer
DEKLARASIKAN:
    i : integer
ALGORITMA
    i <- 0
    SELAMA a[i] != '\0' DAN b[i] != '\0' LAKUKAN
        JIKA a[i] != b[i] MAKA
            KEMBALIKAN 0
        AKHIR JIKA
        i <- i + 1
    AKHIR SELAMA
    JIKA a[i] = b[i] MAKA
        KEMBALIKAN 1
    SELAIN ITU
        KEMBALIKAN 0
    AKHIR JIKA
AKHIR FUNGSI

FUNGSI cariIndexLomba(id : integer) -> integer
DEKLARASIKAN:
    i : integer
ALGORITMA
    UNTUK i <- 0 SAMPAI jumlahLomba - 1 LAKUKAN
        JIKA lomba[i].id = id MAKA
            KEMBALIKAN i
        AKHIR JIKA
    AKHIR UNTUK
    KEMBALIKAN -1
AKHIR FUNGSI

FUNGSI cariIndexPeserta(id : integer) -> integer
DEKLARASIKAN:
    i : integer
ALGORITMA
    UNTUK i <- 0 SAMPAI jumlahPeserta - 1 LAKUKAN
        JIKA peserta[i].id = id MAKA
            KEMBALIKAN i
        AKHIR JIKA
    AKHIR UNTUK
    KEMBALIKAN -1
AKHIR FUNGSI
```

## Data Lomba

```text
PROSEDUR tambahLomba()
ALGORITMA
    JIKA jumlahLomba >= 100 MAKA
        TAMPILKAN "Kapasitas data lomba penuh"
    SELAIN ITU
        lomba[jumlahLomba].id <- jumlahLomba + 1
        BACA lomba[jumlahLomba].nama
        BACA lomba[jumlahLomba].tanggal
        jumlahLomba <- jumlahLomba + 1
        TAMPILKAN "Lomba berhasil ditambahkan"
    AKHIR JIKA
AKHIR PROSEDUR

PROSEDUR tampilLomba()
DEKLARASIKAN:
    i : integer
ALGORITMA
    JIKA jumlahLomba = 0 MAKA
        TAMPILKAN "Belum ada data lomba"
    SELAIN ITU
        UNTUK i <- 0 SAMPAI jumlahLomba - 1 LAKUKAN
            TAMPILKAN lomba[i].id, lomba[i].nama, lomba[i].tanggal
        AKHIR UNTUK
    AKHIR JIKA
AKHIR PROSEDUR
```

## Data Peserta

```text
PROSEDUR tambahPeserta()
DEKLARASIKAN:
    idLomba, i : integer
    nimBaru : string[20]
ALGORITMA
    JIKA jumlahLomba = 0 MAKA
        TAMPILKAN "Data lomba masih kosong"
        KELUAR PROSEDUR
    AKHIR JIKA
    JIKA jumlahPeserta >= 100 MAKA
        TAMPILKAN "Kapasitas data peserta penuh"
        KELUAR PROSEDUR
    AKHIR JIKA
    tampilLomba()
    idLomba <- bacaInt()
    JIKA cariIndexLomba(idLomba) = -1 MAKA
        TAMPILKAN "ID lomba tidak ditemukan"
        KELUAR PROSEDUR
    AKHIR JIKA
    BACA peserta[jumlahPeserta].nama
    BACA nimBaru
    UNTUK i <- 0 SAMPAI jumlahPeserta - 1 LAKUKAN
        JIKA samaString(peserta[i].nim, nimBaru) = 1 MAKA
            TAMPILKAN "NIM sudah terdaftar"
            KELUAR PROSEDUR
        AKHIR JIKA
    AKHIR UNTUK
    salin nimBaru ke peserta[jumlahPeserta].nim per karakter
    peserta[jumlahPeserta].id <- jumlahPeserta + 1
    peserta[jumlahPeserta].idLomba <- idLomba
    peserta[jumlahPeserta].nilai <- 0
    peserta[jumlahPeserta].sudahDinilai <- 0
    jumlahPeserta <- jumlahPeserta + 1
    TAMPILKAN "Peserta berhasil ditambahkan"
AKHIR PROSEDUR

PROSEDUR tampilPeserta()
DEKLARASIKAN:
    i, idx : integer
ALGORITMA
    JIKA jumlahPeserta = 0 MAKA
        TAMPILKAN "Belum ada data peserta"
        KELUAR PROSEDUR
    AKHIR JIKA
    UNTUK i <- 0 SAMPAI jumlahPeserta - 1 LAKUKAN
        idx <- cariIndexLomba(peserta[i].idLomba)
        TAMPILKAN peserta[i].id, peserta[i].nama, peserta[i].nim, lomba[idx].nama
        JIKA peserta[i].sudahDinilai = 1 MAKA
            TAMPILKAN peserta[i].nilai
        SELAIN ITU
            TAMPILKAN "-"
        AKHIR JIKA
    AKHIR UNTUK
AKHIR PROSEDUR

PROSEDUR tambahNilai()
DEKLARASIKAN:
    id, idx : integer
    nilai : float
ALGORITMA
    JIKA jumlahPeserta = 0 MAKA
        TAMPILKAN "Data peserta masih kosong"
        KELUAR PROSEDUR
    AKHIR JIKA
    tampilPeserta()
    id <- bacaInt()
    idx <- cariIndexPeserta(id)
    JIKA idx = -1 MAKA
        TAMPILKAN "ID peserta tidak ditemukan"
        KELUAR PROSEDUR
    AKHIR JIKA
    nilai <- bacaFloat()
    JIKA nilai < 0 ATAU nilai > 100 MAKA
        TAMPILKAN "Nilai harus 0 sampai 100"
        KELUAR PROSEDUR
    AKHIR JIKA
    JIKA peserta[idx].sudahDinilai = 1 MAKA
        TAMPILKAN "Nilai lama akan diganti"
    AKHIR JIKA
    peserta[idx].nilai <- nilai
    peserta[idx].sudahDinilai <- 1
    TAMPILKAN "Nilai berhasil disimpan"
AKHIR PROSEDUR
```

## Ranking (Bubble Sort)

```text
PROSEDUR rankingPeserta()
DEKLARASIKAN:
    idLomba, i, j, jumlah, temp, peringkat : integer
    urut : array[0..99] of integer
ALGORITMA
    JIKA jumlahLomba = 0 MAKA
        TAMPILKAN "Data lomba masih kosong"
        KELUAR PROSEDUR
    AKHIR JIKA
    tampilLomba()
    idLomba <- bacaInt()
    JIKA cariIndexLomba(idLomba) = -1 MAKA
        TAMPILKAN "ID lomba tidak ditemukan"
        KELUAR PROSEDUR
    AKHIR JIKA
    jumlah <- 0
    UNTUK i <- 0 SAMPAI jumlahPeserta - 1 LAKUKAN
        JIKA peserta[i].idLomba = idLomba DAN peserta[i].sudahDinilai = 1 MAKA
            urut[jumlah] <- i
            jumlah <- jumlah + 1
        AKHIR JIKA
    AKHIR UNTUK
    JIKA jumlah = 0 MAKA
        TAMPILKAN "Belum ada peserta yang dinilai"
        KELUAR PROSEDUR
    AKHIR JIKA
    UNTUK i <- 0 SAMPAI jumlah - 2 LAKUKAN
        UNTUK j <- 0 SAMPAI jumlah - i - 2 LAKUKAN
            JIKA peserta[urut[j]].nilai < peserta[urut[j+1]].nilai MAKA
                temp <- urut[j]
                urut[j] <- urut[j+1]
                urut[j+1] <- temp
            AKHIR JIKA
        AKHIR UNTUK
    AKHIR UNTUK
    peringkat <- 1
    UNTUK i <- 0 SAMPAI jumlah - 1 LAKUKAN
        JIKA i > 0 MAKA
            JIKA peserta[urut[i]].nilai != peserta[urut[i-1]].nilai MAKA
                peringkat <- i + 1
            AKHIR JIKA
        AKHIR JIKA
        TAMPILKAN peringkat, peserta[urut[i]].nama, peserta[urut[i]].nim, peserta[urut[i]].nilai
    AKHIR UNTUK
AKHIR PROSEDUR
```

## Pencarian Peserta (Linear Search)

```text
PROSEDUR cariPeserta()
DEKLARASIKAN:
    nim : string[20]
    i, idx : integer
ALGORITMA
    JIKA jumlahPeserta = 0 MAKA
        TAMPILKAN "Data peserta masih kosong"
        KELUAR PROSEDUR
    AKHIR JIKA
    BACA nim
    UNTUK i <- 0 SAMPAI jumlahPeserta - 1 LAKUKAN
        JIKA samaString(peserta[i].nim, nim) = 1 MAKA
            idx <- cariIndexLomba(peserta[i].idLomba)
            TAMPILKAN peserta[i].id, peserta[i].nama, peserta[i].nim, lomba[idx].nama
            JIKA peserta[i].sudahDinilai = 1 MAKA
                TAMPILKAN peserta[i].nilai
            SELAIN ITU
                TAMPILKAN "Belum dinilai"
            AKHIR JIKA
            KELUAR PROSEDUR
        AKHIR JIKA
    AKHIR UNTUK
    TAMPILKAN "Peserta tidak ditemukan"
AKHIR PROSEDUR
```

## Rekap Nilai

```text
PROSEDUR rekapNilai()
DEKLARASIKAN:
    i, j, jumlah, dinilai : integer
    total, tertinggi, terendah : float
ALGORITMA
    JIKA jumlahLomba = 0 MAKA
        TAMPILKAN "Data lomba masih kosong"
        KELUAR PROSEDUR
    AKHIR JIKA
    UNTUK i <- 0 SAMPAI jumlahLomba - 1 LAKUKAN
        jumlah <- 0
        dinilai <- 0
        total <- 0
        tertinggi <- 0
        terendah <- 100
        UNTUK j <- 0 SAMPAI jumlahPeserta - 1 LAKUKAN
            JIKA peserta[j].idLomba = lomba[i].id MAKA
                jumlah <- jumlah + 1
                JIKA peserta[j].sudahDinilai = 1 MAKA
                    dinilai <- dinilai + 1
                    total <- total + peserta[j].nilai
                    JIKA peserta[j].nilai > tertinggi MAKA
                        tertinggi <- peserta[j].nilai
                    AKHIR JIKA
                    JIKA peserta[j].nilai < terendah MAKA
                        terendah <- peserta[j].nilai
                    AKHIR JIKA
                AKHIR JIKA
            AKHIR JIKA
        AKHIR UNTUK
        TAMPILKAN lomba[i].nama, jumlah, dinilai
        JIKA dinilai > 0 MAKA
            TAMPILKAN total / dinilai, tertinggi, terendah
        SELAIN ITU
            TAMPILKAN "Belum ada nilai"
        AKHIR JIKA
    AKHIR UNTUK
AKHIR PROSEDUR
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

## Daftar fungsi yang saya gunakan 

1. Fungsi `bacaInt()` untuk Membaca input bilangan bulat dan memastikan input berupa angka
2. Fungsi `bacaFloat()` untuk membaca input bilangan desimal dan memastikan input berupa angka
3. Fungsi `samaString()` untuk membandingkan dua teks, digunakan untuk memeriksa 
4. Fungsi `cariIndexLomba` untuk mencari posisi data lomba berdasarkan ID Lomba
5. Fungsi `cariIndexPeserta` untuk mencari posisi data peserta berdasarkan ID Peserta 
6. Fungsi `tambahLomba()` untuk menambahkan data perlombaan
7. Fungsi `tampilLomba()` untuk menampilkan daftar perlombaan 
8. Fungsi `tambahPeserta()` untuk menambahkan peserta ke lomba yang dipilih dan memeriksa NIM agar tidak duplikat
9. Fungsi `tampilPeserta()` untuk menampilkan daftar peserta beserta lomba dan nilai 
10. Fungsi `tambahNilai()` untuk memasukkan atau memperbarui nilai peserta 
11. Fungsi `rankingPeserta()` untuk mengurutkan peserta berdasarkan nilai dari tertinggi ke terendah dan menampilkan peringkat 
12. Fungsi `cariPeserta()` untuk mencari dan menampilkan data peserta berdasarkan NIM
13. Fungsi `rekapNilai()` untuk menampilkan rekap peserta dan statistik nilai setiap lomba 
14. Fungsi `main()` untuk menampilakan menu utama dan menjalankan fungsi sesuai pilihan pengguna