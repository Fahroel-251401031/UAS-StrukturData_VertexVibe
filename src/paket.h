#ifndef PAKET_H
#define PAKET_H

#include <string>

const int MAX_PAKET = 20;
const int HASH_SIZE = 11;

struct Paket {
    int id;
    std::string nama;
    std::string kategori;
    long biaya;
};

// Data paket (array utama)
extern Paket daftarPaket[MAX_PAKET];
extern int jumlahPaket;

// Utilitas umum
std::string toLower(std::string s);
std::string toUpper(std::string s);
std::string rp(long v);                          // format: Rp 45.000
int bacaInt(const std::string& prompt);
std::string bacaLine(const std::string& prompt);

// Tampilan tabel paket
void tampilHeader();
void tampilBaris(const Paket& p);
void tampilTabel(Paket a[], int n);

// Mengisi 20 data paket awal (array + hash table)
void isiDataPaket();

#endif
