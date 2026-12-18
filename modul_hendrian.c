#include <stdio.h>
#include <math.h>
#include <stdbool.h>
#include <string.h>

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
    int kodeMetodePembayaran; // 1: Tunai, 2: QRIS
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
bool validNomor(const char noTlpn[]);
bool validPembayaran(int kodePembayaran);
int getTarifLayanan(int kodeLayanan);
float biayaAwal(float berat, int tarif);
float biayaAkhir(float berat, float biayaAwal);
int jumlahTransaksi(int n);
float hitungTotalBerat(Transaksi T[], int n);
void inputDataPelanggan(char nama[], char noTlpn[], int *kodeLayanan, float *berat, int *kodeMetodePembayaran);
void tambahTransaksi(Transaksi T[], int *n);
void editTransaksi(Transaksi T[], int n);

int main(){
    int pilihan;

    do {
        printf("======================================================================================================================\n");
        printf("////////////////////////////////////////////////////ESN'S LAUNDRY/////////////////////////////////////////////////////\n");
        printf("======================================================================================================================\n");
        printf("1. Tambah Transaksi\n");
        printf("2. Edit Transaksi\n");
        printf("3. Hitung Biaya\n");
        printf("4. Keluar\n");
        printf("Pilih menu [1-4]: ");
        scanf("%d", &pilihan);

        if (pilihan == 1) {
            tambahTransaksi(data, &N);
        } else if (pilihan == 2) {
            editTransaksi(data, N);
        } else if (pilihan == 3) {
            float totalBerat = hitungTotalBerat(data, N);
            int totalTransaksi = jumlahTransaksi(N);
            printf("Total Berat Cucian: %.2f kg\n", totalBerat);
            printf("Jumlah Transaksi: %d\n", totalTransaksi);
        } else if (pilihan == 4) {
            printf("***********************************TERIMA KASIH TELAH MENGGUNAKAN ESN'S LAUNDRY APP***********************************\n");
        } else {
            printf("Pilihan menu tidak valid!\n");
        }

    } while (pilihan != 4);

    return 0;
}

bool validNama(const char nama[]){
    int i = 0;
    bool adaKarakter = false;

    while (nama[i] != '\0' && !adaKarakter) {
        if (nama[i] != ' ' && nama[i] != '\t' && nama[i] != '\n') {
            adaKarakter = true;
        }
        i++;
    }
    return adaKarakter;
}

bool validLayanan(int kodeLayanan){
    return (kodeLayanan >= 1 && kodeLayanan <= 3);
}

bool validBerat(float berat) {
    return (berat > 0);
}

bool validNomor(const char noTlpn[]) {
    int len = (int)strlen(noTlpn);
    return (len >= 11 && len <= 13);
}

bool validPembayaran(int kodePembayaran) {
    return (kodePembayaran == 1 || kodePembayaran == 2);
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

float biayaAwal(float berat, int tarif) {
    return (float)(berat * tarif);
}

float biayaAkhir(float berat, float biayaAwal) {
    if (berat > 5) {
        return (float)(biayaAwal * 0.9); // Diskon 10%
    } else {
        return biayaAwal;
    }
}

int jumlahTransaksi(int n) {
    return n;
}

float hitungTotalBerat(Transaksi T[], int n){
    float totalBerat = 0.0;
    for (int i = 0; i < n; i++){
        totalBerat += T[i].berat;
    }
    return totalBerat;
}

void inputDataPelanggan(char nama[], char noTlpn[], int *kodeLayanan, float *berat, int *kodeMetodePembayaran) {
    do {
        printf("NAMA PELANGGAN: ");
        scanf(" %s", nama);
        if (!validNama(nama)){
            printf(" *nama tidak boleh kosong.\n");
        }
    } while (!validNama(nama));
    
    do {
        printf("NOMOR TELEPON PELANGGAN: ");
        scanf(" %s", noTlpn);
        if (!validNomor(noTlpn)){
            printf(" *nomor telepon harus terdiri dari 11-13 digit\n");
        }
    } while (!validNomor(noTlpn));

    do {
        printf("[ PILIHAN JENIS LAYANAN ]\n");
        printf("[ (1) Cuci Kering       ]\n");
        printf("[ (2) Cuci Setrika      ]\n");
        printf("[ (3) Express           ]\n");
        printf("PILIH JENIS LAYANAN (1-3) = ");
        scanf("%d", kodeLayanan);
        if (!validLayanan(*kodeLayanan)){
            printf(" *jenis layanan harus diisi 1, 2, atau 3.\n");
        }
    } while (!validLayanan(*kodeLayanan));

    do {
        printf("BERAT CUCIAN (kg): ");
        scanf("%f", berat);
        if (!validBerat(*berat)){
            printf(" *berat cucian harus lebih dari 0 kg.\n");
        }
    } while (!validBerat(*berat));

    do {
        printf("[ PILIHAN METODE PEMBAYARAN ]\n");
        printf("[ (1) Tunai               ]\n");
        printf("[ (2) QRIS                ]\n");
        printf("PILIH METODE PEMBAYARAN (1-2) = ");
        scanf("%d", kodeMetodePembayaran);
        if (!validPembayaran(*kodeMetodePembayaran)){
            printf(" *metode pembayaran harus diisi 1 atau 2.\n");
        }
    } while (!validPembayaran(*kodeMetodePembayaran));

}
void tambahTransaksi(Transaksi T[], int *n){
    if (*n >= MAX) {
        printf("Jumlah transaksi sudah mencapai batas maksimum.\n");
        return;
    }

    Transaksi newTransaksi;
    sprintf(newTransaksi.ID, "L%03d", *n + 1); // Generate ID
    inputDataPelanggan(newTransaksi.nama, newTransaksi.noTlpn, &newTransaksi.layanan, &newTransaksi.berat, &newTransaksi.kodeMetodePembayaran);

    int tarif = getTarifLayanan(newTransaksi.layanan);
    float biayaAwalCucian = biayaAwal(newTransaksi.berat, tarif);
    newTransaksi.biayaAkhir = biayaAkhir(newTransaksi.berat, biayaAwalCucian);
    strcpy(newTransaksi.status, "Belum Diproses");

    T[*n] = newTransaksi;
    (*n)++;

    printf("~~~~ TRANSAKSI BERHASIL DITAMBAHKAN ~~~~\n");
}

void editTransaksi(Transaksi T[], int n){
    if (n == 0) {
        printf("Tidak ada transaksi untuk diedit.\n");
        return;
    }

    char id[5];
    printf("ID PELANGGAN YANG INGIN DIEDIT = ");
    scanf(" %s", id);

    int index = -1;
    for (int i = 0; i < n; i++) {
        if (strcmp(T[i].ID, id) == 0) {
            index = i;
            break;
        }
    }

    if (index == -1) {
        printf("*ID pelanggan yang dimasukkan harus berawalan 'L' dan diikuti 3 digit angka\n");
        return;
    }
    int pilihanEdit;
    do {
        printf("[ PILIH DATA YANG INGIN DIEDIT ]\n");
        printf("[ (1) Nama Pelanggan          ]\n");
        printf("[ (2) Nomor Telepon Pelanggan ]\n");
        printf("[ (3) Jenis Layanan           ]\n");
        printf("[ (4) Berat Cucian            ]\n");
        printf("PILIH DATA YANG INGIN DIEDIT (1-4) = ");
        scanf("%d", &pilihanEdit);
    } while (pilihanEdit < 1 || pilihanEdit > 4);
    
}


