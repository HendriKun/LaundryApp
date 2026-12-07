#include <stdio.h>
int hitungBiaya(int jumlahCucian, int biayaPerCucian);

int main(){
    int berat = 3;
    int biaya = 5000;
    int totalBiaya;
    totalBiaya = hitungBiaya(berat, biaya);
    printf("Total Biaya: %d", totalBiaya);
    return 0;
}

int hitungBiaya(int jumlahCucian, int biayaPerCucian) {
    return jumlahCucian * biayaPerCucian;
}