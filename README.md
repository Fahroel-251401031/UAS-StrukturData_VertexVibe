# UAS-SD — FastTrack Logistics

**Kelompok:** Vertex Vibe  
**Aplikasi:** Sistem Logistik & Ekspedisi Berbasis Terminal (*FastTrack Logistics*)

## Anggota Kelompok

| No | Nama | NIM |
| :-: | :--- | :---: |
| 1 | Restu Syafiq | `251401001` |
| 2 | Fahroel Munawar | `251401031` |
| 3 | Zwinly Panjaitan | `251401082` |
| 4 | Alfandy Foncesa Simanjorang | `251401085` |
| 5 | Lionel Hiskia Hutabarat | `251401133` |

## Deskripsi Program
**FastTrack Logistics** (Versi A) adalah aplikasi terminal (C++) untuk admin gudang
perusahaan ekspedisi: mengelola paket, membuat manifest kurir, melacak riwayat
pengiriman, dan merencanakan rute antarkota.

| No | Fitur | Struktur Data / Algoritma |
|----|-------|---------------------------|
| 1 | Urutkan paket (kategori & biaya) | Insertion Sort |
| 2 | Cari paket berdasarkan ID | Hash Table (separate chaining, `id % 11`) |
| 3 | Cari berdasarkan nama/kategori/rentang biaya | Linear Search & Binary Search |
| 4 | Manifest & riwayat transaksi | Array + Hash Table (key: ID transaksi) |
| 5 | Penelusuran jaringan cabang | BFS (queue) & DFS (rekursif) |
| 6 | Rute terpendek & ongkos (Rp 4.000/km) | Dijkstra |
| 7 | Jalur distribusi utama | Kruskal (MST) + Union-Find |

## Struktur Repository
```
UAS-StrukturData_NamaKelompok/
├── README.md
├── Makefile
├── .gitignore
└── src/
    ├── main.cpp            menu utama
    ├── paket.h / .cpp      struct Paket, data awal, utilitas (rp, input, tabel)
    ├── sorting.h / .cpp    Fitur 1
    ├── hash_table.h / .cpp Fitur 2
    ├── searching.h / .cpp  Fitur 3
    ├── manifest.h / .cpp   Fitur 4
    └── graph.h / .cpp      Fitur 5, 6, 7
```

## Cara Menjalankan
```bash
make          # kompilasi
./fasttrack   # jalankan
make clean    # hapus hasil build
```
Tanpa `make`: `g++ -std=c++11 src/*.cpp -o fasttrack`

## Video Presentasi
https://youtu.be/sm6xEGGvxPc?si=ULQcxx1iRGaB8_kv
