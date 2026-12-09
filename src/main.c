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

int bacaInt() {
    int x; 
    while (scanf("%d", &x) != 1) {
        while (getchar() != '\n');
        printf("Input harus berupa angka, coba lagi: ");
    }
    return x;
}

float bacaFloat() {
    float x;
    while (scanf("%f", &x) != 1) {
        while (getchar() != '\n');
        printf("Input harus berupa angka, coba lagi: ");
    }
    return x;
}

int samaString(char a[], char b[]) {
    int i = 0;
    while (a[i] != '\0' && b[i] != '\0') {
        if (a[i] != b[i]) {
            return 0;
        }
        i++;
    }
    return a[i] == b[i];
}

int cariIndexLomba(int id) {
    int i;
    for (i = 0; i < jumlahLomba; i++) {
        if (lomba[i].id == id) {
            return i;
        }
    }
    return -1;
}

int cariIndexPeserta(int id) {
    int i;
    for (i = 0; i < jumlahPeserta; i++) {
        if (peserta[i].id == id) { 
            return i;
        }
    }
    return -1;
}

void tambahLomba() {
    if (jumlahLomba >= 100) {
        printf("\nKapasitas data lomba sudah penuh!\n");
        return;
    }

    printf("\n=== TAMBAH PERLOMBAAN ===\n");
    lomba[jumlahLomba].id = jumlahLomba + 1;

    printf("Nama lomba           : ");
    scanf(" %49[^\n]", lomba[jumlahLomba].nama);
    printf("Tanggal (dd-mm-yyyy) : ");
    scanf(" %19[^\n]", lomba[jumlahLomba].tanggal);

    jumlahLomba++;
    printf("Lomba berhasil ditambahkan!\n");
}

void tampilLomba() {
    int i;

    printf("\n=== DAFTAR PERLOMBAAN ===\n");
    if (jumlahLomba == 0) {
        printf("Belum ada data lomba.\n");
        return;
    }

    printf("%-5s %-30s %-15s\n", "ID", "Nama Lomba", "Tanggal");
    printf("---------------------------------------------------\n");
    for (i = 0; i < jumlahLomba; i++) {
        printf("%-5d %-30s %-15s\n", lomba[i].id, lomba[i].nama, lomba[i].tanggal);
    }
}

void tambahPeserta() {
    int idLomba, i;
    char nimBaru[20];

    if (jumlahLomba == 0) {
        printf("\nData lomba masih kosong. Tambahkan lomba terlebih dahulu!\n");
        return;
    }
    if (jumlahPeserta >= 100) {
        printf("\nKapasitas data peserta sudah penuh!\n");
        return;
    }

    tampilLomba();

    printf("\n=== TAMBAH PESERTA ===\n");
    printf("Masukkan ID lomba yang diikuti: ");
    idLomba = bacaInt();

    if (cariIndexLomba(idLomba) == -1) {
        printf("ID lomba tidak ditemukan!\n");
        return;
    }

    printf("Nama peserta : ");
    scanf(" %49[^\n]", peserta[jumlahPeserta].nama);
    printf("NIM          : ");
    scanf(" %19[^\n]", nimBaru);

    for (i = 0; i < jumlahPeserta; i++) {
        if (samaString(peserta[i].nim, nimBaru) == 1) {
            printf("NIM sudah terdaftar, peserta tidak ditambahkan!\n");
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

void tampilPeserta() {
    int i, idx;

    printf("\n=== DAFTAR PESERTA ===\n");
    if (jumlahPeserta == 0) {
        printf("Belum ada data peserta.\n");
        return;
    }

    printf("%-5s %-22s %-10s %-22s %-8s\n", "ID", "Nama", "NIM", "Lomba", "Nilai");
    printf("------------------------------------------------------------------------\n");
    for (i = 0; i < jumlahPeserta; i++) {
        idx = cariIndexLomba(peserta[i].idLomba);
        printf("%-5d %-22s %-10s %-22s ", peserta[i].id, peserta[i].nama,
               peserta[i].nim, lomba[idx].nama);

        if (peserta[i].sudahDinilai == 1) {
            printf("%-8.2f\n", peserta[i].nilai);
        } else {
            printf("%-8s\n", "-");
        }
    }
}

void tambahNilai() {
    int id, idx;
    float nilai;

    if (jumlahPeserta == 0) {
        printf("\nData peserta masih kosong. Tambahkan peserta terlebih dahulu!\n");
        return;
    }

    tampilPeserta();

    printf("\n=== TAMBAH NILAI ===\n");
    printf("Masukkan ID peserta: ");
    id = bacaInt();

    idx = cariIndexPeserta(id);
    if (idx == -1) {
        printf("ID peserta tidak ditemukan!\n");
        return;
    }

    printf("Masukkan nilai (0-100): ");
    nilai = bacaFloat();

    if (nilai < 0 || nilai > 100) {
        printf("Nilai harus berada di antara 0 sampai 100!\n");
        return;
    }

    if (peserta[idx].sudahDinilai == 1) {
        printf("(Nilai lama %.2f akan diganti)\n", peserta[idx].nilai);
    }

    peserta[idx].nilai = nilai;
    peserta[idx].sudahDinilai = 1;
    printf("Nilai untuk %s berhasil disimpan!\n", peserta[idx].nama);
}

void rankingPeserta() {
    int idLomba, i, j, jumlah = 0, temp, peringkat;
    int urut[100];

    if (jumlahLomba == 0) {
        printf("\nData lomba masih kosong.\n");
        return;
    }

    tampilLomba();

    printf("\n=== RANKING PESERTA ===\n");
    printf("Masukkan ID lomba: ");
    idLomba = bacaInt();

    if (cariIndexLomba(idLomba) == -1) {
        printf("ID lomba tidak ditemukan!\n");
        return;
    }

    for (i = 0; i < jumlahPeserta; i++) {
        if (peserta[i].idLomba == idLomba && peserta[i].sudahDinilai == 1) {
            urut[jumlah] = i;
            jumlah++;
        }
    }

    if (jumlah == 0) {
        printf("Belum ada peserta yang dinilai pada lomba ini.\n");
        return;
    }

    for (i = 0; i < jumlah - 1; i++) {
        for (j = 0; j < jumlah - i - 1; j++) {
            if (peserta[urut[j]].nilai < peserta[urut[j + 1]].nilai) {
                temp = urut[j];
                urut[j] = urut[j + 1];
                urut[j + 1] = temp;
            }
        }
    }

    printf("\nRanking lomba: %s\n", lomba[cariIndexLomba(idLomba)].nama);
    printf("%-10s %-22s %-10s %-8s\n", "Peringkat", "Nama", "NIM", "Nilai");
    printf("-----------------------------------------------------\n");
    peringkat = 1;
    for (i = 0; i < jumlah; i++) {
        if (i > 0 && peserta[urut[i]].nilai != peserta[urut[i - 1]].nilai) {
            peringkat = i + 1;
        }
        printf("%-10d %-22s %-10s %-8.2f\n", peringkat, peserta[urut[i]].nama,
               peserta[urut[i]].nim, peserta[urut[i]].nilai);
    }
}

void cariPeserta() {
    char nim[20];
    int i, idx;

    if (jumlahPeserta == 0) {
        printf("\nData peserta masih kosong.\n");
        return;
    }

    printf("\n=== CARI PESERTA BERDASARKAN NIM ===\n");
    printf("Masukkan NIM: ");
    scanf(" %19[^\n]", nim);

    for (i = 0; i < jumlahPeserta; i++) {
        if (samaString(peserta[i].nim, nim) == 1) {
            idx = cariIndexLomba(peserta[i].idLomba);
            printf("\nPeserta ditemukan!\n");
            printf("ID    : %d\n", peserta[i].id);
            printf("Nama  : %s\n", peserta[i].nama);
            printf("NIM   : %s\n", peserta[i].nim);
            printf("Lomba : %s\n", lomba[idx].nama);
            if (peserta[i].sudahDinilai == 1) {
                printf("Nilai : %.2f\n", peserta[i].nilai);
            } else {
                printf("Nilai : belum dinilai\n");
            }
            return;
        }
    }
    printf("Peserta dengan NIM %s tidak ditemukan.\n", nim);
}

void rekapNilai() {
    int i, j, jumlah, dinilai;
    float total, tertinggi, terendah;

    if (jumlahLomba == 0) {
        printf("\nData lomba masih kosong.\n");
        return;
    }

    printf("\n=== REKAP NILAI PER LOMBA ===\n");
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
                    total = total + peserta[j].nilai;
                    if (peserta[j].nilai > tertinggi) {
                        tertinggi = peserta[j].nilai;
                    }
                    if (peserta[j].nilai < terendah) {
                        terendah = peserta[j].nilai;
                    }
                }
            }
        }

        printf("\nLomba           : %s\n", lomba[i].nama);
        printf("Jumlah peserta  : %d\n", jumlah);
        printf("Sudah dinilai   : %d\n", dinilai);
        if (dinilai > 0) {
            printf("Rata-rata nilai : %.2f\n", total / dinilai);
            printf("Nilai tertinggi : %.2f\n", tertinggi);
            printf("Nilai terendah  : %.2f\n", terendah);
        } else {
            printf("Belum ada nilai.\n");
        }
    }
}

int main() {
    int pilihan;

    do {
        printf("\n==============================================\n");
        printf("   SISTEM MANAJEMEN PERLOMBAAN MAHASISWA\n");
        printf("==============================================\n");
        printf("1. Tambahkan Perlombaan\n");
        printf("2. Tampilkan Perlombaan\n");
        printf("3. Tambahkan Peserta\n");
        printf("4. Tampilkan Peserta\n");
        printf("5. Tambahkan Nilai\n");
        printf("6. Ranking Peserta\n");
        printf("7. Cari Peserta (NIM)\n");
        printf("8. Rekap Nilai\n");
        printf("9. Keluar\n");
        printf("Pilih menu: ");

        if (scanf("%d", &pilihan) != 1) {
            pilihan = 0;
            while (getchar() != '\n');
        }

        switch (pilihan) {
            case 1: tambahLomba(); break;
            case 2: tampilLomba(); break;
            case 3: tambahPeserta(); break;
            case 4: tampilPeserta(); break;
            case 5: tambahNilai(); break;
            case 6: rankingPeserta(); break;
            case 7: cariPeserta(); break;
            case 8: rekapNilai(); break;
            case 9: printf("\nTerima Kasih, telah menggunakan program ini >_<.\n"); break;
            default: printf("\nPilihan tidak valid, coba lagi!\n");
        }
    } while (pilihan != 9);

    return 0;
}