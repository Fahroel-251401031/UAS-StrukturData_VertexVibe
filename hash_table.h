#ifndef HASH_TABLE_H
#define HASH_TABLE_H

#include "paket.h"

struct PaketNode {            // node chaining
    Paket data;
    PaketNode* next;
};

void initHashPaket();
int hashInt(int id);
void simpanPaket(const Paket& p);
PaketNode* cariPaketHash(int id);   // nullptr jika tidak ada
void menuCariId();                  // Fitur 2

#endif
