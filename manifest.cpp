#include "manifest.h"
#include "paket.h"
#include "hash_table.h"
#include <iostream>
using namespace std;

const int MAX_MANIFEST = 20;
const int MAX_TRX = 100;

struct Transaksi {
    string id;                       // contoh: TRX001
    int jumlah;
    int idPaket[MAX_MANIFEST];
    long total;
};

struct TrxNode {                     // node chaining hash transaksi
    Transaksi data;
    TrxNode* next;
};

static TrxNode* tabelTrx[HASH_SIZE];
static int manifest[MAX_MANIFEST];   // berisi ID paket
static int jumlahManifest = 0;
static string daftarIdTrx[MAX_TRX];
static int jumlahTrx = 0;

void initHashTrx() {
    for (int i = 0; i < HASH_SIZE; i++) tabelTrx[i] = nullptr;
}

static unsigned hashString(const string& s) {
    unsigned h = 0;
    for (size_t i = 0; i < s.size(); i++) h = h * 31 + (unsigned char)s[i];
    return h % HASH_SIZE;
}

static void simpanTrx(const Transaksi& t) {
    unsigned idx = hashString(t.id);
    tabelTrx[idx] = new TrxNode{t, tabelTrx[idx]};
}

static TrxNode* cariTrx(const string& id) {
    TrxNode* cur = tabelTrx[hashString(id)];
    while (cur != nullptr) {
        if (cur->data.id == id) return cur;
        cur = cur->next;
    }
    return nullptr;
}

static int cariDiManifest(int id) {
    for (int i = 0; i < jumlahManifest; i++) if (manifest[i] == id) return i;
    return -1;
}

static void tampilManifest() {
    if (jumlahManifest == 0) { cout << "Manifest kosong.\n"; return; }
    long total = 0;
    tampilHeader();
    for (int i = 0; i < jumlahManifest; i++) {
        PaketNode* p = cariPaketHash(manifest[i]);
        tampilBaris(p->data);
        total += p->data.biaya;
    }
    cout << string(66, '-') << endl;
    cout << "Jumlah paket: " << jumlahManifest << " | Total biaya: " << rp(total) << endl;
}

static void prosesPengiriman() {
    if (jumlahManifest == 0) { cout << "Manifest kosong, tidak ada yang diproses.\n"; return; }
    if (jumlahTrx >= MAX_TRX) { cout << "Kapasitas riwayat penuh.\n"; return; }
    Transaksi t;
    string nomor = to_string(jumlahTrx + 1);
    while (nomor.size() < 3) nomor = "0" + nomor;
    t.id = "TRX" + nomor;
    t.jumlah = jumlahManifest;
    t.total = 0;
    for (int i = 0; i < jumlahManifest; i++) {
        t.idPaket[i] = manifest[i];
        t.total += cariPaketHash(manifest[i])->data.biaya;
    }
    simpanTrx(t);
    daftarIdTrx[jumlahTrx++] = t.id;
    jumlahManifest = 0;                          // muatan dikosongkan
    cout << "Pengiriman diproses. ID Transaksi: " << t.id
         << " | Total: " << rp(t.total) << endl;
}

static void tampilDetailTrx(const Transaksi& t) {
    cout << "ID Transaksi : " << t.id << endl;
    cout << "Jumlah Paket : " << t.jumlah << endl;
    tampilHeader();
    for (int i = 0; i < t.jumlah; i++) tampilBaris(cariPaketHash(t.idPaket[i])->data);
    cout << string(66, '-') << endl;
    cout << "Total Biaya  : " << rp(t.total) << endl;
}

void menuManifest() {
    int pil;
    do {
        cout << "\n--- MANIFEST & RIWAYAT PENGIRIMAN ---\n"
             << "1. Tambah paket ke manifest\n"
             << "2. Hapus paket dari manifest\n"
             << "3. Lihat manifest\n"
             << "4. Proses pengiriman\n"
             << "5. Detail riwayat berdasarkan ID Transaksi\n"
             << "6. Daftar semua ID Transaksi\n"
             << "0. Kembali\n";
        pil = bacaInt("Pilih: ");
        if (pil == 1) {
            int id = bacaInt("ID Paket: ");
            PaketNode* p = cariPaketHash(id);
            if (p == nullptr) cout << "Paket tidak ditemukan.\n";
            else if (cariDiManifest(id) != -1) cout << "Paket sudah ada di manifest.\n";
            else if (jumlahManifest >= MAX_MANIFEST) cout << "Manifest penuh.\n";
            else { manifest[jumlahManifest++] = id; cout << p->data.nama << " ditambahkan ke manifest.\n"; }
        } else if (pil == 2) {
            int id = bacaInt("ID Paket yang dihapus: ");
            int idx = cariDiManifest(id);
            if (idx == -1) cout << "Paket tidak ada di manifest.\n";
            else {
                for (int i = idx; i < jumlahManifest - 1; i++) manifest[i] = manifest[i + 1];
                jumlahManifest--;
                cout << "Paket dihapus dari manifest.\n";
            }
        } else if (pil == 3) tampilManifest();
        else if (pil == 4) prosesPengiriman();
        else if (pil == 5) {
            string id = toUpper(bacaLine("ID Transaksi (mis. TRX001): "));
            TrxNode* t = cariTrx(id);
            if (t == nullptr) cout << "Transaksi tidak ditemukan.\n";
            else tampilDetailTrx(t->data);
        } else if (pil == 6) {
            if (jumlahTrx == 0) cout << "Belum ada transaksi.\n";
            for (int i = 0; i < jumlahTrx; i++) cout << "- " << daftarIdTrx[i] << endl;
        } else if (pil != 0) cout << "Pilihan tidak valid.\n";
    } while (pil != 0);
}
