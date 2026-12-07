#include "sorting.h"
#include <iostream>
using namespace std;

static bool harusSebelum(const Paket& a, const Paket& b, int mode) {
    if (mode == 1 || mode == 2) {
        if (a.kategori != b.kategori) return a.kategori < b.kategori;
        return (mode == 1) ? a.biaya < b.biaya : a.biaya > b.biaya;
    }
    if (mode == 3) return a.biaya < b.biaya;
    return a.biaya > b.biaya;
}

void insertionSort(Paket a[], int n, int mode) {
    for (int i = 1; i < n; i++) {
        Paket key = a[i];
        int j = i - 1;
        while (j >= 0 && harusSebelum(key, a[j], mode)) {
            a[j + 1] = a[j];
            j--;
        }
        a[j + 1] = key;
    }
}

void menuSorting() {
    cout << "\n--- URUTKAN DAFTAR PAKET ---\n"
         << "1. Kategori (A-Z), biaya termurah\n"
         << "2. Kategori (A-Z), biaya termahal\n"
         << "3. Biaya termurah -> termahal\n"
         << "4. Biaya termahal -> termurah\n";
    int mode = bacaInt("Pilih: ");
    if (mode < 1 || mode > 4) { cout << "Pilihan tidak valid.\n"; return; }
    Paket salinan[MAX_PAKET];                 // data asli tidak diubah
    for (int i = 0; i < jumlahPaket; i++) salinan[i] = daftarPaket[i];
    insertionSort(salinan, jumlahPaket, mode);
    cout << endl;
    tampilTabel(salinan, jumlahPaket);
}
