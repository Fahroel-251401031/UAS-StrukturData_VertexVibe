#include "hash_table.h"
#include <iostream>
using namespace std;

static PaketNode* tabel[HASH_SIZE];

void initHashPaket() {
    for (int i = 0; i < HASH_SIZE; i++) tabel[i] = nullptr;
}

int hashInt(int id) { return id % HASH_SIZE; }

void simpanPaket(const Paket& p) {
    int idx = hashInt(p.id);
    tabel[idx] = new PaketNode{p, tabel[idx]};   // insert di depan chain
}

PaketNode* cariPaketHash(int id) {
    PaketNode* cur = tabel[hashInt(id)];
    while (cur != nullptr) {
        if (cur->data.id == id) return cur;
        cur = cur->next;
    }
    return nullptr;
}

void menuCariId() {
    int id = bacaInt("\nMasukkan ID Paket: ");
    PaketNode* p = cariPaketHash(id);
    if (p == nullptr) { cout << "Paket dengan ID " << id << " tidak ditemukan.\n"; return; }
    cout << "Paket ditemukan (bucket hash: " << hashInt(id) << ")\n";
    cout << "  ID       : " << p->data.id << endl;
    cout << "  Nama     : " << p->data.nama << endl;
    cout << "  Kategori : " << p->data.kategori << endl;
    cout << "  Biaya    : " << rp(p->data.biaya) << endl;
}
