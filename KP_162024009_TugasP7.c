/*
Nama    : Fathur Ali Algifari
NRP     : 162024009
Program : Sistem Konversi Bilangan Komputer
Date    : 15-11-2025
 */

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

int pangkatBulat(int basis, int eksponen) {
    int hasil = 1;
    for (int i = 0; i < eksponen; i++) hasil *= basis;
    return hasil;
}

void bersihkanInput() {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF);
}

int cekBiner(const char *teks) {
    if (teks == NULL || teks[0] == '\0') return 0;
    for (int i = 0; teks[i] != '\0'; i++)
        if (teks[i] != '0' && teks[i] != '1') return 0;
    return 1;
}

int cekOktal(const char *teks) {
    if (teks == NULL || teks[0] == '\0') return 0;
    for (int i = 0; teks[i] != '\0'; i++)
        if (teks[i] < '0' || teks[i] > '7') return 0;
    return 1;
}

int cekHeksa(const char *teks) {
    if (teks == NULL || teks[0] == '\0') return 0;
    for (int i = 0; teks[i] != '\0'; i++) {
        char c = teks[i];
        if ((c >= '0' && c <= '9') ||
            (c >= 'A' && c <= 'F') ||
            (c >= 'a' && c <= 'f')) continue;
        return 0;
    }
    return 1;
}

int heksaCharKeNilai(char c) {
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'A' && c <= 'F') return c - 'A' + 10;
    if (c >= 'a' && c <= 'f') return c - 'a' + 10;
    return -1;
}

char nilaiKeHeksaChar(int v) {
    if (v < 10) return '0' + v;
    return 'A' + (v - 10);
}

int prosesBinerKeDesimal(const char *biner) {
    int panjang = (int)strlen(biner);
    int desimal = 0;
    printf("\nProses konversi biner ke desimal:\n");
    for (int i = 0; i < panjang; i++) {
        int bit = biner[i] - '0';
        int pangkat = panjang - i - 1;
        int bagian = bit * pangkatBulat(2, pangkat);
        printf("bit ke-%d (%d) * 2^%d = %d\n", i, bit, pangkat, bagian);
        desimal += bagian;
    }
    printf("Hasil desimal = %d\n", desimal);
    return desimal;
}

void prosesDesimalKeBiner(int nilai) {
    int nilaiSementara = nilai;
    int sisa[64], jumlahSisa = 0;
    printf("\nProses konversi desimal ke biner:\n");
    if (nilaiSementara == 0) { printf("Hasil biner: 0\n"); return; }
    printf("%d dibagi 2 berturut-turut:\n", nilai);
    while (nilaiSementara > 0) {
        int hasilBagi = nilaiSementara / 2;
        int sisaSekarang = nilaiSementara % 2;
        printf("%d / 2 = %d sisa %d\n", nilaiSementara, hasilBagi, sisaSekarang);
        sisa[jumlahSisa++] = sisaSekarang;
        nilaiSementara = hasilBagi;
    }
    printf("Sisa dibaca dari bawah ke atas: ");
    for (int i = jumlahSisa - 1; i >= 0; i--) printf("%d", sisa[i]);
    printf("\nHasil biner: ");
    for (int i = jumlahSisa - 1; i >= 0; i--) printf("%d", sisa[i]);
    printf("\n");
}

void prosesDesimalKeOktal(int nilai) {
    int nilaiSementara = nilai;
    int sisa[64], jumlahSisa = 0;
    printf("\nProses konversi desimal ke oktal:\n");
    if (nilaiSementara == 0) { printf("Hasil oktal: 0\n"); return; }
    printf("%d / 8 berturut-turut:\n", nilai);
    while (nilaiSementara > 0) {
        int hasilBagi = nilaiSementara / 8;
        int sisaSekarang = nilaiSementara % 8;
        printf("%d / 8 = %d sisa %d\n", nilaiSementara, hasilBagi, sisaSekarang);
        sisa[jumlahSisa++] = sisaSekarang;
        nilaiSementara = hasilBagi;
    }
    printf("Sisa dibaca dari bawah ke atas: ");
    for (int i = jumlahSisa - 1; i >= 0; i--) printf("%d", sisa[i]);
    printf("\nHasil oktal: ");
    for (int i = jumlahSisa - 1; i >= 0; i--) printf("%d", sisa[i]);
    printf("\n");
}

void prosesDesimalKeHeksa(int nilai) {
    int nilaiSementara = nilai;
    int sisa[64], jumlahSisa = 0;
    printf("\nProses konversi desimal ke heksa:\n");
    if (nilaiSementara == 0) { printf("Hasil heksa: 0\n"); return; }
    printf("%d / 16 berturut-turut:\n", nilai);
    while (nilaiSementara > 0) {
        int hasilBagi = nilaiSementara / 16;
        int sisaSekarang = nilaiSementara % 16;
        printf("%d / 16 = %d sisa %d\n", nilaiSementara, hasilBagi, sisaSekarang);
        sisa[jumlahSisa++] = sisaSekarang;
        nilaiSementara = hasilBagi;
    }
    printf("Sisa dibaca dari bawah ke atas: ");
    for (int i = jumlahSisa - 1; i >= 0; i--) printf("%c", nilaiKeHeksaChar(sisa[i]));
    printf("\nHasil heksa: ");
    for (int i = jumlahSisa - 1; i >= 0; i--) printf("%c", nilaiKeHeksaChar(sisa[i]));
    printf("\n");
}

int prosesOktalKeDesimal(const char *oktal) {
    int panjang = (int)strlen(oktal);
    int desimal = 0;
    printf("\nProses konversi oktal ke desimal:\n");
    for (int i = 0; i < panjang; i++) {
        int digit = oktal[i] - '0';
        int pangkat = panjang - i - 1;
        int bagian = digit * pangkatBulat(8, pangkat);
        printf("digit %d * 8^%d = %d\n", digit, pangkat, bagian);
        desimal += bagian;
    }
    printf("Hasil desimal = %d\n", desimal);
    return desimal;
}

int prosesHeksaKeDesimal(const char *heksa) {
    int panjang = (int)strlen(heksa);
    int desimal = 0;
    printf("\nProses konversi heksa ke desimal:\n");
    for (int i = 0; i < panjang; i++) {
        char c = heksa[i];
        int nilai = heksaCharKeNilai(c);
        int pangkat = panjang - i - 1;
        int bagian = nilai * pangkatBulat(16, pangkat);
        printf("%c (%d) * 16^%d = %d\n", c, nilai, pangkat, bagian);
        desimal += bagian;
    }
    printf("Hasil desimal = %d\n", desimal);
    return desimal;
}

int main() {
    int pilih;
    char teksInput[200];
    char ulangi = 'y';

    while (ulangi == 'y' || ulangi == 'Y') {
        printf("\n==========================================\n");
        printf("         PROGRAM KONVERSI BILANGAN        \n");
        printf("==========================================\n");
        printf(" 1.  Biner -> Desimal\n");
        printf(" 2.  Biner -> Oktal\n");
        printf(" 3.  Biner -> Heksadesimal\n");
        printf(" 4.  Desimal -> Biner\n");
        printf(" 5.  Desimal -> Oktal\n");
        printf(" 6.  Desimal -> Heksadesimal\n");
        printf(" 7.  Oktal -> Desimal\n");
        printf(" 8.  Oktal -> Biner\n");
        printf(" 9.  Oktal -> Heksadesimal\n");
        printf("10.  Heksadesimal -> Desimal\n");
        printf("11.  Heksadesimal -> Biner\n");
        printf("12.  Heksadesimal -> Oktal\n");
        printf("13.  Keluar\n");
        printf("==========================================\n");
        
        int pilihValid = 0;
        while (!pilihValid) {
            printf("Masukkan pilihan: ");
            if (scanf("%d", &pilih) != 1) {
                bersihkanInput();
                printf("Pilihan tidak valid! Silakan masukkan pilihan 1-12 atau 13 untuk keluar.\n\n");
                continue;
            }
            bersihkanInput();

            if (pilih == 13) {
                printf("Terima kasih! Program selesai.\n");
                return 0;  
            }

            if (pilih >= 1 && pilih <= 12) {
                pilihValid = 1; 
            } else {
                printf("Pilihan tidak valid! Silakan masukkan pilihan 1-12 atau 13 untuk keluar.\n\n");
            }
        }

        printf("Masukkan bilangan: ");
        scanf("%199s", teksInput);
        bersihkanInput();

        if (pilih == 1) {
            if (!cekBiner(teksInput)) { printf("Input biner salah!\n"); }
            else { prosesBinerKeDesimal(teksInput); }
        } else if (pilih == 2) {
            if (!cekBiner(teksInput)) { printf("Input biner salah!\n"); }
            else { int d = prosesBinerKeDesimal(teksInput); prosesDesimalKeOktal(d); }
        } else if (pilih == 3) {
            if (!cekBiner(teksInput)) { printf("Input biner salah!\n"); }
            else { int d = prosesBinerKeDesimal(teksInput); prosesDesimalKeHeksa(d); }
        } else if (pilih == 4) {
            int d = atoi(teksInput);
            prosesDesimalKeBiner(d);
        } else if (pilih == 5) {
            int d = atoi(teksInput);
            prosesDesimalKeOktal(d);
        } else if (pilih == 6) {
            int d = atoi(teksInput);
            prosesDesimalKeHeksa(d);
        } else if (pilih == 7) {
            if (!cekOktal(teksInput)) { printf("Input oktal salah!\n"); }
            else { prosesOktalKeDesimal(teksInput); }
        } else if (pilih == 8) {
            if (!cekOktal(teksInput)) { printf("Input oktal salah!\n"); }
            else { int d = prosesOktalKeDesimal(teksInput); prosesDesimalKeBiner(d); }
        } else if (pilih == 9) {
            if (!cekOktal(teksInput)) { printf("Input oktal salah!\n"); }
            else { int d = prosesOktalKeDesimal(teksInput); prosesDesimalKeHeksa(d); }
        } else if (pilih == 10) {
            if (!cekHeksa(teksInput)) { printf("Input heksa salah!\n"); }
            else { prosesHeksaKeDesimal(teksInput); }
        } else if (pilih == 11) {
            if (!cekHeksa(teksInput)) { printf("Input heksa salah!\n"); }
            else { int d = prosesHeksaKeDesimal(teksInput); prosesDesimalKeBiner(d); }
        } else if (pilih == 12) {
            if (!cekHeksa(teksInput)) { printf("Input heksa salah!\n"); }
            else { int d = prosesHeksaKeDesimal(teksInput); prosesDesimalKeOktal(d); }
        }

        printf("\nUlang lagi? (y/n): ");
        scanf(" %c", &ulangi);
        bersihkanInput();
    }

    return 0; 
}