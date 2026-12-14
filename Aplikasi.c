#include <stdio.h>
int biayaAwal(int jumlahCucian, int biayaPerCucian);

int biayaAkhir(int jumlahCucian, int biayaPerCucian, float diskon);

int main(){
    int berat = 3;
    int biaya = 5000;
    int sebelumDiskon = biayaAwal(berat, biaya);
    int totalBiaya;
    totalBiaya = biayaAkhir(berat, biaya, 0.1); // 10% diskon
    printf("Total Biaya: %d", totalBiaya);
    return 0;
}

int biayaAwal(int jumlahCucian, int biayaPerCucian) {
    return jumlahCucian * biayaPerCucian;
}

int biayaAkhir(int jumlahCucian, int biayaPerCucian, float diskon) {
    if (jumlahCucian <= 5) {
        return biayaAwal(jumlahCucian, biayaPerCucian);
    } else {
        int totalBiaya = biayaAwal(jumlahCucian, biayaPerCucian);
        totalBiaya -= (int)(totalBiaya * diskon); // Mengurangi diskon dari total biaya
        return totalBiaya;
    }
}