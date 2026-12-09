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


## Kode Non Final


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

// Fungsi untuk mencari ID lomba
int cariIndexLomba(int id) {
    int i;

    for (i = 0; i < jumlahLomba; i++) {
        if (lomba[i].id == id) {
            return i;
        }
    }

    return -1;
}

// Fungsi untuk mencari ID peserta
int cariIndexPeserta(int id) {
    int i;

    for (i = 0; i < jumlahPeserta; i++) {
        if (peserta[i].id == id) {
            return i;
        }
    }

    return -1;
}

// Menambahkan data perlombaan
void tambahLomba() {
    if (jumlahLomba >= 100) {
        printf("Data lomba sudah penuh!\n");
        return;
    }

    lomba[jumlahLomba].id = jumlahLomba + 1;

    printf("\n=== TAMBAH LOMBA ===\n");

    printf("Nama lomba: ");
    scanf(" %49[^\n]", lomba[jumlahLomba].nama);

    printf("Tanggal lomba: ");
    scanf(" %19[^\n]", lomba[jumlahLomba].tanggal);

    jumlahLomba++;

    printf("Lomba berhasil ditambahkan!\n");
}

// Menampilkan daftar perlombaan
void tampilLomba() {
    int i;

    printf("\n=== DAFTAR LOMBA ===\n");

    if (jumlahLomba == 0) {
        printf("Belum ada data lomba.\n");
        return;
    }

    for (i = 0; i < jumlahLomba; i++) {
        printf("\nID      : %d\n", lomba[i].id);
        printf("Nama    : %s\n", lomba[i].nama);
        printf("Tanggal : %s\n", lomba[i].tanggal);
    }
}

// Menambahkan peserta
void tambahPeserta() {
    int idLomba;
    int i;
    char nimBaru[20];

    if (jumlahLomba == 0) {
        printf("Tambahkan lomba terlebih dahulu!\n");
        return;
    }

    if (jumlahPeserta >= 100) {
        printf("Data peserta sudah penuh!\n");
        return;
    }

    tampilLomba();

    printf("\n=== TAMBAH PESERTA ===\n");

    printf("ID lomba yang diikuti: ");
    scanf("%d", &idLomba);

    if (cariIndexLomba(idLomba) == -1) {
        printf("ID lomba tidak ditemukan!\n");
        return;
    }

    printf("Nama peserta: ");
    scanf(" %49[^\n]", peserta[jumlahPeserta].nama);

    printf("NIM peserta: ");
    scanf(" %19[^\n]", nimBaru);

    for (i = 0; i < jumlahPeserta; i++) {
        int j = 0;

        while (peserta[i].nim[j] == nimBaru[j] &&
               peserta[i].nim[j] != '\0') {
            j++;
        }

        if (peserta[i].nim[j] == '\0' &&
            nimBaru[j] == '\0') {
            printf("NIM sudah terdaftar!\n");
            return;
        }
    }

    i = 0;

    while (nimBaru[i] != '\0') {
        peserta[jumlahPeserta].nim[i] = nimBaru[i];
        i++;
    }

    peserta[jumlahPeserta].nim[i] = '\0';

    peserta[jumlahPeserta].id = jumlahPeserta + 1;
    peserta[jumlahPeserta].idLomba = idLomba;
    peserta[jumlahPeserta].nilai = 0;
    peserta[jumlahPeserta].sudahDinilai = 0;

    jumlahPeserta++;

    printf("Peserta berhasil ditambahkan!\n");
}

// Menampilkan daftar peserta
void tampilPeserta() {
    int i;
    int idx;

    printf("\n=== DAFTAR PESERTA ===\n");

    if (jumlahPeserta == 0) {
        printf("Belum ada peserta.\n");
        return;
    }

    for (i = 0; i < jumlahPeserta; i++) {
        idx = cariIndexLomba(peserta[i].idLomba);

        printf("\nID Peserta : %d\n", peserta[i].id);
        printf("Nama       : %s\n", peserta[i].nama);
        printf("NIM        : %s\n", peserta[i].nim);

        if (idx != -1) {
            printf("Lomba      : %s\n", lomba[idx].nama);
        }

        if (peserta[i].sudahDinilai == 1) {
            printf("Nilai      : %.2f\n", peserta[i].nilai);
        } else {
            printf("Nilai      : Belum dinilai\n");
        }
    }
}

// Menambahkan nilai peserta
void tambahNilai() {
    int id;
    int idx;
    float nilai;

    if (jumlahPeserta == 0) {
        printf("Belum ada peserta.\n");
        return;
    }

    tampilPeserta();

    printf("\nID peserta yang akan dinilai: ");
    scanf("%d", &id);

    idx = cariIndexPeserta(id);

    if (idx == -1) {
        printf("ID peserta tidak ditemukan!\n");
        return;
    }

    printf("Masukkan nilai (0-100): ");
    scanf("%f", &nilai);

    if (nilai < 0 || nilai > 100) {
        printf("Nilai tidak valid!\n");
        return;
    }

    peserta[idx].nilai = nilai;
    peserta[idx].sudahDinilai = 1;

    printf("Nilai berhasil disimpan!\n");
}

// Menampilkan ranking peserta
void rankingPeserta() {
    int idLomba;
    int urut[100];
    int jumlah = 0;
    int i, j, temp;

    if (jumlahLomba == 0) {
        printf("Belum ada lomba.\n");
        return;
    }

    tampilLomba();

    printf("\nMasukkan ID lomba: ");
    scanf("%d", &idLomba);

    if (cariIndexLomba(idLomba) == -1) {
        printf("Lomba tidak ditemukan!\n");
        return;
    }

    for (i = 0; i < jumlahPeserta; i++) {
        if (peserta[i].idLomba == idLomba &&
            peserta[i].sudahDinilai == 1) {
            urut[jumlah] = i;
            jumlah++;
        }
    }

    if (jumlah == 0) {
        printf("Belum ada peserta yang dinilai.\n");
        return;
    }

    // Mengurutkan nilai dari terbesar
    for (i = 0; i < jumlah - 1; i++) {
        for (j = 0; j < jumlah - i - 1; j++) {
            if (peserta[urut[j]].nilai <
                peserta[urut[j + 1]].nilai) {

                temp = urut[j];
                urut[j] = urut[j + 1];
                urut[j + 1] = temp;
            }
        }
    }

    printf("\n=== RANKING PESERTA ===\n");

    for (i = 0; i < jumlah; i++) {
        printf("\nPeringkat : %d\n", i + 1);
        printf("Nama      : %s\n", peserta[urut[i]].nama);
        printf("NIM       : %s\n", peserta[urut[i]].nim);
        printf("Nilai     : %.2f\n", peserta[urut[i]].nilai);
    }
}

// Mencari peserta berdasarkan NIM
void cariPeserta() {
    char nim[20];
    int i;
    int idx;

    printf("\nMasukkan NIM peserta: ");
    scanf(" %19[^\n]", nim);

    for (i = 0; i < jumlahPeserta; i++) {
        int j = 0;

        while (peserta[i].nim[j] == nim[j] &&
               peserta[i].nim[j] != '\0') {
            j++;
        }

        if (peserta[i].nim[j] == '\0' &&
            nim[j] == '\0') {

            idx = cariIndexLomba(peserta[i].idLomba);

            printf("\nPeserta ditemukan!\n");
            printf("ID    : %d\n", peserta[i].id);
            printf("Nama  : %s\n", peserta[i].nama);
            printf("NIM   : %s\n", peserta[i].nim);

            if (idx != -1) {
                printf("Lomba : %s\n", lomba[idx].nama);
            }

            if (peserta[i].sudahDinilai == 1) {
                printf("Nilai : %.2f\n", peserta[i].nilai);
            } else {
                printf("Nilai : Belum dinilai\n");
            }

            return;
        }
    }

    printf("Peserta tidak ditemukan!\n");
}

// Rekap nilai setiap perlombaan
void rekapNilai() {
    int i, j;
    int jumlah;
    int dinilai;

    float total;
    float tertinggi;
    float terendah;

    if (jumlahLomba == 0) {
        printf("Belum ada lomba.\n");
        return;
    }

    printf("\n=== REKAP NILAI ===\n");

    for (i = 0; i < jumlahLomba; i++) {
        jumlah = 0;
        dinilai = 0;
        total = 0;
        tertinggi = 0;
        terendah = 100;

        for (j = 0; j < jumlahPeserta; j++) {
            if (peserta[j].idLomba == lomba[i].id) {
                jumlah++;

                if (peserta[j].sudahDinilai == 1) {
                    dinilai++;

                    total += peserta[j].nilai;

                    if (peserta[j].nilai > tertinggi) {
                        tertinggi = peserta[j].nilai;
                    }

                    if (peserta[j].nilai < terendah) {
                        terendah = peserta[j].nilai;
                    }
                }
            }
        }

        printf("\nLomba          : %s\n", lomba[i].nama);
        printf("Jumlah peserta : %d\n", jumlah);
        printf("Sudah dinilai  : %d\n", dinilai);

        if (dinilai > 0) {
            printf("Rata-rata      : %.2f\n", total / dinilai);
            printf("Nilai tertinggi: %.2f\n", tertinggi);
            printf("Nilai terendah : %.2f\n", terendah);
        } else {
            printf("Belum ada nilai.\n");
        }
    }
}

// Menu utama program
int main() {
    int pilihan;

    do {
        printf("\n====================================\n");
        printf(" SISTEM MANAJEMEN PERLOMBAAN MAHASISWA\n");
        printf("====================================\n");
        printf("1. Tambah Perlombaan\n");
        printf("2. Tampilkan Perlombaan\n");
        printf("3. Tambah Peserta\n");
        printf("4. Tampilkan Peserta\n");
        printf("5. Tambah Nilai\n");
        printf("6. Ranking Peserta\n");
        printf("7. Cari Peserta berdasarkan NIM\n");
        printf("8. Rekap Nilai\n");
        printf("9. Keluar\n");
        printf("Pilih menu: ");

        scanf("%d", &pilihan);

        switch (pilihan) {
            case 1:
                tambahLomba();
                break;

            case 2:
                tampilLomba();
                break;

            case 3:
                tambahPeserta();
                break;

            case 4:
                tampilPeserta();
                break;

            case 5:
                tambahNilai();
                break;

            case 6:
                rankingPeserta();
                break;

            case 7:
                cariPeserta();
                break;

            case 8:
                rekapNilai();
                break;

            case 9:
                printf("Terima kasih, SEMANGAT SELALU\n");
                break;

            default:
                printf("Pilihan tidak valid!\n");
        }

    } while (pilihan != 9);

    return 0;
}