#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>
#include <ctype.h>

/* =========================================================================
   KAMUS GLOBAL
   ========================================================================= */
const int MAX = 999;
#define MAX 999

typedef struct
{
    char ID[5];               // Maks. 4 karakter + '\0' (contoh: L001)
    char nama[100];           // Maks. 100 karakter
    char noTlpn[14];          // 11 - 13 digit + '\0'
    char layanan[13];         // Cuci Kering, Cuci Setrika, Express
    float berat;              // > 0 kg
    float biayaAkhir;         // Biaya bersih setelah diskon (jika berat > 5 kg)
    char metodePembayaran[6]; //"Tunai" atau "QRIS"
    char status[16];          // Pada mulanya, akan otomatis terisi "Belum Diproses"
                              // tetapi status berubah menjadi "Telah Diproses" apabila dilakukan update
} Transaksi;

typedef struct
{
    char hari[3];
    char bulan[3];
    char tahun[5];
} Tanggal;

// Modul Tanggal & Manajemen File Utama
void generateTanggal(Tanggal *tanggal);
bool cariFile();
void generateFile();
void readFile(Transaksi T[], int *n, Tanggal tanggal);
bool simpanData(Transaksi T[], int n, Tanggal tanggal);
void simpanDataStatistik(FILE *file,
                         int JumlahTransaksi,
                         int JumlahBelumSelesai,
                         float TotalBerat,
                         int JumlahDiskon,
                         float TotalPendapatan,
                         float TotalPendapatanTunai,
                         float TotalPendapatanQRIS);
/*Procedure untuk menyimpan data tanggal dan statistik rekapitulasi transaksi laundry ke dalam file data_laundry.txt dengan format teks yang telah ditentukan,
serta mengakhiri akses file setelah proses penulisan selesai*/
/*IS: Parameter Tanggal berisi informasi tanggal rekapitulasi, sedangkan parameter lainnya berisi data statistik transaksi laundry yang akan disimpan*/
/*FS: Data tanggal dan statistik rekapitulasi transaksi laundry tersimpan dalam file data_laundry.txt dan file telah ditutup.
Jika file gagal dibuka, procedure dihentikan tanpa melakukan penulisan data*/

// Modul Pengatur Alur Menu
void menuUtama(Transaksi T[], int n);
void clearScreen(void);
// Procedure untuk menampilkan menu utama berupa tabel data transaksi laundry berdasarkan array of transaksi sebanyak n elemen
// IS: Array T berisi data transaksi laundry dan n menyatakan jumlah data transaksi yang tersimpan
// FS: Tabel seluruh data transaksi laundry ditampilkan pada layar

void tambahTransaksi(int *n, Transaksi T[]);
// Procedure untuk menambahkan transaksi baru ke dalam array of transaksi dan menyimpannya ke dalam file data_laundry.txt
// IS: Array T berisi data transaksi laundry dan n menyatakan jumlah data transaksi yang tersimpan
// FS: Transaksi baru berhasil ditambahkan ke dalam array T dan disimpan ke dalam file data_laundry.txt

void editTransaksi(Transaksi T[], int n, Tanggal tanggalAktif);
// Procedure untuk mengubah data tertentu dari transaksi yang dipilih dan menyimpannya ke dalam file

void updateStatus(Transaksi T[], int n, Tanggal tanggalAktif);
// Procedure untuk memperbarui status transaksi yang telah tersimpan dalam array of transaksi dan menyimpannya ke dalam file data_laundry.txt
// IS: Array T berisi data transaksi laundry dan n menyatakan jumlah data transaksi yang tersimpan
// FS: Status transaksi berhasil diperbarui dan disimpan ke dalam file data_laundry.txt

void sortLayanan(Transaksi T[], int n);
// Procedure untuk mengurutkan data transaksi berdasarkan jenis layanan laundry dan menampilkannya dalam bentuk tabel
// IS: Array T berisi data transaksi laundry dan n menyatakan jumlah data transaksi yang tersimpan
// FS: Data transaksi berhasil diurutkan berdasarkan jenis layanan dan ditampilkan dalam bentuk tabel

void sortStatus(Transaksi T[], int n);
// Procedure untuk mengurutkan data transaksi berdasarkan status transaksi dan menampilkannya dalam bentuk tabel
// IS: Array T berisi data transaksi laundry dan n menyatakan jumlah data transaksi yang tersimpan
// FS: Data transaksi berhasil diurutkan berdasarkan status transaksi dan ditampilkan dalam bentuk tabel

void rekapTransaksi(Transaksi T[], int n, Tanggal tanggal);
// Procedure untuk menampilkan laporan rekapitulasi transaksi laundry berdasarkan tanggal tertentu, meliputi jumlah transaksi, jumlah transaksi yang belum selesai,
// total berat cucian, jumlah transaksi yang mendapatkan diskon, total pendapatan, total pendapatan tunai, dan total pendapatan QRIS
// IS: Array T berisi data transaksi laundry, n menyatakan jumlah data transaksi yang tersimpan, dan tanggal berisi informasi tanggal rekapitulasi
// FS: Laporan rekapitulasi transaksi laundry berdasarkan tanggal yang ditentukan ditampilkan pada layar

void exitProgram(Tanggal tanggal, Transaksi T[], int n);
// Procedure untuk keluar dari program dan menyimpan data transaksi laundry ke dalam file data_laundry.txt
// IS: Array T berisi data transaksi laundry, n menyatakan jumlah data transaksi yang tersimpan, dan tanggal berisi informasi tanggal saat ini
// FS: Program keluar dan data transaksi laundry tersimpan ke dalam file data_laundry.txt

// Modul Menampilkan Informasi kepada Pengguna
void informasiPilihanMenuEdit();
// Procedure untuk menampilkan informasi pilihan data transaksi yang dapat diedit, yaitu Nama Pelanggan, Nomor Telepon, Jenis Layanan, Berat Cucian, dan Metode Pembayaran
// IS: Program telah berjalan dan siap menampilkan informasi pilihan data yang ingin diedit
// Informasi pilihan data yang dapat diedit ditampilkan pada layar
void informasiJenisLayanan();
// Procedure untuk menampilkan informasi pilihan jenis layanan laundry, yaitu Cuci Kering, Cuci Setrika, dan Express
// IS: Program telah berjalan dan siap menampilkan informasi jenis layanan
// FS: nformasi pilihan jenis layanan laundry ditampilkan pada layar
void informasiMetodePembayaran();
// Procedure untuk menampilkan informasi pilihan metode pembayaran, yaitu Tunai dan QRIS
// IS: Program telah berjalan dan siap menampilkan informasi metode pembayaran
// FS: Informasi pilihan metode pembayaran ditampilkan pada layar

// Modul Input, ID, & Validasi
char *generateID(int n);
// Fungsi untuk mengembalikan ID transaksi laundry dalam bentuk string dengan format huruf L diikuti tiga digit angka berdasarkan jumlah transaksi
bool validID(char PilihID[100]);
// Fungsi untuk mengembalikan nilai true jika ID transaksi memenuhi format satu huruf kapital L diikuti tiga digit angka,
// serta false jika tidak memenuhi format tersebut
void inputID(char PilihID[100]);
// Procedure untuk menerima input ID transaksi dari pengguna dan melakukan validasi agar sesuai format satu huruf kapital L diikuti tiga digit angka
// IS: Variabel PilihID telah dialokasikan untuk menampung input ID transaksi pengguna
// FS: Input ID transaksi yang valid tersimpan pada variabel PilihID
void inputPilihanMenu(int *PilihanMenu);
// Procedure untuk menerima input pilihan menu dari pengguna dan melakukan validasi agar input berupa bilangan bulat antara 1 sampai 8
// IS: Variabel Menu telah dialokasikan untuk menampung pilihan menu pengguna
// FS: Nilai pilihan menu yang valid (1–8) tersimpan pada variabel Menu
bool validasiPilihanMenu(int keberhasilanInput, int PilihanMenu);
// Fungsi untuk mengembalikan nilai true jika input berhasil dibaca dan pilihan menu berada pada rentang 1 sampai 8
//  serta false jika tidak memenuhi ketentuan tersebut
void inputDataPelanggan(char nama[], char noTlpn[], int *jenisLayanan, float *berat, int *metodePembayaran, int *kodeLayanan, int *kodeMetodePembayaran, int *keberhasilanInput);
// Procedure untuk menerima input data pelanggan berupa nama, nomor telepon, jenis layanan, berat cucian, dan metode pembayaran dari pengguna
// IS: Variabel nama, noTlpn, jenisLayanan, berat, dan metodePembayaran telah dialokasikan untuk menampung input data pelanggan
// FS: Input data pelanggan yang valid tersimpan pada variabel nama, noTlpn, jenisLayanan, berat, dan metodePembayaran
void inputNamaPelanggan(char nama[]);
// Procedure untuk menerima input nama pelanggan dari pengguna
// IS: Variabel nama telah dialokasikan untuk menampung input nama pelanggan
// FS: Input nama pelanggan yang valid tersimpan pada variabel nama
void inputNomorTelepon(char noTlpn[]);
// Procedure untuk menerima input nomor telepon pelanggan dari pengguna
// IS: Variabel noTlpn telah dialokasikan untuk menampung input nomor telepon pelanggan
// FS: Input nomor telepon pelanggan yang valid tersimpan pada variabel noTlpn
void inputJenisLayanan(int *jenisLayanan, int *kodeLayanan);
// Procedure untuk menerima input jenis layanan laundry dari pengguna
// IS: Variabel jenisLayanan telah dialokasikan untuk menampung input jenis layanan laundry
// FS: Input jenis layanan laundry yang valid tersimpan pada variabel jenisLayanan
void inputBeratCucian(float *berat);
//Procedure untuk menerima input berat cucian dari pengguna
// IS: Variabel berat telah dialokasikan untuk menampung input berat cucian
// FS: Input berat cucian yang valid tersimpan pada variabel berat
bool validNama(const char nama[]);
// Procedure untuk mengembalikan nilai true jika nama pelanggan memenuhi ketentuan validasi
// IS: Variabel nama telah dialokasikan untuk menampung input nama pelanggan
// FS: Nilai true dikembalikan jika nama pelanggan valid, dan false jika tidak memenuhi ketentuan tersebut
bool validNomor(const char noTlpn[]);
// Fungsi untuk mengembalikan nilai true jika nama pelanggan dan nomor telepon memenuhi ketentuan validasi
// serta false jika tidak memenuhi ketentuan tersebut
bool validLayanan(int kodeLayanan);
// Fungsi untuk mengembalikan nilai true jika kode layanan berada pada rentang 1 sampai 3
// serta false jika tidak memenuhi ketentuan tersebut
bool validBerat(float berat);
// Fungsi untuk mengembalikan nilai true jika berat cucian lebih dari 0 kg
// serta false jika tidak memenuhi ketentuan tersebut
bool validPembayaran(int keberhasilanInput, int kodePembayaran);
// Fungsi untuk mengembalikan nilai true jika input berhasil dibaca dan kode pembayaran bernilai 1 atau 2,
// serta false jika tidak memenuhi ketentuan tersebut

// Modul Layanan & Perhitungan Biaya
const char *getNamaLayanan(int kodeLayanan);
// Fungsi untuk mengembalikan string nama layanan laundry berdasarkan kode layanan, yaitu "Cuci Kering" untuk kode 1, "Cuci Setrika" untuk kode 2, dan "Express" untuk kode 3
int getTarifLayanan(int kodeLayanan);
// Fungsi untuk mengembalikan tarif layanan laundry berdasarkan kode layanan, yaitu 5000 untuk kode 1, 7000 untuk kode 2, dan 10000 untuk kode 3
char *getMetodePembayaran(int kodePembayaran);
// Fungsi untuk mengembalikan string metode pembayaran berdasarkan kode pembayaran, yaitu "Tunai" untuk kode 1 dan "QRIS" untuk kode 2
float biayaAwal(float berat, int tarif);
// Fungsi untuk menghitung biaya awal berdasarkan berat cucian dan tarif layanan, 
// dengan rumus biayaAwal = berat * tarif
float biayaAkhir(float berat, float biayaAwal);
// Fungsi untuk menghitung biaya akhir berdasarkan berat cucian dan biaya awal, 
// dengan ketentuan jika berat > 5 kg maka biaya akhir = biayaAwal - (biayaAwal * 0.1), sedangkan jika berat <= 5 kg maka biaya akhir = biayaAwal

// Modul Rekapitulasi / Agregasi
int jumlahTransaksi(int n);
// Fungsi untuk mengembalikan jumlah transaksi yang tersimpan dalam array of transaksi sebanyak n elemen
float hitungTotalBerat(Transaksi T[], int n);
// Fungsi untuk menghitung total berat cucian dari seluruh transaksi yang tersimpan dalam array of transaksi sebanyak n elemen
int hitungTransaksiBelumSelesai(Transaksi T[], int n);
// Fungsi untuk menghitung jumlah transaksi yang memiliki status "Belum Diproses" dari seluruh transaksi yang tersimpan dalam array of transaksi sebanyak n elemen
int hitungTransaksiDiskon(Transaksi T[], int n);
// Fungsi untuk menghitung jumlah transaksi yang mendapatkan diskon dari seluruh transaksi yang tersimpan dalam array of transaksi sebanyak n elemen
float hitungPendapatan(Transaksi T[], int n);
// Fungsi untuk mengembalikan total pendapatan dari seluruh transaksi
//  berdasarkan penjumlahan atribut biayaAkhir pada setiap elemen array T
float hitungPendapatanTunai(Transaksi T[], int n);
// Fungsi untuk mengembalikan total pendapatan dari seluruh transaksi yang menggunakan metode pembayaran Tunai
//  berdasarkan penjumlahan atribut biayaAkhir pada setiap transaksi yang memenuhi kriteria
float hitungPendapatanQRIS(Transaksi T[], int n);
// Fungsi untuk mengembalikan total pendapatan dari seluruh transaksi yang menggunakan metode pembayaran QRIS
//  berdasarkan penjumlahan atribut biayaAkhir pada setiap transaksi yang memenuhi kriteria

// Modul Tampilan Antarmuka
void showHeaderTabel();
// Procedure untuk menampilkan header tabel data transaksi laundry yang terdiri atas ID, Nama, Nomor Telepon, Layanan, Berat, Biaya, Metode Pembayaran, dan Status
// IS: Program telah berjalan dan siap menampilkan header tabel
// FS: Header tabel data transaksi laundry ditampilkan pada layar
void tampilkanDasboard(int *pilihanMenu);
// Procedure untuk menampilkan dashboard ESN'S LAUNDRY beserta pilihan menu utama dan memanggil procedure inputPilihanMenu untuk menerima pilihan menu dari pengguna
// IS: Program telah berjalan dan variabel pilihanMenu telah dialokasikan untuk menampung pilihan menu pengguna
// FS: Dashboard dan pilihan menu ditampilkan pada layar serta pilihan menu yang valid tersimpan pada variabel pilihanMenu
void printTransaksi(Transaksi T[], int n);
// Procedure untuk menampilkan seluruh data transaksi laundry dalam bentuk tabel,
//  meliputi ID, nama pelanggan, nomor telepon, jenis layanan, berat cucian, biaya akhir, metode pembayaran, dan status transaksi dengan pengaturan jarak antarkolom
// IS: Array T berisi data transaksi laundry dan banyakData menyatakan jumlah data transaksi yang akan ditampilkan
// FS: Seluruh data transaksi laundry ditampilkan pada layar dalam bentuk tabel dengan format kolom yang telah disesuaikan
void printLayanan(Transaksi T[], int n, int kodeLayanan);
// Procedure untuk menampilkan data transaksi laundry berdasarkan jenis layanan yang dipilih pengguna, yaitu Cuci Kering, Cuci Setrika, atau Express,
// dalam bentuk tabel yang memuat seluruh atribut transaksi
// IS: Array T berisi data transaksi laundry, n menyatakan jumlah data transaksi yang akan diperiksa, dan kodeLayanan berisi kode jenis layanan yang akan ditampilkan (1–3)
// FS: Seluruh data transaksi dengan jenis layanan yang sesuai dengan pilihan pengguna ditampilkan pada layar dalam bentuk tabel dengan format kolom yang telah disesuaikan
void printRekap(Tanggal Tanggal,
                int JumlahTransaksi,
                int JumlahTransaksiBelumSelesai,
                float TotalBerat,
                int JumlahTransaksiDiskon,
                float TotalPendapatan,
                float TotalPendapatanTunai,
                float TotalPendapatanQRIS);
/*Procedure untuk menampilkan laporan rekapitulasi transaksi laundry berdasarkan tanggal tertentu, meliputi jumlah transaksi, jumlah transaksi yang belum selesai,
total berat cucian, jumlah transaksi yang mendapatkan diskon, total pendapatan, total pendapatan tunai, dan total pendapatan QRIS*/
/*IS: Parameter Tanggal berisi informasi tanggal rekapitulasi, sedangkan parameter lainnya berisi data hasil perhitungan rekapitulasi transaksi laundry*/
/*FS: Laporan rekapitulasi transaksi laundry berdasarkan tanggal yang ditentukan ditampilkan pada layar*/
void printTransaksiBelumDiproses(Transaksi T[], int n);
// Procedure untuk menampilkan data transaksi laundry yang memiliki status "Belum Diproses" dalam bentuk tabel,
// meliputi ID, nama pelanggan, nomor telepon, jenis layanan, berat cucian, biaya akhir, metode pembayaran, dan status transaksi
// IS: Array T berisi data transaksi laundry dan banyakData menyatakan jumlah data transaksi yang akan diperiksa
// FS: Seluruh data transaksi dengan status "Belum Diproses" ditampilkan pada layar dalam bentuk tabel dengan format kolom yang telah disesuaikan

/* =========================================================================
   ALGORITMA UTAMA (MAIN PROGRAM)
   ========================================================================= */
int main()
{
    int N = 0;
    Transaksi data[MAX];
    Tanggal date;
    int pilihan;
    // 1. Sinkronisasi tanggal sistem saat aplikasi dijalankan
    generateTanggal(&date);
    
    // 2. Pemeriksaan dan pemuatan file aktif (data_laundry.txt)
    if (cariFile())
    {
        readFile(data, &N, date); // Memuat data transaksi lama ke array 'data' & memperbarui N
    }
    else
    {
        generateFile(); // Membuat file baru "data_laundry.txt" jika belum ada
    }
    
    // 3. Perulangan utama dasbor dan navigasi menu
    do
    {
        clearScreen();
        tampilkanDasboard(&pilihan);
        clearScreen();

        if (pilihan == 1)
        {
            menuUtama(data, N); // Menampilkan Menu Utama (daftar seluruh transaksi) break;
        }
        else if (pilihan == 2)
        {
            tambahTransaksi(&N, data);
            simpanData(data, N, date);
        }
        else if (pilihan == 3)
        {
            editTransaksi(data, N, date);
        }
        else if (pilihan == 4)
        {
            updateStatus(data, N, date); // Update Status Cucian & simpan ke data_laundry.txt break;
        }
        else if (pilihan == 5)
        {
            sortLayanan(data, N); // Urutkan / Tampilkan Transaksi Berdasarkan Layanan break;
        }
        else if (pilihan == 6)
        {
            showHeaderTabel();
            printTransaksiBelumDiproses(data, N);
        }
        else if (pilihan == 7)
        {
            rekapTransaksi(data, N, date); // Rekapitulasi Transaksi di layar break;
        }
        else if (pilihan == 8)
        {
            exitProgram(date, data, N);
        }
    } while (pilihan != 8);

    return 0;
}

// Modul Tanggal & Manajemen File Utama
void generateTanggal(Tanggal *tanggal)
{
    time_t sekarang = time(NULL);            // Mengambil waktu sistem saat ini (berupa angka detik) dan menyimpannya
    struct tm *waktu = localtime(&sekarang); // Mengubah angka detik mentah tadi menjadi waktu lokal sesuai zona waktu perangkat

    if (waktu != NULL)
    {
        strftime(tanggal->hari, sizeof(tanggal->hari), "%d", waktu);
        strftime(tanggal->bulan, sizeof(tanggal->bulan), "%m", waktu);
        strftime(tanggal->tahun, sizeof(tanggal->tahun), "%Y", waktu);
    }
}

bool cariFile()
{
    FILE *file = fopen("data_laundry.txt", "r");

    if (file != NULL) // cek apakah file nya ada atau tidak
    {
        fclose(file);
        return true;
    }

    return false;
}

void generateFile()
{
    FILE *file = fopen("data_laundry.txt", "w");

    if (file != NULL)
    {
        fclose(file);
    }
}

void readFile(Transaksi T[], int *n, Tanggal tanggal)
{
    FILE *file;
    *n = 0;
    char baris[256];       // satu baris text
    char tanggalFile[32];  // Tanggal di dalam file
    char tanggalAktif[11]; // Tanggal saat ini

    bool tanggalSesuai = false; // untuk menandai apakah tanggal di file sesuai dengan tanggal saat ini
    bool bagianData = false;    // untuk menandai apakah sedang berada di bagian data pesanan

    sprintf(tanggalAktif, "%s-%s-%s", tanggal.hari, tanggal.bulan, tanggal.tahun);

    file = fopen("data_laundry.txt", "r");

    if (file == NULL)
    {
        printf("File gagal dibuka\n");
        return;
    }

    while (fgets(baris, sizeof(baris), file) != NULL) // Membaca file baris demi baris
    {
        baris[strcspn(baris, "\r\n")] = '\0'; // Menghapus karakter newline di akhir baris

        if (strcmp(baris, "[TANGGAL]") == 0)
        {
            if (fgets(tanggalFile, sizeof(tanggalFile), file) == NULL)
                break;

            tanggalFile[strcspn(tanggalFile, "\r\n")] = '\0';

            tanggalSesuai = (strcmp(tanggalFile, tanggalAktif) == 0);
            bagianData = false;
        }
        else if (strcmp(baris, "[DATA_PESANAN]") == 0)
        {
            bagianData = tanggalSesuai; // Menandai berada di data pesanan
        }
        else if (strcmp(baris, "[REKAP]") == 0)
        {
            bagianData = false; // Menandai keluar dari data pesanan saat menemukan [REKAP]
        }
        else if (bagianData && *n < MAX)
        {
            if (sscanf(baris,
                       "%4[^#]#%99[^#]#%13[^#]#%12[^#]#%f#%f#%5[^#]#%15[^\n]",
                       T[*n].ID,
                       T[*n].nama,
                       T[*n].noTlpn,
                       T[*n].layanan,
                       &T[*n].berat,
                       &T[*n].biayaAkhir,
                       T[*n].metodePembayaran,
                       T[*n].status) == 8)
            {
                if ((strcmp(T[*n].layanan, "Cuci Kering") == 0 ||
                     strcmp(T[*n].layanan, "Cuci Setrika") == 0 ||
                     strcmp(T[*n].layanan, "Express") == 0) &&
                    (strcmp(T[*n].metodePembayaran, "Tunai") == 0 ||
                     strcmp(T[*n].metodePembayaran, "QRIS") == 0) &&
                    (strcmp(T[*n].status, "Belum Diproses") == 0 ||
                     strcmp(T[*n].status, "Sudah Diproses") == 0))
                {
                    (*n)++;
                }
            }
        }
    }

    fclose(file);
}

bool simpanData(Transaksi T[], int n, Tanggal tanggal)
{
    FILE *file, *temp;
    char baris[256];
    char tanggalFile[31];
    char tanggalAktif[11];

    bool lewatiBaris = false;

    int jumlahBelumSelesai;
    int jumlahDiskon;
    int totalPendapatan;
    int totalPendapatanTunai;
    int totalPendapatanQRIS;
    float totalBerat;

    sprintf(tanggalAktif, "%s-%s-%s",
            tanggal.hari,
            tanggal.bulan,
            tanggal.tahun);

    file = fopen("data_laundry.txt", "r");
    temp = fopen("temp.txt", "w");

    if (temp == NULL)
    {
        printf("File gagal dibuat.");

        if (file != NULL)
        {
            fclose(file);
        }

        return false;
    }

    if (file != NULL)
    {
        while (fgets(baris, sizeof(baris), file) != NULL)
        {
            baris[strcspn(baris, "\r\n")] = '\0';

            if (strcmp(baris, "[TANGGAL]") == 0)
            {
                if (fgets(tanggalFile, sizeof(tanggalFile), file) == NULL)
                {
                    break;
                }

                tanggalFile[strcspn(tanggalFile, "\r\n")] = '\0';

                lewatiBaris = (strcmp(tanggalFile, tanggalAktif) == 0);

                if (!lewatiBaris)
                {
                    fprintf(temp, "[TANGGAL]\n");
                    fprintf(temp, "%s\n", tanggalFile);
                }
            }
            else if (!lewatiBaris)
            {
                fprintf(temp, "%s\n", baris);
            }
        }

        fclose(file);
    }

    fprintf(temp, "[TANGGAL]\n");
    fprintf(temp, "%s\n", tanggalAktif);
    fprintf(temp, "[DATA_PESANAN]\n");

    for (int i = 0; i < n; i++)
    {
        fprintf(temp,
                "%s#%s#%s#%s#%.2f#%.2f#%s#%s\n",
                T[i].ID,
                T[i].nama,
                T[i].noTlpn,
                T[i].layanan,
                T[i].berat,
                T[i].biayaAkhir,
                T[i].metodePembayaran,
                T[i].status);
    }

    jumlahBelumSelesai = hitungTransaksiBelumSelesai(T, n);
    jumlahDiskon = hitungTransaksiDiskon(T, n);
    totalBerat = hitungTotalBerat(T, n);
    totalPendapatan = hitungPendapatan(T, n);
    totalPendapatanTunai = hitungPendapatanTunai(T, n);
    totalPendapatanQRIS = hitungPendapatanQRIS(T, n);

    simpanDataStatistik(temp,
                        jumlahTransaksi(n),
                        jumlahBelumSelesai,
                        totalBerat,
                        jumlahDiskon,
                        totalPendapatan,
                        totalPendapatanTunai,
                        totalPendapatanQRIS);

    if (fclose(temp) != 0)
    {
        remove("temp.txt");
        return false;
    }

    /*
       Menggunakan backup agar file lama tidak langsung
       hilang apabila penggantian file gagal.
    */

    remove("data_laundry.bak");

    if (cariFile())
    {
        if (rename("data_laundry.txt", "data_laundry.bak") != 0)
        {
            remove("temp.txt");
            printf("Gagal membuat backup file.\n");
            return false;
        }
    }

    if (rename("temp.txt", "data_laundry.txt") != 0)
    {
        rename("data_laundry.bak", "data_laundry.txt");
        remove("temp.txt");

        printf("Gagal memperbarui file.\n");
        return false;
    }

    remove("data_laundry.bak");

    printf("Data berhasil disimpan.\n");
    return true;
}

void simpanDataStatistik(FILE *file,
                         int JumlahTransaksi,
                         int JumlahBelumSelesai,
                         float TotalBerat,
                         int JumlahDiskon,
                         float TotalPendapatan,
                         float TotalPendapatanTunai,
                         float TotalPendapatanQRIS)
{
    /*Procedure untuk menyimpan data tanggal dan statistik rekapitulasi transaksi laundry ke dalam file data_laundry.txt dengan format teks yang telah ditentukan,
    serta mengakhiri akses file setelah proses penulisan selesai*/
    /*IS: Parameter Tanggal berisi informasi tanggal rekapitulasi, sedangkan parameter lainnya berisi data statistik transaksi laundry yang akan disimpan*/
    /*FS: Data tanggal dan statistik rekapitulasi transaksi laundry tersimpan dalam file data_laundry.txt dan file telah ditutup.
    Jika file gagal dibuka, procedure dihentikan tanpa melakukan penulisan data*/

    fprintf(file, "[REKAP]\n");
    fprintf(file, "%d#%d#%.2f#%d#%f#%f#%f\n",
            JumlahTransaksi,
            JumlahBelumSelesai,
            TotalBerat,
            JumlahDiskon,
            TotalPendapatan,
            TotalPendapatanTunai,
            TotalPendapatanQRIS);
}

// Modul Pengatur Alur Menu
void clearScreen(void)
{
    printf("\033[2J\033[H");
    fflush(stdout);
}

void menuUtama(Transaksi T[], int n)
{
    // Procedure untuk menampilkan menu utama berupa tabel data transaksi laundry berdasarkan array of transaksi sebanyak n elemen
    // IS: Array T berisi data transaksi laundry dan n menyatakan jumlah data transaksi yang tersimpan
    // FS: Tabel seluruh data transaksi laundry ditampilkan pada layar

    showHeaderTabel();
    printTransaksi(T, n);
    printf("----------------------------------------------------------------------------------------------------------------------\n");
}

void tambahTransaksi(int *n, Transaksi T[]) 
{
    // Procedure untuk menambahkan transaksi baru ke dalam array of transaksi dan menyimpannya ke dalam file data_laundry.txt
    // IS: Array T berisi data transaksi laundry dan n menyatakan jumlah data transaksi yang tersimpan
    // FS: Transaksi baru berhasil ditambahkan ke dalam array T dan disimpan ke dalam file data_laundry.txt

    if (*n >= MAX)
    {
        printf("[ ! ] Mohon maaf, data transaksi telah penuh, lakukan pengisian lagi pada hari besok!\n");
        return;
    }

    Transaksi newTransaksi;
    int jenisLayanan;
    int metodePembayaran;
    int kodeLayanan;
    int kodeMetodePembayaran;
    int keberhasilanInput = 0;
    int nomorID = *n + 1;

    newTransaksi.ID[0] = 'L';
    newTransaksi.ID[1] = '0' + nomorID / 100;
    newTransaksi.ID[2] = '0' + (nomorID / 10) % 10;
    newTransaksi.ID[3] = '0' + nomorID % 10;
    newTransaksi.ID[4] = '\0';
    
    inputDataPelanggan(newTransaksi.nama,
                      newTransaksi.noTlpn,
                      &jenisLayanan,
                      &newTransaksi.berat,
                      &metodePembayaran,
                      &kodeLayanan,
                      &kodeMetodePembayaran,
                      &keberhasilanInput);

    strcpy(newTransaksi.layanan, getNamaLayanan(kodeLayanan));
    strcpy(newTransaksi.metodePembayaran, getMetodePembayaran(kodeMetodePembayaran));

    int tarif = getTarifLayanan(kodeLayanan);
    float biayaAwalCucian = biayaAwal(newTransaksi.berat, tarif);
    newTransaksi.biayaAkhir = biayaAkhir(newTransaksi.berat, biayaAwalCucian);
    strcpy(newTransaksi.status, "Belum Diproses");

    T[*n] = newTransaksi;
    (*n)++;

    printf("~~~~ TRANSAKSI BERHASIL DITAMBAHKAN ~~~~\n");
}
void editTransaksi(Transaksi T[], int n, Tanggal tanggalAktif)
{
    printf("~~~~ EDIT DATA TRANSAKSI ~~~~\n");
    char ID[100];
    char inputPilihan[32];
    char karakterTambahan;
    int pilihanEdit;
    int indeks = -1;
    Transaksi transaksiLama;
    Transaksi transaksiDiedit;

    inputID(ID);

    for (int i = 0; i < n; i++)
    {
        if (strcmp(T[i].ID, ID) == 0)
        {
            indeks = i;
            break;
        }
    }

    if (indeks == -1)
    {
        printf("Transaksi dengan ID %s tidak ditemukan.\n", ID);
        return;
    }

    informasiPilihanMenuEdit();
    printf("PILIH DATA YANG INGIN DIEDIT (1-5) = ");
    if (fgets(inputPilihan, sizeof(inputPilihan), stdin) == NULL ||
        sscanf(inputPilihan, " %d %c", &pilihanEdit, &karakterTambahan) != 1 ||
        pilihanEdit < 1 || pilihanEdit > 5)
    {
        printf("*pilihan data harus diisi angka 1, 2, 3, 4, atau 5.\n");
        return;
    }

    transaksiLama = T[indeks];
    transaksiDiedit = transaksiLama;

    if (pilihanEdit == 1)
    {
        inputNamaPelanggan(transaksiDiedit.nama);
    }
    else if (pilihanEdit == 2)
    {
        inputNomorTelepon(transaksiDiedit.noTlpn);
    }
    else if (pilihanEdit == 3)
    {
        int jenisLayanan, kodeLayanan;
        inputJenisLayanan(&jenisLayanan, &kodeLayanan);
        strcpy(transaksiDiedit.layanan, getNamaLayanan(kodeLayanan));
    }
    else if (pilihanEdit == 4)
    {
        inputBeratCucian(&transaksiDiedit.berat);
    }
    else
    {
        char inputMetode[32];
        char karakterMetode;
        int metodePembayaran;
        bool validasi = false;

        while (!validasi)
        {
            informasiMetodePembayaran();
            printf("PILIH METODE PEMBAYARAN (1-2) = ");

            if (fgets(inputMetode, sizeof(inputMetode), stdin) == NULL)
            {
                fprintf(stderr, "Gagal membaca input metode pembayaran.\n");
                return;
            }

            if (sscanf(inputMetode, " %d %c", &metodePembayaran, &karakterMetode) == 1 &&
                validPembayaran(1, metodePembayaran))
            {
                strcpy(transaksiDiedit.metodePembayaran, getMetodePembayaran(metodePembayaran));
                validasi = true;
            }
            else
            {
                printf("*pilihan metode pembayaran hanya 1 atau 2.\n");
            }
        }
    }

    if (pilihanEdit == 3 || pilihanEdit == 4)
    {
        int kodeLayanan;

        for (kodeLayanan = 1; kodeLayanan <= 3; kodeLayanan++)
        {
            if (strcmp(transaksiDiedit.layanan, getNamaLayanan(kodeLayanan)) == 0)
            {
                break;
            }
        }

        if (kodeLayanan > 3)
        {
            printf("Jenis layanan transaksi tidak valid; data tidak diubah.\n");
            return;
        }

        transaksiDiedit.biayaAkhir = biayaAkhir(
            transaksiDiedit.berat,
            biayaAwal(transaksiDiedit.berat, getTarifLayanan(kodeLayanan)));
    }

    T[indeks] = transaksiDiedit;

    if (!simpanData(T, n, tanggalAktif))
    {
        T[indeks] = transaksiLama;
        printf("Perubahan transaksi gagal disimpan.\n");
        return;
    }

    printf("Data transaksi %s berhasil diperbarui.\n", T[indeks].ID);
}

void updateStatus(Transaksi T[], int n, Tanggal tanggalAktif)
{
    char ID[5];
    char statusLama[16];
    int pilihan;
    int indeks = -1;

    printf("Masukkan ID transaksi: ");
    scanf("%4s", ID);

    for (int i = 0; i < n; i++)
    {
        if (strcmp(T[i].ID, ID) == 0)
        {
            indeks = i;
            break;
        }
    }

    if (indeks == -1)
    {
        printf("Transaksi tidak ditemukan.\n");
        return;
    }

    printf("Status saat ini: %s\n", T[indeks].status);
    printf("1. Belum Diproses\n");
    printf("2. Sudah Diproses\n");
    printf("Masukkan pilihan: ");

    if (scanf("%d", &pilihan) != 1)
    {
        while (getchar() != '\n')
            ;
        printf("Input tidak valid.\n");
        return;
    }

    strcpy(statusLama, T[indeks].status);

    switch (pilihan)
    {
    case 1:
        strcpy(T[indeks].status, "Belum Diproses");
        break;

    case 2:
        strcpy(T[indeks].status, "Sudah Diproses");
        break;

    default:
        printf("Pilihan status tidak valid.\n");
        return;
    }

    if (!simpanData(T, n, tanggalAktif))
    {
        strcpy(T[indeks].status, statusLama);
        printf("Status gagal diperbarui.\n");
        return;
    }

    printf("Status transaksi berhasil diperbarui.\n");
}

void sortLayanan(Transaksi T[], int n)
{
    int pilihan;

    printf("\n=== PILIH JENIS LAYANAN ===\n");
    printf("1. Cuci Kering\n");
    printf("2. Cuci Setrika\n");
    printf("3. Express\n");
    printf("Pilih jenis layanan: ");

    if (scanf("%d", &pilihan) != 1)
    {
        while (getchar() != '\n')
            ;
        printf("Input tidak valid.\n");
        return;
    }

    if (!validLayanan(pilihan))
    {
        printf("Pilihan tidak valid.\n");
        return;
    }

    printf("\n=== TRANSAKSI %s ===\n", getNamaLayanan(pilihan));

    showHeaderTabel();
    printLayanan(T, n, pilihan);
}

void sortStatus(Transaksi T[], int n)
{
    int pilihan;
    char statusDipilih[16];
    Transaksi hasil[MAX];
    int jumlah = 0;

    printf("\n=== PILIH STATUS CUCIAN ===\n");
    printf("1. Belum Diproses\n");
    printf("2. Sudah Diproses\n");
    printf("Pilih status cucian: ");

    if (scanf("%d", &pilihan) != 1)
    {
        while (getchar() != '\n')
            ;
        printf("Input tidak valid.\n");
        return;
    }

    if (pilihan == 1)
        strcpy(statusDipilih, "Belum Diproses");
    else if (pilihan == 2)
        strcpy(statusDipilih, "Sudah Diproses");
    else
    {
        printf("Pilihan tidak valid.\n");
        return;
    }

    for (int i = 0; i < n; i++)
    {
        if (strcmp(T[i].status, statusDipilih) == 0)
        {
            hasil[jumlah] = T[i];
            jumlah++;
        }
    }

    // printf("\n=== TRANSAKSI %s ===\n", statusDipilih);

    showHeaderTabel();
    printTransaksi(hasil, jumlah);
}

void rekapTransaksi(Transaksi T[], int n, Tanggal tanggal)
{
    int jumlah;
    int jumlahBelumSelesai;
    int jumlahDiskon;
    float totalPendapatan;
    float totalPendapatanTunai;
    float totalPendapatanQRIS;
    float totalBerat;

    jumlah = jumlahTransaksi(n);
    jumlahBelumSelesai = hitungTransaksiBelumSelesai(T, n);
    jumlahDiskon = hitungTransaksiDiskon(T, n);
    totalBerat = hitungTotalBerat(T, n);
    totalPendapatan = hitungPendapatan(T, n);
    totalPendapatanTunai = hitungPendapatanTunai(T, n);
    totalPendapatanQRIS = hitungPendapatanQRIS(T, n);

    printRekap(tanggal,
               jumlah,
               jumlahBelumSelesai,
               totalBerat,
               jumlahDiskon,
               totalPendapatan,
               totalPendapatanTunai,
               totalPendapatanQRIS);
}

void exitProgram(Tanggal tanggal, Transaksi T[], int n)
{
    /*Procedure untuk menyimpan data rekapitulasi transaksi dengan memanggil modul simpanDataStatistik
    dan seluruh data transaksi laundry dengan memanggil modul simpanData ke dalam file,
    kemudian menampilkan pesan terima kasih sebagai penanda bahwa pengguna telah keluar dari aplikasi*/
    /*IS: Parameter Tanggal berisi tanggal rekapitulasi, parameter jumlah transaksi, jumlah transaksi belum selesai, total berat, jumlah diskon,
        total pendapatan, total pendapatan tunai, dan total pendapatan QRIS berisi informasi rekapitulasi transaksi. Array data berisi data transaksi laundry dan N menyatakan jumlah transaksi yang tersimpan*/
    /*FS: Data rekapitulasi dan seluruh data transaksi berhasil disimpan ke dalam file, kemudian pesan terima kasih ditampilkan pada layar*/

    simpanData(T, n, tanggal);
    printf("***********************************TERIMA KASIH TELAH MENGGUNAKAN ESN'S LAUNDRY APP***********************************\n");
}

// Modul Menampilkan Informasi kepada Pengguna
void informasiPilihanMenuEdit()
{
    // Procedure untuk menampilkan informasi pilihan data transaksi yang dapat diedit, yaitu Nama Pelanggan, Nomor Telepon, Jenis Layanan, Berat Cucian, dan Metode Pembayaran
    // IS: Program telah berjalan dan siap menampilkan informasi pilihan data yang ingin diedit
    // FS: Informasi pilihan data yang dapat telah diedit ditampilkan pada layar

    printf("[ PILIH DATA YANG INGIN DIEDIT ]\n[ (1) Nama Pelanggan           ]\n[ (2) Nomor Telepon            ]\n[ (3) Jenis Layanan            ]\n[ (4) Berat Cucian             ]\n[ (5) Metode Pembayaran        ]\n");
}

void informasiJenisLayanan()
{
    // Procedure untuk menampilkan informasi pilihan jenis layanan laundry, yaitu Cuci Kering, Cuci Setrika, dan Express
    // IS: Program telah berjalan dan siap menampilkan informasi jenis layanan
    // FS: Informasi pilihan jenis layanan laundry ditampilkan pada layar

    printf("[ PILIHAN JENIS LAYANAN ]\n[ (1) Cuci Kering       ]\n[ (2) Cuci Setrika      ]\n[ (3) Express           ]\n");
}

void informasiMetodePembayaran()
{
    // Procedure untuk menampilkan informasi pilihan metode pembayaran, yaitu Tunai dan QRIS
    // IS: Program telah berjalan dan siap menampilkan informasi metode pembayaran
    // FS: Informasi pilihan metode pembayaran ditampilkan pada layar

    printf("[ METODE PEMBAYARAN ]\n[ (1) Tunai         ]\n[ (2) QRIS          ]\n");
}

// Modul Input, ID, & Validasi
char *generateID(int n)
{
    // Fungsi untuk mengembalikan ID transaksi laundry dalam bentuk string dengan format huruf L diikuti tiga digit angka berdasarkan jumlah transaksi

    static char ID[5];
    // membuat array ID yang masa hidupnya tetap berlangsung, meskipun fungsi generateID telah selesai dijalankan.

    sprintf(ID, "L%03d", n);
    // memformat banyakTransaksi menjadi string dengan format L diikuti 3 digit angka, kemudian menyimpan hasilnya ke dalam array ID.

    return ID;
    // mengembalikan alamat elemen pertama array ID (pointer ke char), kepada modul pemanggil.
}

bool validID(char PilihID[100])
{
    // Fungsi untuk mengembalikan nilai true jika ID transaksi memenuhi format satu huruf kapital L diikuti tiga digit angka,
    // serta false jika tidak memenuhi format tersebut

    PilihID[strcspn(PilihID, "\n")] = '\0';

    if (strlen(PilihID) != 4)
    {
        return false;
    }

    if (PilihID[0] != 'L')
    {
        return false;
    }

    for (int i = 1; i < 4; i++)
    {
        if (PilihID[i] < '0' || PilihID[i] > '9')
        {
            return false;
        }
    }

    return true;
}

void inputID(char IDDipilih[100]) {
// Prosedur untuk menerima input ID pelanggan yang ingin diedit dan melakukan validasi agar ID sesuai dengan format satu huruf 'L' diikuti tiga digit angka.
// IS: Variabel IDDipilih telah dialokasikan untuk menampung ID pelanggan yang ingin diedit.
// FS: ID pelanggan yang valid sesuai format telah tersimpan pada variabel IDDipilih.

     bool validasi = false;

     while (!validasi) {
         printf("ID PELANGGAN YANG INGIN DIEDIT = ");
         fgets(IDDipilih, 100, stdin);
         validasi = validID(IDDipilih);
        
         if (!validasi){
             printf("\033[2K"); //untuk menghapus pesan kesalahan jika ada
             printf("*ID pelanggan yang dimasukkan harus berawalan 'L' dan diikuti 3 digit angka, contoh 'L001'");
             printf("\033[1A\r\033[2K"); //naik i baris, lalu menghapus hasil inputan sebelumnya, sehingga tampilan menjadi lebih bersih
        }
     }
 }

void inputPilihanMenu(int *PilihanMenu)
{
    // Procedure untuk menerima input pilihan menu dari pengguna dan melakukan validasi agar input berupa bilangan bulat antara 1 sampai 8
    // IS: Variabel Menu telah dialokasikan untuk menampung pilihan menu pengguna
    // FS: Nilai pilihan menu yang valid (1–8) tersimpan pada variabel Menu

    bool validasi = false;
    int hasilScan;              // untuk menampung keberhasilan scanf
    char karakterBuffer;        // untuk menampung karakter yang diambil getchar
    printf("\033[3A\r\033[2K"); // kursor naik 3 baris, kepentingan antarmuka

    while (!validasi)
    {
        printf("Pilih Menu (1-8): ");
        hasilScan = scanf("%d", PilihanMenu);

        if (hasilScan == 1)
        {
            int karakterBuffer;
            while ((karakterBuffer = getchar()) != '\n' && karakterBuffer != EOF)
            {
                if (karakterBuffer != ' ' && karakterBuffer != '\t')
                {
                    hasilScan = 0;
                }
            }
        }
        else
        {
            while ((karakterBuffer = getchar()) != '\n' && karakterBuffer != EOF)
                ;
        }

        validasi = validasiPilihanMenu(hasilScan, hasilScan == 1 ? *PilihanMenu : 0);

        if (!validasi)
        {
            if (hasilScan != 1)
            {
                printf("\033[2K"); // menghapus pesan kesalahan yang sebelumnya ada, jika tidak ada ini, akan muncul output "input harus berupa angka! ai 8!"
                printf("*input harus berupa angka!\n");
            }
            else
            {
                printf("\033[2K");
                printf("*pilihan menu hanya 1 sampai 8!\n");
            }

            printf("\033[2A\r\033[2K");
        }
        else
        {
            printf("\033[2B\r"); // jika input telah berhasil, kursor berpindah ke paling bawah sehingga tidak akan memengaruhi tampilan selanjutnya
        }
    }
}

bool validasiPilihanMenu(int keberhasilanInput, int PilihanMenu)
{
    // Fungsi untuk mengembalikan nilai true jika input berhasil dibaca dan pilihan menu berada pada rentang 1 sampai 8
    //  serta false jika tidak memenuhi ketentuan tersebut

    if (keberhasilanInput != 1)
    {
        return false;
    }
    if (PilihanMenu < 1 || PilihanMenu > 8)
    {
        return false;
    }
    return true;
}

void inputDataPelanggan(char nama[], char noTlpn[], int *jenisLayanan, float *berat, int *metodePembayaran, int *kodeLayanan, int *kodeMetodePembayaran, int *keberhasilanInput)
{
    int hasilScan;
    char input[32];
    char karakterPertama;
    bool validasi = false;

    // Procedure untuk menerima input data pelanggan berupa nama, nomor telepon, jenis layanan, berat cucian, dan metode pembayaran, serta melakukan validasi agar input sesuai dengan ketentuan yang berlaku
    // IS: Variabel nama, noTlpn, jenisLayanan, berat, dan metodePembayaran telah dialokasikan untuk menampung data pelanggan
    // FS: Nilai data pelanggan yang valid tersimpan pada variabel nama, noTlpn, jenisLayanan, berat, dan metodePembayaran

    inputNamaPelanggan(nama);
    inputNomorTelepon(noTlpn);
    inputJenisLayanan(jenisLayanan, kodeLayanan);
    inputBeratCucian(berat);
    while (!validasi)
    {
        informasiMetodePembayaran();
        printf("PILIH METODE PEMBAYARAN (1-2) = ");

        if (fgets(input, sizeof(input), stdin) == NULL)
        {
            fprintf(stderr, "Gagal membaca input metode pembayaran.\n");
            exit(EXIT_FAILURE);
        }

        if (sscanf(input, " %c", &karakterPertama) == EOF)
        {
            printf("*pilihan metode pembayaran hanya 1 atau 2!\n");
        }
        else
        {
            hasilScan = sscanf(input, "%d", metodePembayaran);
            if (hasilScan != 1)
            {
                printf("*input harus berupa angka!\n");
            }
            else if (!validPembayaran(hasilScan, *metodePembayaran))
            {
                printf("*pilihan metode pembayaran hanya 1 atau 2!\n");
            }
            else
            {
                validasi = true;
            }
        }
    }

    *keberhasilanInput = hasilScan;
    *kodeMetodePembayaran = *metodePembayaran;
}

void inputNamaPelanggan(char nama[])
{
    // Procedure untuk menerima input nama pelanggan dan melakukan validasi agar nama tidak kosong (tidak hanya berisi spasi, tab, atau newline)
    // IS: Variabel nama telah dialokasikan untuk menampung nama pelanggan
    // FS: Nilai nama pelanggan yang valid tersimpan pada variabel nama

    bool validasi = false;

    while (!validasi)
    {
        printf("NAMA PELANGGAN = ");
        fgets(nama, 100, stdin);
        nama[strcspn(nama, "\r\n")] = '\0';
        validasi = validNama(nama);

        if (!validasi)
        {
            printf("*nama pelanggan tidak boleh kosong!\n");
        } else {
            printf("\033[2B\r"); // jika input telah berhasil, kursor berpindah ke paling bawah sehingga tidak akan memengaruhi tampilan selanjutnya
        }
    }
}

void inputNomorTelepon(char noTlpn[])
{
    // Procedure untuk menerima input nomor telepon pelanggan dan melakukan validasi agar nomor telepon memiliki panjang antara 11 sampai 13 digit, serta diawali dengan angka 0 dan 8
    // IS: Variabel noTlpn telah dialokasikan untuk menampung nomor telepon pelanggan
    // FS: Nilai nomor telepon pelanggan yang valid tersimpan pada variabel noTlpn

    bool validasi = false;

    while (!validasi)
    {
        printf("NOMOR TELEPON = ");
        fgets(noTlpn, 14, stdin);
        noTlpn[strcspn(noTlpn, "\r\n")] = '\0';
        validasi = validNomor(noTlpn);

        if (!validasi)
        {
            printf("*nomor telepon harus terdiri dari  11-13 digit angka!\n");
        } else {
            printf("\033[2B\r"); // jika input telah berhasil, kursor berpindah ke paling bawah sehingga tidak akan memengaruhi tampilan selanjutnya
        }
    }
}

void inputJenisLayanan(int *jenisLayanan, int *kodeLayanan)
{
    // Procedure untuk menerima input jenis layanan laundry dan melakukan validasi agar input berupa bilangan bulat antara 1 sampai 3
    // IS: Variabel jenisLayanan telah dialokasikan untuk menampung jenis layanan laundry
    // FS: Nilai jenis layanan laundry yang valid tersimpan pada variabel jenisLayanan

    bool validasi = false;
    int hasilScan;
    char input[32];
    char karakterPertama;

    while (!validasi)
    {
        informasiJenisLayanan();
        printf("PILIH JENIS LAYANAN (1-3) = ");

        if (fgets(input, sizeof(input), stdin) == NULL)
        {
            fprintf(stderr, "Gagal membaca input jenis layanan.\n");
            exit(EXIT_FAILURE);
        }

        if (sscanf(input, " %c", &karakterPertama) == EOF)
        {
            printf("*jenis layanan harus diisi 1, 2, atau 3!\n");
        }
        else
        {
            hasilScan = sscanf(input, "%d", jenisLayanan);
            if (hasilScan != 1)
            {
                printf("*input harus berupa angka!\n");
            }
            else if (!validLayanan(*jenisLayanan))
            {
                printf("*jenis layanan harus diisi 1, 2, atau 3!\n");
            }
            else
            {
                *kodeLayanan = *jenisLayanan;
                validasi = true;
            }
        }
    }
}

void inputBeratCucian(float *berat)
{
    // Procedure untuk menerima input berat cucian laundry dan melakukan validasi agar berat cucian lebih dari 0
    // IS: Variabel berat telah dialokasikan untuk menampung berat cucian laundry
    // FS: Nilai berat cucian laundry yang valid tersimpan pada variabel berat

    bool validasi = false;
    int hasilScan;
    char input[32];
    char karakterPertama;

    while (!validasi)
    {
        printf("BERAT CUCIAN (kg) = ");

        if (fgets(input, sizeof(input), stdin) == NULL)
        {
            fprintf(stderr, "Gagal membaca input berat cucian.\n");
            exit(EXIT_FAILURE);
        }

        if (sscanf(input, " %c", &karakterPertama) == EOF)
        {
            printf("*berat cucian harus lebih dari 0 kg!\n");
        }
        else
        {
            hasilScan = sscanf(input, "%f", berat);
            if (hasilScan != 1)
            {
                printf("*input harus berupa angka!\n");
            }
            else if (!validBerat(*berat))
            {
                printf("*berat cucian harus lebih dari 0 kg!\n");
            }
            else
            {
                validasi = true;
            }
        }
    }
}

bool validNama(const char nama[])
{

    // Fungsi untuk mengembalikan nilai true jika nama pelanggan tidak kosong (tidak hanya berisi spasi, tab, atau newline),
    // serta false jika nama pelanggan kosong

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

bool validNomor(const char noTlpn[]) 
{
    // Fungsi untuk mengembalikan nilai true jika nomor telepon pelanggan memiliki panjang antara 11 sampai 13 digit,
    // serta false jika nomor telepon pelanggan memiliki panjang kurang dari 11 digit atau lebih dari 13 digit

    if (strlen(noTlpn) != 11 && strlen(noTlpn) != 12 && strlen(noTlpn) != 13)
    {
        return false;
    }

    if (noTlpn[0] != '0')
    {
        return false;
    }

    if (noTlpn[1] != '8')
    {
        return false;
    }

    return true;
}

bool validLayanan(int kodeLayanan)
{
    // Fungsi untuk mengembalikan nilai true jika kode layanan berada pada rentang 1 sampai 3,
    // serta false jika kode layanan berada di luar rentang tersebut atau kosong

    if (kodeLayanan >= 1 && kodeLayanan <= 3)
    {
        return true;
    }
    else
    {
        return false;
    }
}

bool validBerat(float berat) 
{
    // Fungsi untuk mengembalikan nilai true jika berat cucian lebih dari 0,
    // serta false jika berat cucian kurang dari atau sama dengan 0

    return (berat > 0);
}

bool validPembayaran(int keberhasilanInput, int kodePembayaran)
{
    // Fungsi untuk mengembalikan nilai true jika input berhasil dibaca dan kode pembayaran bernilai 1 atau 2,
    // serta false jika tidak memenuhi ketentuan tersebut

    if (keberhasilanInput != 1)
    {
        return false;
    }

    if (kodePembayaran == 1 || kodePembayaran == 2)
    {
        return true;
    }

    return false;
}

// Modul Layanan & Perhitungan Biaya
const char *getNamaLayanan(int kodeLayanan)
{
    switch (kodeLayanan)
    {
    case 1:
        return "Cuci Kering";

    case 2:
        return "Cuci Setrika";

    case 3:
        return "Express";

    default:
        return "Tidak Valid";
    }
}

int getTarifLayanan(int kodeLayanan)
{
    // Fungsi untuk mengembalikan tarif layanan laundry dalam bentuk integer berdasarkan kode layanan yang diterima sebagai parameter

    switch (kodeLayanan)
    {
    case 1:
        return 5000;

    case 2:
        return 7000;

    case 3:
        return 10000;

    default:
        return 0;
    }
}

char *getMetodePembayaran(int kodePembayaran)
{
    switch (kodePembayaran)
    {
    case 1:
        return "Tunai";

    case 2:
        return "QRIS";

    default:
        return "Tidak Valid";
    }
}

float biayaAwal(float berat, int tarif)
{
    // Fungsi untuk mengembalikan biaya awal cucian laundry dalam bentuk float berdasarkan berat cucian dan tarif layanan yang diterima sebagai parameter
    return (float)(berat * tarif);
}

float biayaAkhir(float berat, float biayaAwal)
{
    if (berat > 5.0)
    {
        return (float)(biayaAwal * 0.9); // Diskon 10% untuk berat > 5 kg
    }
    else
    {
        return biayaAwal; // Tidak ada diskon
    }
}

// Modul Rekapitulasi / Agregasi
int jumlahTransaksi(int n)
{
    return n;
}

float hitungTotalBerat(Transaksi T[], int n)
{
    float totalBerat = 0.0;

    for (int i = 0; i < n; i++)
    {
        totalBerat += T[i].berat;
    }

    return totalBerat;
}

int hitungTransaksiBelumSelesai(Transaksi T[], int n)
{
    int jumlah = 0;

    for (int i = 0; i < n; i++)
    {
        if (strcmp(T[i].status, "Belum Diproses") == 0)
        {
            jumlah++;
        }
    }

    return jumlah;
}

int hitungTransaksiDiskon(Transaksi T[], int n)
{
    int jumlah = 0;
    for (int i = 0; i < n; i++)
    {
        if (T[i].berat > 5.0)
        {
            jumlah++;
        }
    }
    return jumlah;
}

float hitungPendapatan(Transaksi T[], int n)
{
    // Fungsi untuk mengembalikan total pendapatan dari seluruh transaksi
    //  berdasarkan penjumlahan atribut biayaAkhir pada setiap elemen array T

    int total = 0;

    for (int i = 0; i < n; i++)
    {
        total += T[i].biayaAkhir;
    }

    return total;
}

float hitungPendapatanTunai(Transaksi T[], int n)
{
    int total = 0;

    for (int i = 0; i < n; i++)
    {
        if (strcmp(T[i].metodePembayaran, "Tunai") == 0)
        {
            total += T[i].biayaAkhir;
        }
    }

    return total;
}

float hitungPendapatanQRIS(Transaksi T[], int n)
{
    // Fungsi untuk mengembalikan total pendapatan dari seluruh transaksi yang menggunakan metode pembayaran QRIS
    //  berdasarkan penjumlahan atribut biayaAkhir pada setiap transaksi yang memenuhi kriteria

    int total = 0;

    for (int i = 0; i < n; i++)
    {
        if (strcmp(T[i].metodePembayaran, "QRIS") == 0)
        {
            total += T[i].biayaAkhir;
        }
    }

    return total;
}

// Modul Tampilan Antarmuka
void showHeaderTabel()
{
    // Procedure untuk menampilkan header tabel data transaksi laundry yang terdiri atas ID, Nama, Nomor Telepon, Layanan, Berat, Biaya, Metode Pembayaran, dan Status
    // IS: Program telah berjalan dan siap menampilkan header tabel
    // FS: Header tabel data transaksi laundry ditampilkan pada layar
    printf("----------------------------------------------------------------------------------------------------------------------\n");
    printf("ID     Nama                 Nomor Telepon   Layanan        Berat     Biaya        Metode Pembayaran    Status\n");
    printf("----------------------------------------------------------------------------------------------------------------------\n");
}

void tampilkanDasboard(int *pilihanMenu)
{
    // Procedure untuk menampilkan dashboard ESN'S LAUNDRY beserta pilihan menu utama dan memanggil procedure inputPilihanMenu untuk menerima pilihan menu dari pengguna
    // IS: Program telah berjalan dan variabel pilihanMenu telah dialokasikan untuk menampung pilihan menu pengguna
    // FS: Dashboard dan pilihan menu ditampilkan pada layar serta pilihan menu yang valid tersimpan pada variabel pilihanMenu

    printf("======================================================================================================================\n");
    printf("////////////////////////////////////////////////////ESN'S LAUNDRY/////////////////////////////////////////////////////\n");
    printf("======================================================================================================================\n\n");

    printf("MENU :\n");
    printf("1. Menu Utama\n");
    printf("2. Tambahkan Transaksi\n");
    printf("3. Edit Data Transaksi\n");
    printf("4. Update Status Cucian\n");
    printf("5. Urutkan Transaksi Berdasarkan Layanan\n");
    printf("6. Lihat Transaksi yang Belum Diproses\n");
    printf("7. Rekapitulasi Transaksi\n");
    printf("8. Exit\n\n\n\n");

    printf("~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n");

    inputPilihanMenu(pilihanMenu);
}

void printTransaksi(Transaksi T[], int n)
{
    // Procedure untuk menampilkan seluruh data transaksi laundry dalam bentuk tabel,
    //  meliputi ID, nama pelanggan, nomor telepon, jenis layanan, berat cucian, biaya akhir, metode pembayaran, dan status transaksi dengan pengaturan jarak antarkolom
    // IS: Array T berisi data transaksi laundry dan banyakData menyatakan jumlah data transaksi yang akan ditampilkan
    // FS: Seluruh data transaksi laundry ditampilkan pada layar dalam bentuk tabel dengan format kolom yang telah disesuaikan

    int banyakSpasi;
    int angka; // untuk menyimpan nilai T[i].biayaAkhir supaya tidak mengubah data di array setelah dilakukan operasi

    for (int i = 0; i < n; i++)
    {
        printf("%s   ", T[i].ID);

        printf("%s", T[i].nama);
        banyakSpasi = 21 - strlen(T[i].nama);
        printf("%*s", banyakSpasi, " ");

        printf("%s", T[i].noTlpn);
        banyakSpasi = 16 - strlen(T[i].noTlpn);
        printf("%*s", banyakSpasi, " ");

        printf("%s", T[i].layanan);
        banyakSpasi = 15 - strlen(T[i].layanan);
        printf("%*s", banyakSpasi, " ");

        printf("%.2f kg      ", T[i].berat);

        printf("Rp%.0f", T[i].biayaAkhir);
        banyakSpasi = 11;
        angka = (int)T[i].biayaAkhir;
        do
        {
            angka = angka / 10;
            banyakSpasi--;
        } while (angka != 0);
        printf("%*s", banyakSpasi, " ");

        printf("%s", T[i].metodePembayaran);
        banyakSpasi = 21 - strlen(T[i].metodePembayaran);
        printf("%*s", banyakSpasi, " ");

        printf("%s\n", T[i].status);
    }
}

void printLayanan(Transaksi T[], int n, int kodeLayanan)
{
    // Procedure untuk menampilkan data transaksi laundry berdasarkan jenis layanan yang dipilih pengguna, yaitu Cuci Kering, Cuci Setrika, atau Express,
    // dalam bentuk tabel yang memuat seluruh atribut transaksi
    // IS: Array T berisi data transaksi laundry, n menyatakan jumlah data transaksi yang akan diperiksa, dan kodeLayanan berisi kode jenis layanan yang akan ditampilkan (1–3)
    // FS: Seluruh data transaksi dengan jenis layanan yang sesuai dengan pilihan pengguna ditampilkan pada layar dalam bentuk tabel dengan format kolom yang telah disesuaikan

    int banyakSpasi;
    int angka; // untuk menyimpan nilai data[i].biayaAkhir supaya tidak mengubah data di array setelah dilakukan operasi
    char pilihLayanan[13];

    if (kodeLayanan == 1)
    {
        strcpy(pilihLayanan, "Cuci Kering");
    }
    else if (kodeLayanan == 2)
    {
        strcpy(pilihLayanan, "Cuci Setrika");
    }
    else
    {
        strcpy(pilihLayanan, "Express");
    } // kondisi ini untuk mengonversi pilihan 1,2, dan 3 ke jenis layanannya

    for (int i = 0; i < n; i++)
    {
        if (strcmp(T[i].layanan, pilihLayanan) == 0)
        {
            printf("%s   ", T[i].ID);

            printf("%s", T[i].nama);
            banyakSpasi = 21 - strlen(T[i].nama);
            printf("%*s", banyakSpasi, " ");

            printf("%s", T[i].noTlpn);
            banyakSpasi = 16 - strlen(T[i].noTlpn);
            printf("%*s", banyakSpasi, " ");

            printf("%s", T[i].layanan);
            banyakSpasi = 15 - strlen(T[i].layanan);
            printf("%*s", banyakSpasi, " ");

            printf("%.2f kg      ", T[i].berat);

            printf("Rp%.0f", T[i].biayaAkhir);
            banyakSpasi = 11;
            angka = (int)T[i].biayaAkhir;
            do
            {
                angka = angka / 10;
                banyakSpasi--;
            } while (angka != 0);
            printf("%*s", banyakSpasi, " ");

            printf("%s", T[i].metodePembayaran);
            banyakSpasi = 21 - strlen(T[i].metodePembayaran);
            printf("%*s", banyakSpasi, " ");

            printf("%s\n", T[i].status);
        }
    }
}

void printRekap(Tanggal tanggal,
                int JumlahTransaksi,
                int JumlahTransaksiBelumSelesai,
                float TotalBerat,
                int JumlahTransaksiDiskon,
                float TotalPendapatan,
                float TotalPendapatanTunai,
                float TotalPendapatanQRIS)
{
    /*Procedure untuk menampilkan laporan rekapitulasi transaksi laundry berdasarkan tanggal tertentu, meliputi jumlah transaksi, jumlah transaksi yang belum selesai,
    total berat cucian, jumlah transaksi yang mendapatkan diskon, total pendapatan, total pendapatan tunai, dan total pendapatan QRIS*/
    /*IS: Parameter Tanggal berisi informasi tanggal rekapitulasi, sedangkan parameter lainnya berisi data hasil perhitungan rekapitulasi transaksi laundry*/
    /*FS: Laporan rekapitulasi transaksi laundry berdasarkan tanggal yang ditentukan ditampilkan pada layar*/

    printf("**********************************************************************************************************************\n");
    printf("-------------------------------------------REKAPITULASI TANGGAL %s-%s-%s--------------------------------------------\n", tanggal.hari, tanggal.bulan, tanggal.tahun);
    printf("**********************************************************************************************************************\n");

    printf("JUMLAH TRANSAKSI = %d\n", JumlahTransaksi);
    printf("JUMLAH TRANSAKSI YANG BELUM SELESAI = %d\n", JumlahTransaksiBelumSelesai);
    printf("TOTAL BERAT CUCIAN = %.2f kg\n", TotalBerat);
    printf("JUMLAH TRANSAKSI DISKON = %d\n", JumlahTransaksiDiskon);
    printf("TOTAL PENDAPATAN = Rp%.0f\n", TotalPendapatan);
    printf("TOTAL PENDAPATAN TUNAI = Rp%.0f\n", TotalPendapatanTunai);
    printf("TOTAL PENDAPATAN QRIS = %.0f\n", TotalPendapatanQRIS);
}

void printTransaksiBelumDiproses(Transaksi T[], int n)
{
    // Procedure untuk menampilkan data transaksi laundry yang memiliki status "Belum Diproses" dalam bentuk tabel,
    // meliputi ID, nama pelanggan, nomor telepon, jenis layanan, berat cucian, biaya akhir, metode pembayaran, dan status transaksi
    // IS: Array T berisi data transaksi laundry dan banyakData menyatakan jumlah data transaksi yang akan diperiksa
    // FS: Seluruh data transaksi dengan status "Belum Diproses" ditampilkan pada layar dalam bentuk tabel dengan format kolom yang telah disesuaikan

    int banyakSpasi;
    int angka; // untuk menyimpan nila data[i].biayaAkhir supaya tidak mengubah data di array setelah dilakukan operasi

    for (int i = 0; i < n; i++)
    {
        if (strcmp(T[i].status, "Belum Diproses") == 0)
        {
            printf("%s   ", T[i].ID);

            printf("%s", T[i].nama);
            banyakSpasi = 21 - strlen(T[i].nama);
            printf("%*s", banyakSpasi, " ");

            printf("%s", T[i].noTlpn);
            banyakSpasi = 16 - strlen(T[i].noTlpn);
            printf("%*s", banyakSpasi, " ");

            printf("%s", T[i].layanan);
            banyakSpasi = 15 - strlen(T[i].layanan);
            printf("%*s", banyakSpasi, " ");

            printf("%.2f kg      ", T[i].berat);

            printf("Rp%.0f", T[i].biayaAkhir);
            banyakSpasi = 11;
            angka = (int)T[i].biayaAkhir;
            do
            {
                angka = angka / 10;
                banyakSpasi--;
            } while (angka != 0);
            printf("%*s", banyakSpasi, " ");

            printf("%s", T[i].metodePembayaran);
            banyakSpasi = 21 - strlen(T[i].metodePembayaran);
            printf("%*s", banyakSpasi, " ");

            printf("%s\n", T[i].status);
        }
    }
}