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
bool validLayanan(int kodeLayanan);

int main(){
    int kodeLayanan;
    printf("Masukkan kode layanan (1-3): ");
    scanf("%d", &kodeLayanan);
    if (validLayanan(kodeLayanan)) {
        printf("Kode Layanan valid.\n");
    } else {
        printf("Input tidak valid.\n");
        printf("Kode layanan harus diisi 1, 2, atau 3.\n");
    }
}

bool validLayanan(int kodeLayanan) {
    return (kodeLayanan >= 1 && kodeLayanan <= 3);
}
