#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <conio.h>
#include <windows.h>

struct Barang {
    int kelompok;
    char nama[50];
    char deskripsi[100];
    long harga;
};

struct Barang data[500];
int jumlah = 0;
int posisi = 0;

char namaKelompok[5][20] = {"Semen", "Cat", "Keramik", "Sanitasi", "Elektronik"};

void bersihkanBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void muatFile() {
    FILE *fp = fopen("data.txt", "r");
    if (fp == NULL) {
        return;
    }

    while (jumlah < 500 &&
           fscanf(fp, "%d|%49[^|]|%99[^|]|%ld\n",
                  &data[jumlah].kelompok,
                  data[jumlah].nama,
                  data[jumlah].deskripsi,
                  &data[jumlah].harga) == 4) {
        if (data[jumlah].kelompok >= 1 && data[jumlah].kelompok <= 5) {
            jumlah++;
        }
    }
    fclose(fp);
}

void simpanFile() {
    int i;
    FILE *fp = fopen("data.txt", "w");
    if (fp == NULL) {
        printf("Gagal membuka file untuk menyimpan!\n");
        return;
    }

    for (i = 0; i < jumlah; i++) {
        fprintf(fp, "%d|%s|%s|%ld\n",
                data[i].kelompok,
                data[i].nama,
                data[i].deskripsi,
                data[i].harga);
    }
    fclose(fp);
}

int pilihKelompok() {
    int i, kel;
    printf("\nDaftar Kelompok:\n");
    for (i = 0; i < 5; i++) {
        printf("%d. %s\n", i + 1, namaKelompok[i]);
    }

    do {
        printf("Pilih kelompok (1-5): ");
        if (scanf("%d", &kel) != 1) {
            kel = 0;
        }
        bersihkanBuffer();
        if (kel < 1 || kel > 5) {
            printf("Pilihan tidak valid, masukkan angka 1 sampai 5.\n");
        }
    } while (kel < 1 || kel > 5);

    return kel;
}

void tambahData() {
    struct Barang baru;

    printf("=== TAMBAH DATA ===\n");
    if (jumlah >= 500) {
        printf("Data sudah penuh!\n");
        return;
    }

    baru.kelompok = pilihKelompok();

    printf("Nama barang      : ");
    scanf(" %49[^\n]", baru.nama);
    bersihkanBuffer();
    while (strchr(baru.nama, '|') != NULL) {
        printf("Jangan pakai tanda '|'. Nama barang: ");
        scanf(" %49[^\n]", baru.nama);
        bersihkanBuffer();
    }

    printf("Deskripsi barang : ");
    scanf(" %99[^\n]", baru.deskripsi);
    bersihkanBuffer();
    while (strchr(baru.deskripsi, '|') != NULL) {
        printf("Jangan pakai tanda '|'. Deskripsi barang: ");
        scanf(" %99[^\n]", baru.deskripsi);
        bersihkanBuffer();
    }

    do {
        printf("Harga            : ");
        if (scanf("%ld", &baru.harga) != 1) {
            baru.harga = 0;
        }
        bersihkanBuffer();
        if (baru.harga <= 0) {
            printf("Harga harus berupa angka lebih dari 0.\n");
        }
    } while (baru.harga <= 0);

    data[jumlah] = baru;
    jumlah++;
    simpanFile();
    printf("Data berhasil ditambahkan!\n");
}

void ubahData() {
    int i, kel, pilih, idx, noUrut = 0, adaUbah = 0;
    int idxAsli[500];
    char jawab;
    long hargaBaru;

    printf("=== UBAH DATA ===\n");
    kel = pilihKelompok();

    printf("\nDaftar barang di kelompok %s:\n", namaKelompok[kel - 1]);
    for (i = 0; i < jumlah; i++) {
        if (data[i].kelompok == kel) {
            idxAsli[noUrut] = i;
            noUrut++;
            printf("%d. %s - Rp%ld\n", noUrut, data[i].nama, data[i].harga);
        }
    }

    if (noUrut == 0) {
        printf("Belum ada barang di kelompok ini.\n");
        return;
    }

    do {
        printf("Pilih nomor barang yang mau diubah (0 batal): ");
        if (scanf("%d", &pilih) != 1) {
            pilih = -1;
        }
        bersihkanBuffer();
        if (pilih < 0 || pilih > noUrut) {
            printf("Nomor tidak tersedia.\n");
        }
    } while (pilih < 0 || pilih > noUrut);

    if (pilih == 0) {
        printf("Ubah data dibatalkan.\n");
        return;
    }

    idx = idxAsli[pilih - 1];

    printf("\nNama saat ini        : %s\n", data[idx].nama);
    printf("Ubah nama? (y/n)     : ");
    scanf(" %c", &jawab);
    bersihkanBuffer();
    if (jawab == 'y' || jawab == 'Y') {
        printf("Nama baru            : ");
        scanf(" %49[^\n]", data[idx].nama);
        bersihkanBuffer();
        while (strchr(data[idx].nama, '|') != NULL) {
            printf("Jangan pakai tanda '|'. Nama baru: ");
            scanf(" %49[^\n]", data[idx].nama);
            bersihkanBuffer();
        }
        adaUbah = 1;
    }

    printf("\nDeskripsi saat ini   : %s\n", data[idx].deskripsi);
    printf("Ubah deskripsi? (y/n): ");
    scanf(" %c", &jawab);
    bersihkanBuffer();
    if (jawab == 'y' || jawab == 'Y') {
        printf("Deskripsi baru       : ");
        scanf(" %99[^\n]", data[idx].deskripsi);
        bersihkanBuffer();
        while (strchr(data[idx].deskripsi, '|') != NULL) {
            printf("Jangan pakai tanda '|'. Deskripsi baru: ");
            scanf(" %99[^\n]", data[idx].deskripsi);
            bersihkanBuffer();
        }
        adaUbah = 1;
    }

    printf("\nHarga saat ini       : Rp%ld\n", data[idx].harga);
    printf("Ubah harga? (y/n)    : ");
    scanf(" %c", &jawab);
    bersihkanBuffer();
        if (jawab == 'y' || jawab == 'Y') {
        do {
            printf("Harga baru           : ");
            if (scanf("%ld", &hargaBaru) != 1 || getchar() != '\n') {
                hargaBaru = 0;
                bersihkanBuffer();
            }
            if (hargaBaru <= 0) {
                printf("Harga harus berupa angka lebih dari 0.\n");
            }
        } while (hargaBaru <= 0);
        data[idx].harga = hargaBaru;
        adaUbah = 1;
    }

    if (adaUbah == 1) {
        simpanFile();
        printf("\nData berhasil diubah!\n");
    } else {
        printf("\nTidak ada data yang diubah.\n");
    }
}

void hapusData() {
    int i, kel, pilih, idx, noUrut = 0;
    int idxAsli[500];
    char yakin;

    printf("=== HAPUS DATA ===\n");
    kel = pilihKelompok();

    printf("\nDaftar barang di kelompok %s:\n", namaKelompok[kel - 1]);
    for (i = 0; i < jumlah; i++) {
        if (data[i].kelompok == kel) {
            idxAsli[noUrut] = i;
            noUrut++;
            printf("%d. %s - Rp%ld\n", noUrut, data[i].nama, data[i].harga);
        }
    }

    if (noUrut == 0) {
        printf("Belum ada barang di kelompok ini.\n");
        return;
    }

    do {
        printf("Pilih nomor barang yang mau dihapus (0 batal): ");
        if (scanf("%d", &pilih) != 1) {
            pilih = -1;
        }
        bersihkanBuffer();
        if (pilih < 0 || pilih > noUrut) {
            printf("Nomor tidak tersedia.\n");
        }
    } while (pilih < 0 || pilih > noUrut);

    if (pilih == 0) {
        printf("Hapus data dibatalkan.\n");
        return;
    }

    idx = idxAsli[pilih - 1];

    printf("Yakin mau hapus \"%s\"? (y/n): ", data[idx].nama);
    scanf(" %c", &yakin);
    bersihkanBuffer();

    if (yakin == 'y' || yakin == 'Y') {
        for (i = idx; i < jumlah - 1; i++) {
            data[i] = data[i + 1];
        }
        jumlah--;
        simpanFile();
        printf("Data berhasil dihapus!\n");
    } else {
        printf("Hapus data dibatalkan.\n");
    }
}

void tampilkanData() {
    int i, k, no;
    printf("=== DAFTAR BARANG TOKO BANGUNAN ===\n");

    for (k = 1; k <= 5; k++) {
        no = 0;
        printf("\n[%s]\n", namaKelompok[k - 1]);
        for (i = 0; i < jumlah; i++) {
            if (data[i].kelompok == k) {
                no++;
                printf("  %d. %s - Rp%ld\n", no, data[i].nama, data[i].harga);
                printf("     Deskripsi: %s\n", data[i].deskripsi);
            }
        }
        if (no == 0) {
            printf("  (Belum ada barang)\n");
        }
    }
}

void tampilMenu() {
    int i;
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    char menu[5][25] = {
        "(T)ambah Data",
        "(U)bah Data",
        "(H)apus Data",
        "Tampi(l)kan Data",
        "(K)eluar"
    };

    system("cls");
    printf("===== MENU TOKO BANGUNAN =====\n\n");

    for (i = 0; i < 5; i++) {
        if (i == posisi) {
            SetConsoleTextAttribute(hConsole, 240); // bg putih, teks hitam
            printf(" > %-18s ", menu[i]);
            SetConsoleTextAttribute(hConsole, 7);   // warna normal
            printf("\n");
        } else {
            printf("   %-18s \n", menu[i]);
        }
    }

    printf("\nGunakan panah atas/bawah + Enter, atau tekan huruf dalam kurung.\n");
}

int pilihMenu() {
    int tombol;

    while (1) {
        tampilMenu();
        tombol = _getch();

        if (tombol == 0 || tombol == 224) {
            tombol = _getch();
            if (tombol == 72) {         // panah atas
                posisi--;
                if (posisi < 0) posisi = 4;
            } else if (tombol == 80) {  // panah bawah
                posisi++;
                if (posisi > 4) posisi = 0;
            }
        } else if (tombol == 13) {      // enter
            return posisi;
        } else if (tombol == 't' || tombol == 'T') {
            posisi = 0;
            return 0;
        } else if (tombol == 'u' || tombol == 'U') {
            posisi = 1;
            return 1;
        } else if (tombol == 'h' || tombol == 'H') {
            posisi = 2;
            return 2;
        } else if (tombol == 'l' || tombol == 'L') {
            posisi = 3;
            return 3;
        } else if (tombol == 'k' || tombol == 'K') {
            posisi = 4;
            return 4;
        }
    }
}

int main() {
    int pilihan;
    muatFile();

    do {
        pilihan = pilihMenu();
        system("cls");

        switch (pilihan) {
            case 0:
                tambahData();
                break;
            case 1:
                ubahData();
                break;
            case 2:
                hapusData();
                break;
            case 3:
                tampilkanData();
                break;
            case 4:
                printf("Terima kasih sudah menggunakan program ini.\n");
                break;
        }

        if (pilihan != 4) {
            printf("\n");
            system("pause");
        }
    } while (pilihan != 4);

    return 0;
}
