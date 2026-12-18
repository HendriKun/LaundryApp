#include <stdio.h>
#include <math.h>
#include <stdbool.h>

/* =========================================================================
   KAMUS GLOBAL
   ========================================================================= */
#define MAX 999

typedef struct {
    char ID[5];         // Maks. 4 karakter + '\0' (contoh: L001)
    char nama[100];     // Maks. 100 karakter
    char noTlpn[14];    // 11 - 13 digit + '\0'
    int layanan;        // 1: Cuci Kering, 2: Cuci Setrika, 3: Express
    float berat;        // > 0 kg
    int biayaAkhir;     // Biaya bersih setelah diskon (jika berat > 5 kg)
    char status[16];    // "Belum Diproses", "Sedang Diproses", "Selesai"
} Transaksi;

Transaksi data[MAX];
int N = 0;                  // Jumlah transaksi aktif yang tersimpan
int tanggal[3];             // [0]: hari, [1]: bulan, [2]: tahun
char namaFileRekap[50];
int pilihan;

//Deklarasi Modular
bool validNama(const char nama[]);
bool validLayanan(int kodeLayanan);
bool validBerat(float berat);
int getTarifLayanan(int kodeLayanan);
int biayaAwal(float berat, int tarif);
int biayaAkhir(float berat, int biayaAwal);

int main(){
    float cucian;
    int kodeLayanan;
    //panggil modul biayaAwal
    printf("Masukkan berat cucian (kg): ");
    scanf("%f", &cucian);
    printf("Masukkan kode layanan (1-3): ");
    scanf("%d", &kodeLayanan);
    if (validLayanan(kodeLayanan) && validBerat(cucian)) {
        int tarif = getTarifLayanan(kodeLayanan);
        int biayaAwalCucian = biayaAwal(cucian, tarif);
        int biayaAkhirCucian = biayaAkhir(cucian, biayaAwalCucian);
        printf("Biaya awal: %d\n", biayaAwalCucian);
        printf("Biaya akhir: %d\n", biayaAkhirCucian);
    } else {
        printf("Input tidak valid.\n");
    }
}

bool validLayanan(int kodeLayanan) {
    return (kodeLayanan >= 1 && kodeLayanan <= 3);
}

bool validBerat(float berat) {
    return (berat > 0.0f);
}

int getTarifLayanan(int kodeLayanan) {
    switch (kodeLayanan) {
        case 1:
            return 5000;  // Cuci Kering
        case 2:
            return 7000;  // Cuci Setrika
        case 3:
            return 10000; // Express
        default:
            return 0;
    }
}

int biayaAwal(float berat, int tarif) {
    return (int)(berat * tarif);
}

int biayaAkhir(float berat, int biayaAwal) {
    if (berat > 5) {
        return (int)(biayaAwal * 0.9); // Diskon 10%
    } else {
        return biayaAwal;
    }
}
