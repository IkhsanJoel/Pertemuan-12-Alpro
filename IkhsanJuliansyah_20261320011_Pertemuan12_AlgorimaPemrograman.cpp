#include <iostream>
#include <limits>
using namespace std;

// Kapasitas maksimal transaksi
const int MAX = 100;

// Variabel global
int saldo = 0;
int totalPemasukan = 0;
int totalPengeluaran = 0;

// Array riwayat transaksi
int riwayatUang[MAX];
char jenisTransaksi[MAX];
int jumlahTransaksi = 0;

// Fungsi validasi input angka
int inputAngka() {
    int angka;

    while (!(cin >> angka)) {
        cout << "Input harus berupa angka! Coba lagi: ";

        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    return angka;
}

// Fungsi menampilkan saldo
void tampilSaldo() {
    cout << "\nSisa saldo: Rp" << saldo << endl;
}

// Fungsi menambah pemasukan
void tambahPemasukan() {
    int uang;

    if (jumlahTransaksi >= MAX) {
        cout << "Riwayat transaksi sudah penuh!\n";
        return;
    }

    cout << "\nMasukkan pemasukan: Rp";
    uang = inputAngka();

    if (uang > 0) {
        saldo += uang;
        totalPemasukan += uang;

        riwayatUang[jumlahTransaksi] = uang;
        jenisTransaksi[jumlahTransaksi] = 'P';
        jumlahTransaksi++;

        cout << "Pemasukan berhasil dicatat!\n";
    } else {
        cout << "Jumlah pemasukan tidak valid!\n";
    }
}

// Fungsi mencatat pengeluaran
void tambahPengeluaran() {
    int uang;

    if (jumlahTransaksi >= MAX) {
        cout << "Riwayat transaksi sudah penuh!\n";
        return;
    }

    cout << "\nMasukkan pengeluaran: Rp";
    uang = inputAngka();

    if (uang > 0 && uang <= saldo) {
        saldo -= uang;
        totalPengeluaran += uang;

        riwayatUang[jumlahTransaksi] = uang;
        jenisTransaksi[jumlahTransaksi] = 'K';
        jumlahTransaksi++;

        cout << "Pengeluaran berhasil dicatat!\n";
    } else {
        cout << "Saldo tidak cukup atau jumlah tidak valid!\n";
    }
}

// Fungsi menampilkan riwayat
void tampilRiwayat() {
    cout << "\n===== RIWAYAT TRANSAKSI =====\n";

    if (jumlahTransaksi == 0) {
        cout << "Belum ada transaksi.\n";
    } else {
        for (int i = 0; i < jumlahTransaksi; i++) {

            cout << i + 1 << ". ";

            if (jenisTransaksi[i] == 'P') {
                cout << "Pemasukan: ";
            } else {
                cout << "Pengeluaran: ";
            }

            cout << "Rp" << riwayatUang[i] << endl;
        }
    }
}

// Fungsi menampilkan laporan
void tampilLaporan() {
    cout << "\n===== LAPORAN KEUANGAN =====\n";

    cout << "Saldo saat ini       : Rp" << saldo << endl;
    cout << "Total pemasukan      : Rp" << totalPemasukan << endl;
    cout << "Total pengeluaran    : Rp" << totalPengeluaran << endl;

    tampilRiwayat();
}

int main() {
    int pilihan;

    cout << "=================================\n";
    cout << "      MONEY TRACKER ANAK KOS\n";
    cout << "=================================\n";

    cout << "Masukkan saldo awal: Rp";
    saldo = inputAngka();

    if (saldo < 0) {
        cout << "Saldo awal tidak valid!\n";
        return 0;
    }

    do {
        cout << "\n========== MENU UTAMA ==========\n";
        cout << "1. Tambah Pemasukan\n";
        cout << "2. Catat Pengeluaran\n";
        cout << "3. Lihat Saldo\n";
        cout << "4. Lihat Laporan dan Riwayat\n";
        cout << "5. Keluar\n";

        cout << "Pilih menu: ";
        pilihan = inputAngka();

        switch (pilihan) {
            case 1:
                tambahPemasukan();
                break;

            case 2:
                tambahPengeluaran();
                break;

            case 3:
                tampilSaldo();
                break;

            case 4:
                tampilLaporan();
                break;

            case 5:
                cout << "\nTerima kasih telah menggunakan program!\n";
                break;

            default:
                cout << "\nPilihan menu tidak tersedia!\n";
        }

    } while (pilihan != 5);

    return 0;
}
