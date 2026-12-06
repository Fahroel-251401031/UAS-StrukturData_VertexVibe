// ============================================================
//  FastTrack Logistics - UAS Struktur Data (Versi A)
//  File ini hanya berisi menu utama. Logika tiap fitur ada di
//  modul masing-masing (lihat README).
// ============================================================
#include <iostream>
#include "paket.h"
#include "hash_table.h"
#include "sorting.h"
#include "searching.h"
#include "manifest.h"
#include "graph.h"
using namespace std;

int main() {
    initHashPaket();
    initHashTrx();
    isiDataPaket();
    isiGraf();

    int pil;
    do {
        cout << "\n=========== FASTTRACK LOGISTICS ===========\n"
             << "1. Urutkan daftar paket (Sorting)\n"
             << "2. Cari paket berdasarkan ID (Hash)\n"
             << "3. Cari paket berdasarkan nama/kategori/biaya (Searching)\n"
             << "4. Manifest & riwayat pengiriman\n"
             << "5. Penelusuran jaringan cabang (BFS & DFS)\n"
             << "6. Rute terpendek & ongkos kirim\n"
             << "7. Jalur distribusi utama (MST)\n"
             << "0. Keluar\n";
        pil = bacaInt("Pilih menu: ");
        switch (pil) {
            case 1: menuSorting(); break;
            case 2: menuCariId(); break;
            case 3: menuSearching(); break;
            case 4: menuManifest(); break;
            case 5: menuTraversal(); break;
            case 6: menuShortestPath(); break;
            case 7: menuMST(); break;
            case 0: cout << "Terima kasih!\n"; break;
            default: cout << "Menu tidak valid.\n";
        }
    } while (pil != 0);
    return 0;
}
