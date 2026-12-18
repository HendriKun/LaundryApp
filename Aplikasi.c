#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>
#include <ctype.h>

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

// Modul Dasbor, Tanggal, & Manajemen File Utama 
void tampilkanDasboard();
void generateTanggal(int tanggal[]);
bool cariFile();
void generateFile();
void readFile(Transaksi T[]);
void simpanData(Transaksi T[], int n);

// Modul Pengatur Alur Menu 
void menuUtama();
void tambahTransaksi();
void editTransaksi();
void updateStatus();
void sortLayanan();
void sortStatus();
void rekapTransaksi();
void exitProgram();

// Modul Input, ID, & Validasi
void showHeaderTabel();
char* generateID(int n);
void inputDataPelanggan(char nama[], char noTlpn[], int *jenisLayanan, float *berat);
bool validNama(char nama[]);
bool validLayanan(int kodeLayanan);
bool validBerat(float berat);

// Modul Layanan & Perhitungan Biaya
const char* getNamaLayanan(int kodeLayanan);
int getTarifLayanan(int kodeLayanan);
int biayaAwal(float berat, int tarif);
int biayaAkhir(float berat, int biayaAwal);

// Modul Rekapitulasi / Agregasi 
int jumlahTransaksi(int n);
float hitungTotalBerat(Transaksi T[], int n);
int hitungTransaksiDiskon(Transaksi T[], int n);
int hitungPendapatan(Transaksi T[], int n);

// Modul Tampilan Laporan
void printTransaksi(Transaksi T[], int n);
void printLayanan(Transaksi T[], int n, int kodeLayanan);
void printRekap(Transaksi T[], int n);
void printStatus(Transaksi T[], int n);


/* =========================================================================
   ALGORITMA UTAMA (MAIN PROGRAM)
   ========================================================================= */
int main() {
    N = 0;

    // 1. Sinkronisasi tanggal sistem saat aplikasi dijalankan
    generateTanggal(tanggal);

    // 2. Pemeriksaan dan pemuatan file aktif (data_laundry.txt)
    if (cariFile() == true) {
        readFile(data);         // Memuat data transaksi lama ke array 'data' & memperbarui N
    } else {
        generateFile();         // Membuat file baru "data_laundry.txt" jika belum ada
    }

    // 3. Perulangan utama dasbor dan navigasi menu
    do {
        tampilkanDasboard();
        printf("Choose : ");
        scanf("%d", &pilihan);

        if (pilihan == 1) {
            menuUtama();            // Menampilkan Menu Utama (daftar seluruh transaksi)
        } else if (pilihan == 2) {
            tambahTransaksi();            // Tambahkan Transaksi baru & simpan ke data_laundry.txt
        } else if (pilihan == 3) {
            editTransaksi();            // Edit Data Transaksi & simpan ke data_laundry.txt
        } else if (pilihan == 4) {
            updateStatus();            // Update Status Cucian & simpan ke data_laundry.txt
        } else if (pilihan == 5) {
            sortLayanan();            // Urutkan / Tampilkan Transaksi Berdasarkan Layanan
        } else if (pilihan == 6) {
            sortStatus();            // Urutkan / Tampilkan Transaksi Berdasarkan Status Cucian
        } else if (pilihan == 7) {
            rekapTransaksi();            // Rekapitulasi Transaksi di layar
        } else if (pilihan == 8) {
            exitProgram();            // Simpan ke file rekap harian, kosongkan file aktif, & keluar
        } else {
            printf("Pilihan menu tidak valid!\n");
        }
    } while (pilihan != 8);

    return 0;
}

int biayaAwal(float berat, int tarif){
    return (int)(berat * tarif);
}

int biayaAkhir(float berat, int biayaAwal){
    if (berat > 5.0) {
        return (int)(biayaAwal * 0.9); // Diskon 10% untuk berat > 5 kg
    } else {
        return biayaAwal; // Tidak ada diskon
    }
}

int jumlahTransaksi(int n) {
    return n;
}

int hitungtotalBerat(Transaksi T[], int n) {
    float totalBerat = 0.0;
    for (int i = 0; i < n; i++) {
        totalBerat += T[i].berat;
    }
    return totalBerat;
}

int hitungTransaksiDiskon(Transaksi T[], int n){
    int count = 0;
    for (int i = 0; i < n; i++){
        if (T[i].berat > 5.0){
            count++;
        }
    }
    return count;
}

int hitungPendapatan(Transaksi T[], int n){
    int totalPendapatan = 0;
    for (int i = 0; i < n; i++){
        totalPendapatan += T[i].biayaAkhir;
    }
    return totalPendapatan;
}

