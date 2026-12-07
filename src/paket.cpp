#include "paket.h"
#include "hash_table.h"
#include <iostream>
#include <iomanip>
#include <cstdlib>
using namespace std;

Paket daftarPaket[MAX_PAKET];
int jumlahPaket = 0;

string toLower(string s) {
    for (size_t i = 0; i < s.size(); i++)
        if (s[i] >= 'A' && s[i] <= 'Z') s[i] += 32;
    return s;
}

string toUpper(string s) {
    for (size_t i = 0; i < s.size(); i++)
        if (s[i] >= 'a' && s[i] <= 'z') s[i] -= 32;
    return s;
}

string rp(long v) {
    string s = to_string(v), out = "";
    int c = 0;
    for (int i = (int)s.size() - 1; i >= 0; i--) {
        out = s[i] + out;
        if (++c % 3 == 0 && i > 0) out = "." + out;
    }
    return "Rp " + out;
}

int bacaInt(const string& prompt) {
    int x;
    while (true) {
        cout << prompt;
        if (cin >> x) { cin.ignore(10000, '\n'); return x; }
        if (cin.eof()) exit(0);
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Input tidak valid, masukkan angka.\n";
    }
}

string bacaLine(const string& prompt) {
    cout << prompt;
    string s;
    if (!getline(cin, s)) exit(0);
    return s;
}

void tampilHeader() {
    cout << left << setw(6) << "ID" << setw(30) << "Nama Barang"
         << setw(13) << "Kategori" << "Biaya Dasar" << endl;
    cout << string(66, '-') << endl;
}

void tampilBaris(const Paket& p) {
    cout << left << setw(6) << p.id << setw(30) << p.nama
         << setw(13) << p.kategori << rp(p.biaya) << endl;
}

void tampilTabel(Paket a[], int n) {
    tampilHeader();
    for (int i = 0; i < n; i++) tampilBaris(a[i]);
}

static void tambahDataAwal(int id, string nama, string kat, long biaya) {
    Paket p = {id, nama, kat, biaya};
    daftarPaket[jumlahPaket++] = p;   // simpan di array
    simpanPaket(p);                   // simpan di hash table
}

void isiDataPaket() {
    tambahDataAwal(101, "Laptop Kerja 14 Inch", "Elektronik", 45000);
    tambahDataAwal(102, "Monitor LED 24 Inch", "Elektronik", 65000);
    tambahDataAwal(103, "Keyboard Mechanical", "Elektronik", 25000);
    tambahDataAwal(104, "Powerbank 20.000 mAh", "Elektronik", 20000);
    tambahDataAwal(105, "Printer Inkjet", "Elektronik", 75000);
    tambahDataAwal(106, "Berkas Kontrak Kerja", "Dokumen", 15000);
    tambahDataAwal(107, "Ijazah & Transkrip", "Dokumen", 18000);
    tambahDataAwal(108, "Sertifikat Tanah", "Dokumen", 22000);
    tambahDataAwal(109, "Buku Katalog Produk", "Dokumen", 12000);
    tambahDataAwal(110, "Dokumen Pajak Tahunan", "Dokumen", 16000);
    tambahDataAwal(111, "Jaket Denim Tebal", "Pakaian", 28000);
    tambahDataAwal(112, "Sepatu Lari Olahraga", "Pakaian", 32000);
    tambahDataAwal(113, "Kemeja Batik Lengan Panjang", "Pakaian", 18000);
    tambahDataAwal(114, "Tas Ransel Gunung", "Pakaian", 40000);
    tambahDataAwal(115, "Kaos Polos (1 Lusin)", "Pakaian", 35000);
    tambahDataAwal(116, "Kopi Biji Gayo 1 Kg", "Makanan", 24000);
    tambahDataAwal(117, "Kue Kering Lebaran", "Makanan", 30000);
    tambahDataAwal(118, "Madu Hutan Murni", "Makanan", 26000);
    tambahDataAwal(119, "Keripik Pisang Cokelat", "Makanan", 14000);
    tambahDataAwal(120, "Rendang Kemasan Vakum", "Makanan", 28000);
}
