#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>
#include <ctype.h>

/* =========================================================================
   KAMUS GLOBAL
   ========================================================================= */
const int MAX 999;

typedef struct {
    char ID[5];         // Maks. 4 karakter + '\0' (contoh: L001)
    char nama[100];     // Maks. 100 karakter
    char noTlpn[14];    // 11 - 13 digit + '\0'
    int layanan;        // 1: Cuci Kering, 2: Cuci Setrika, 3: Express
    float berat;        // > 0 kg
    int biayaAkhir;     // Biaya bersih setelah diskon (jika berat > 5 kg)
    char metodePembayaran[6]; //"Tunai" atau "QRIS"
    char status[16];    // Pada mulanya, akan otomatis terisi "Belum Diproses"
                        //tetapi status berubah menjadi "Telah Diproses" apabila dilakukan update
} Transaksi;

typedef struct {
    int hari;
    int bulan;
    int tahun;
} tanggal; 

// Modul Tanggal & Manajemen File Utama 
void generateTanggal(tanggal Tanggal);
bool cariFile();
void readFile(Transaksi T[]);
void simpanData(Transaksi T[], int n);
void simpanDataStatistik(tanggal Tanggal,
                int JumlahTransaksi,
                int JumlahBelumSelesai,
                float TotalBerat,
                int JumlahDiskon,
                int TotalPendapatan,
                int TotalPendapatanTunai,
                int TotalPendapatanQRIS);
/*Procedure untuk menyimpan data tanggal dan statistik rekapitulasi transaksi laundry ke dalam file data_laundry.txt dengan format teks yang telah ditentukan, 
serta mengakhiri akses file setelah proses penulisan selesai*/
/*IS: Parameter Tanggal berisi informasi tanggal rekapitulasi, sedangkan parameter lainnya berisi data statistik transaksi laundry yang akan disimpan*/
/*FS: Data tanggal dan statistik rekapitulasi transaksi laundry tersimpan dalam file data_laundry.txt dan file telah ditutup. 
Jika file gagal dibuka, procedure dihentikan tanpa melakukan penulisan data*/

// Modul Pengatur Alur Menu 
void menuUtama();
//Procedure untuk menampilkan menu utama berupa tabel data transaksi laundry berdasarkan array of transaksi sebanyak n elemen
//IS: Array T berisi data transaksi laundry dan n menyatakan jumlah data transaksi yang tersimpan
//FS: Tabel seluruh data transaksi laundry ditampilkan pada layar
void tambahTransaksi();
void editTransaksi();
void updateStatus();
void sortLayanan();
void sortStatus();
void rekapTransaksi();
void exitProgram(tanggal Tanggal,
                int JumlahTransaksi,
                int JumlahBelumSelesai,
                float TotalBerat,
                int JumlahDiskon,
                int TotalPendapatan,
                int TotalPendapatanTunai,
                int TotalPendapatanQRIS,
                Transaksi T[],
                int n);
/*Procedure untuk menyimpan data rekapitulasi transaksi dengan memanggil modul simpanDataStatistik
dan seluruh data transaksi laundry dengan memanggil modul simpanData ke dalam file, 
kemudian menampilkan pesan terima kasih sebagai penanda bahwa pengguna telah keluar dari aplikasi*/
/*IS: Parameter Tanggal berisi tanggal rekapitulasi, parameter jumlah transaksi, jumlah transaksi belum selesai, total berat, jumlah diskon, 
    total pendapatan, total pendapatan tunai, dan total pendapatan QRIS berisi informasi rekapitulasi transaksi. Array data berisi data transaksi laundry dan N menyatakan jumlah transaksi yang tersimpan*/
/*FS: Data rekapitulasi dan seluruh data transaksi berhasil disimpan ke dalam file, kemudian pesan terima kasih ditampilkan pada layar*/

//Modul Menampilkan Informasi kepada Pengguna
void informasiPilihanMenuEdit();
//Procedure untuk menampilkan informasi pilihan data transaksi yang dapat diedit, yaitu Nama Pelanggan, Nomor Telepon, Jenis Layanan, Berat Cucian, dan Metode Pembayaran
//IS: Program telah berjalan dan siap menampilkan informasi pilihan data yang ingin diedit
//Informasi pilihan data yang dapat diedit ditampilkan pada layar
void informasiJenisLayanan();
//Procedure untuk menampilkan informasi pilihan jenis layanan laundry, yaitu Cuci Kering, Cuci Setrika, dan Express
//IS: Program telah berjalan dan siap menampilkan informasi jenis layanan
//FS: nformasi pilihan jenis layanan laundry ditampilkan pada layar
void infromasiMetodePembayaran();
//Procedure untuk menampilkan informasi pilihan metode pembayaran, yaitu Tunai dan QRIS
//IS: Program telah berjalan dan siap menampilkan informasi metode pembayaran
//FS: Informasi pilihan metode pembayaran ditampilkan pada layar

// Modul Input, ID, & Validasi
char* generateID(int n);
//Fungsi untuk mengembalikan ID transaksi laundry dalam bentuk string dengan format huruf L diikuti tiga digit angka berdasarkan jumlah transaksi
bool validID(char PilihID[100]);
//Fungsi untuk mengembalikan nilai true jika ID transaksi memenuhi format satu huruf kapital L diikuti tiga digit angka, 
//serta false jika tidak memenuhi format tersebut
void inputPilihanMenu(int *PilihanMenu);
//Procedure untuk menerima input pilihan menu dari pengguna dan melakukan validasi agar input berupa bilangan bulat antara 1 sampai 8
//IS: Variabel Menu telah dialokasikan untuk menampung pilihan menu pengguna
//FS: Nilai pilihan menu yang valid (1–8) tersimpan pada variabel Menu
bool valiPilihanMenu(int keberhasilanInput, int PilihanMenu);
//Fungsi untuk mengembalikan nilai true jika input berhasil dibaca dan pilihan menu berada pada rentang 1 sampai 8
// serta false jika tidak memenuhi ketentuan tersebut
void inputDataPelanggan(char nama[], char noTlpn[], int *jenisLayanan, float *berat, int *metodePembayaran);
bool validNama(char nama[]);
bool validLayanan(int kodeLayanan);
bool validBerat(float berat);
bool validPembayaran(int kodePembayaran);
//Fungsi untuk mengembalikan nilai true jika input berhasil dibaca dan kode pembayaran bernilai 1 atau 2, 
//serta false jika tidak memenuhi ketentuan tersebut

// Modul Layanan & Perhitungan Biaya
const char* getNamaLayanan(int kodeLayanan);
int getTarifLayanan(int kodeLayanan);
char* getMetodePembayaran(int kodePembayaran);
//Fungsi untuk mengembalikan string metode pembayaran berdasarkan kode pembayaran, yaitu "Tunai" untuk kode 1 dan "QRIS" untuk kode 2
int biayaAwal(float berat, int tarif);
int biayaAkhir(float berat, int biayaAwal);

// Modul Rekapitulasi / Agregasi 
int jumlahTransaksi(int n);
float hitungTotalBerat(Transaksi T[], int n);
int hitungTransaksiDiskon(Transaksi T[], int n);
int hitungPendapatan(Transaksi T[], int n);
//Fungsi untuk mengembalikan total pendapatan dari seluruh transaksi 
// berdasarkan penjumlahan atribut biayaAkhir pada setiap elemen array T
int hitungPendapatanTunai(Transaksi T[], int n);
//Fungsi untuk mengembalikan total pendapatan dari seluruh transaksi yang menggunakan metode pembayaran Tunai 
// berdasarkan penjumlahan atribut biayaAkhir pada setiap transaksi yang memenuhi kriteria
int hitungPendapatanQRIS(Transaksi T[], int n);
//Fungsi untuk mengembalikan total pendapatan dari seluruh transaksi yang menggunakan metode pembayaran QRIS 
// berdasarkan penjumlahan atribut biayaAkhir pada setiap transaksi yang memenuhi kriteria

// Modul Tampilan Antarmuka
void showHeaderTabel();
//Procedure untuk menampilkan header tabel data transaksi laundry yang terdiri atas ID, Nama, Nomor Telepon, Layanan, Berat, Biaya, Metode Pembayaran, dan Status
//IS: Program telah berjalan dan siap menampilkan header tabel
//FS: Header tabel data transaksi laundry ditampilkan pada layar  
void tampilkanDasboard(int *pilihanMenu);
//Procedure untuk menampilkan dashboard ESN'S LAUNDRY beserta pilihan menu utama dan memanggil procedure inputPilihanMenu untuk menerima pilihan menu dari pengguna
//IS: Program telah berjalan dan variabel pilihanMenu telah dialokasikan untuk menampung pilihan menu pengguna
//FS: Dashboard dan pilihan menu ditampilkan pada layar serta pilihan menu yang valid tersimpan pada variabel pilihanMenu
void printTransaksi(Transaksi T[], int n);
//Procedure untuk menampilkan seluruh data transaksi laundry dalam bentuk tabel, 
// meliputi ID, nama pelanggan, nomor telepon, jenis layanan, berat cucian, biaya akhir, metode pembayaran, dan status transaksi dengan pengaturan jarak antarkolom
//IS: Array T berisi data transaksi laundry dan banyakData menyatakan jumlah data transaksi yang akan ditampilkan
//FS: Seluruh data transaksi laundry ditampilkan pada layar dalam bentuk tabel dengan format kolom yang telah disesuaikan
void printLayanan(Transaksi T[], int n, int kodeLayanan);
//Procedure untuk menampilkan data transaksi laundry berdasarkan jenis layanan yang dipilih pengguna, yaitu Cuci Kering, Cuci Setrika, atau Express, 
//dalam bentuk tabel yang memuat seluruh atribut transaksi
//IS: Array T berisi data transaksi laundry, n menyatakan jumlah data transaksi yang akan diperiksa, dan kodeLayanan berisi kode jenis layanan yang akan ditampilkan (1–3)
//FS: Seluruh data transaksi dengan jenis layanan yang sesuai dengan pilihan pengguna ditampilkan pada layar dalam bentuk tabel dengan format kolom yang telah disesuaikan
void printRekap(tanggal Tanggal,
                int JumlahTransaksi,
                int JumlahTransaksiBelumSelesai,
                float TotalBerat,
                int JumlahTransaksiDiskon,
                int TotalPendapatan,
                int TotalPendapatanTunai,
                int TotalPendapatanQRIS);
/*Procedure untuk menampilkan laporan rekapitulasi transaksi laundry berdasarkan tanggal tertentu, meliputi jumlah transaksi, jumlah transaksi yang belum selesai, 
total berat cucian, jumlah transaksi yang mendapatkan diskon, total pendapatan, total pendapatan tunai, dan total pendapatan QRIS*/
/*IS: Parameter Tanggal berisi informasi tanggal rekapitulasi, sedangkan parameter lainnya berisi data hasil perhitungan rekapitulasi transaksi laundry*/
/*FS: Laporan rekapitulasi transaksi laundry berdasarkan tanggal yang ditentukan ditampilkan pada layar*/
void printTransaksiBelumDiproses(Transaksi T[], int n);
//Procedure untuk menampilkan data transaksi laundry yang memiliki status "Belum Diproses" dalam bentuk tabel, 
//meliputi ID, nama pelanggan, nomor telepon, jenis layanan, berat cucian, biaya akhir, metode pembayaran, dan status transaksi
//IS: Array T berisi data transaksi laundry dan banyakData menyatakan jumlah data transaksi yang akan diperiksa
//FS: Seluruh data transaksi dengan status "Belum Diproses" ditampilkan pada layar dalam bentuk tabel dengan format kolom yang telah disesuaikan

/* =========================================================================
   ALGORITMA UTAMA (MAIN PROGRAM)
   ========================================================================= */
int main() {
    int N;
    Transaksi data[MAX];
    tanggal date;
    int jumlahTransaksi;
    int jumlahTransaksiBelumSelesai;
    int jumlahTransaksiDiskon;
    int totalPendapatan;
    int totalPendapatanTunai;
    int totalPendapatanQRIS;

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

