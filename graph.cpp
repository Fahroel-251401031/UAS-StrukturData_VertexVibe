#include "graph.h"
#include "paket.h"
#include <iostream>
using namespace std;

const int N_KOTA = 10;
const long TARIF_PER_KM = 4000;
const int INF = 1000000000;

struct Edge { int u, v, w; };

static int adj[N_KOTA][N_KOTA];   // adjacency matrix (0 = tidak ada jalur)

static void tambahEdge(int u, int v, int w) { adj[u][v] = w; adj[v][u] = w; }

void isiGraf() {
    for (int i = 0; i < N_KOTA; i++)
        for (int j = 0; j < N_KOTA; j++) adj[i][j] = 0;
    tambahEdge(0, 1, 4);  tambahEdge(0, 2, 6);  tambahEdge(0, 3, 5);
    tambahEdge(1, 4, 7);  tambahEdge(1, 5, 3);
    tambahEdge(2, 3, 2);  tambahEdge(2, 6, 8);
    tambahEdge(3, 5, 6);  tambahEdge(3, 6, 4);
    tambahEdge(4, 7, 5);  tambahEdge(4, 8, 9);
    tambahEdge(5, 7, 4);  tambahEdge(5, 9, 10);
    tambahEdge(6, 9, 3);
    tambahEdge(7, 8, 2);
    tambahEdge(8, 9, 6);
}

// ---------------- Fitur 5: BFS & DFS ----------------
static void bfs(int start) {
    bool visited[N_KOTA] = {false};
    int antrian[N_KOTA], depan = 0, belakang = 0;
    antrian[belakang++] = start;
    visited[start] = true;
    while (depan < belakang) {
        int u = antrian[depan++];
        cout << u << " ";
        for (int v = 0; v < N_KOTA; v++) {
            if (adj[u][v] != 0 && !visited[v]) {
                visited[v] = true;
                antrian[belakang++] = v;
            }
        }
    }
    cout << endl;
}

static void dfsRek(int u, bool visited[]) {
    visited[u] = true;
    cout << u << " ";
    for (int v = 0; v < N_KOTA; v++)
        if (adj[u][v] != 0 && !visited[v]) dfsRek(v, visited);
}

void menuTraversal() {
    cout << "\n--- PENELUSURAN JARINGAN CABANG (mulai Gudang Pusat / Titik 0) ---\n";
    cout << "BFS : ";
    bfs(0);
    cout << "DFS : ";
    bool visited[N_KOTA] = {false};
    dfsRek(0, visited);
    cout << endl;
}

// ---------------- Fitur 6: Shortest Path ----------------
static void cetakJalur(int parent[], int tujuan) {
    int stack[N_KOTA], top = 0;
    for (int v = tujuan; v != -1; v = parent[v]) stack[top++] = v;
    while (top > 0) {
        cout << stack[--top];
        if (top > 0) cout << " -> ";
    }
}

void menuShortestPath() {
    int tujuan = bacaInt("\nKota tujuan (1-9): ");
    if (tujuan < 1 || tujuan >= N_KOTA) { cout << "Kota tidak valid.\n"; return; }

    int dist[N_KOTA], parent[N_KOTA];
    bool selesai[N_KOTA];
    for (int i = 0; i < N_KOTA; i++) { dist[i] = INF; parent[i] = -1; selesai[i] = false; }
    dist[0] = 0;

    for (int iter = 0; iter < N_KOTA; iter++) {   // Dijkstra
        int u = -1;
        for (int i = 0; i < N_KOTA; i++)
            if (!selesai[i] && (u == -1 || dist[i] < dist[u])) u = i;
        if (u == -1 || dist[u] == INF) break;
        selesai[u] = true;
        for (int v = 0; v < N_KOTA; v++) {
            if (adj[u][v] != 0 && !selesai[v] && dist[u] + adj[u][v] < dist[v]) {
                dist[v] = dist[u] + adj[u][v];
                parent[v] = u;
            }
        }
    }

    cout << "Rute terpendek : ";
    cetakJalur(parent, tujuan);
    cout << endl;
    cout << "Jarak total    : " << dist[tujuan] << " km" << endl;
    cout << "Ongkos kirim   : " << dist[tujuan] << " km x " << rp(TARIF_PER_KM)
         << " = " << rp((long)dist[tujuan] * TARIF_PER_KM) << endl;
}

// ---------------- Fitur 7: MST (Kruskal) ----------------
static int cariInduk(int induk[], int x) {
    if (induk[x] != x) induk[x] = cariInduk(induk, induk[x]);   // path compression
    return induk[x];
}

void menuMST() {
    Edge edge[N_KOTA * N_KOTA];
    int m = 0;
    for (int i = 0; i < N_KOTA; i++)
        for (int j = i + 1; j < N_KOTA; j++)
            if (adj[i][j] != 0) edge[m++] = {i, j, adj[i][j]};

    for (int i = 1; i < m; i++) {                 // insertion sort berdasarkan bobot
        Edge key = edge[i];
        int j = i - 1;
        while (j >= 0 && edge[j].w > key.w) { edge[j + 1] = edge[j]; j--; }
        edge[j + 1] = key;
    }

    int induk[N_KOTA];
    for (int i = 0; i < N_KOTA; i++) induk[i] = i;

    cout << "\n--- JALUR DISTRIBUSI UTAMA (Minimum Spanning Tree) ---\n";
    int total = 0, dipakai = 0;
    for (int i = 0; i < m && dipakai < N_KOTA - 1; i++) {
        int a = cariInduk(induk, edge[i].u), b = cariInduk(induk, edge[i].v);
        if (a != b) {
            induk[a] = b;
            cout << "  " << edge[i].u << " - " << edge[i].v << " : " << edge[i].w << " km\n";
            total += edge[i].w;
            dipakai++;
        }
    }
    cout << "Total jarak       : " << total << " km\n";
    cout << "Biaya operasional : " << total << " km x " << rp(TARIF_PER_KM)
         << " = " << rp((long)total * TARIF_PER_KM) << endl;
}
