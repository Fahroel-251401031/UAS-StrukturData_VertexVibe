#ifndef SORTING_H
#define SORTING_H

#include "paket.h"

// mode 1: kategori A-Z, biaya termurah | mode 2: kategori A-Z, biaya termahal
// mode 3: biaya termurah -> termahal   | mode 4: biaya termahal -> termurah
void insertionSort(Paket a[], int n, int mode);
void menuSorting();   // Fitur 1

#endif
