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

int main() {
    int pilihan;

    do {
        printf("\n==============================================\n");
        printf("   SISTEM MANAJEMEN PERLOMBAAN MAHASISWA\n");
        printf("==============================================\n");
        printf("1. Menambahkan Perlombaan\n");
        printf("2. Menampilkan Perlombaan\n");
        printf("3. Tambahkan Peserta\n");
        printf("4. Tampilkan Peserta\n");
        printf("5. Tambahkan Nilai\n");
        printf("6. Ranking Peserta\n");
        printf("7. Cari Peserta (NIM)\n");
        printf("8. Rekap Nilai\n");
        printf("9. Keluar\n");
        printf("Pilih menu: ");

        switch (pilihan) {
            case 1: tambahLomba(); break;
            case 2: tampilLomba(); break;
            case 3: tambahPeserta(); break;
            case 4: tampilPeserta(); break;
            case 5: tambahNilai(); break;
            case 6: rankingPeserta(); break;
            case 7: cariPeserta(); break;
            case 8: rekapNilai(); break;
            case 9: printf("\n Terimakasih program ini sudah berakhir\n");
            default: printf("\nPilihan tidak valid\n");
        }
    } 

    return 0;
}