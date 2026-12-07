#include "searching.h"
#include "paket.h"
#include "sorting.h"
#include <iostream>
using namespace std;

static bool mengandung(const string& teks, const string& kunci) {
    return toLower(teks).find(toLower(kunci)) != string::npos;
}

static int lowerBound(Paket a[], int n, long minBiaya) {   // binary search
    int lo = 0, hi = n;
    while (lo < hi) {
        int mid = (lo + hi) / 2;
        if (a[mid].biaya < minBiaya) lo = mid + 1;
        else hi = mid;
    }
    return lo;
}

void menuSearching() {
    cout << "\n--- CARI PAKET ---\n"
         << "1. Berdasarkan nama barang / kategori (Linear Search)\n"
         << "2. Berdasarkan rentang biaya (Binary Search)\n";
    int pil = bacaInt("Pilih: ");
    if (pil == 1) {
        string kunci = bacaLine("Kata kunci: ");
        Paket hasil[MAX_PAKET];
        int n = 0;
        for (int i = 0; i < jumlahPaket; i++)
            if (mengandung(daftarPaket[i].nama, kunci) ||
                mengandung(daftarPaket[i].kategori, kunci))
                hasil[n++] = daftarPaket[i];
        if (n == 0) { cout << "Tidak ada paket yang cocok.\n"; return; }
        cout << n << " paket ditemukan:\n";
        tampilTabel(hasil, n);
    } else if (pil == 2) {
        long lo = bacaInt("Biaya minimum (Rp): ");
        long hi = bacaInt("Biaya maksimum (Rp): ");
        if (lo > hi) { long t = lo; lo = hi; hi = t; }
        Paket urut[MAX_PAKET];                // binary search butuh data terurut
        for (int i = 0; i < jumlahPaket; i++) urut[i] = daftarPaket[i];
        insertionSort(urut, jumlahPaket, 3);
        int idx = lowerBound(urut, jumlahPaket, lo);
        Paket hasil[MAX_PAKET];
        int n = 0;
        while (idx < jumlahPaket && urut[idx].biaya <= hi) hasil[n++] = urut[idx++];
        if (n == 0) { cout << "Tidak ada paket pada rentang tersebut.\n"; return; }
        cout << n << " paket ditemukan:\n";
        tampilTabel(hasil, n);
    } else cout << "Pilihan tidak valid.\n";
}
