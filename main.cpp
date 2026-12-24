#include <cstdlib>
#include <limits>
#include "map.h"

// input angka dengan validasi
static int readInt(string prompt, int lo, int hi) {
    int x;
    while (true) {
        cout << prompt;
        if (cin >> x && x >= lo && x <= hi) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return x;
        }
        if (cin.eof()) exit(0);
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Masukkan angka " << lo << "-" << hi << "." << endl;
    }
}

static int chooseArea(const Graph &G, string prompt) {
    for (int i = 0; i < G.n; i++) cout << "  " << i + 1 << ". " << G.V[i].name << endl;
    return readInt(prompt, 1, G.n) - 1;
}

static void twoWay(Graph &G, int a, int b) {
    addPath(G, a, b);
    addPath(G, b, a);
}

// layout Bind yang disederhanakan
static void initMap(Graph &G) {
    createGraph(G);
    int atk = addArea(G, "Attacker Spawn");
    int aLobby = addArea(G, "A Lobby");
    int aShort = addArea(G, "A Short");
    int aBath = addArea(G, "A Bath");
    int aSite = addArea(G, "A Site");
    int bLobby = addArea(G, "B Lobby");
    int bLong = addArea(G, "B Long");
    int bShort = addArea(G, "B Short");
    int hookah = addArea(G, "Hookah");
    int bSite = addArea(G, "B Site");
    int def = addArea(G, "Defender Spawn");

    twoWay(G, atk, aLobby);
    twoWay(G, atk, bLobby);
    twoWay(G, aLobby, aShort);
    twoWay(G, aLobby, aBath);
    twoWay(G, aShort, aSite);
    twoWay(G, aBath, aSite);
    twoWay(G, bLobby, bLong);
    twoWay(G, bLobby, bShort);
    twoWay(G, bShort, hookah);
    twoWay(G, hookah, bSite);
    twoWay(G, bLong, bSite);
    twoWay(G, aSite, def);
    twoWay(G, bSite, def);

    // teleporter satu arah
    addPath(G, aShort, bShort);
    addPath(G, bLong, aLobby);
}

int main() {
    Graph G;
    Stack history;
    initMap(G);
    createStack(history);
    int pos = 0;    // mulai dari Attacker Spawn

    while (true) {
        cout << "\n=== Valorant Map Navigation (Bind) ===" << endl;
        cout << "Posisi: " << G.V[pos].name << endl;
        cout << "1. Lihat map\n2. Posisi & riwayat\n3. Pindah area\n4. Mundur\n"
             << "5. Cari rute tercepat\n6. Tutup jalur (Sage Wall)\n7. Buka/tambah jalur\n"
             << "8. Tambah area\n9. Cari area\n0. Keluar" << endl;
        int menu = readInt("Pilihan: ", 0, 9);

        if (menu == 0) break;
        if (menu == 1) {
            showMap(G);
        } else if (menu == 2) {
            showHistory(G, history, pos);
        } else if (menu == 3) {
            showNeighbors(G, pos);
            int t = chooseArea(G, "Pindah ke: ");
            if (movePlayer(G, pos, history, t))
                cout << "Sekarang di " << G.V[pos].name << "." << endl;
            else
                cout << "Tidak ada jalur langsung ke area itu." << endl;
        } else if (menu == 4) {
            goBack(G, pos, history);
        } else if (menu == 5) {
            findRoute(G, pos, chooseArea(G, "Tujuan: "));
        } else if (menu == 6) {
            int a = chooseArea(G, "Dari: ");
            showNeighbors(G, a);
            int b = chooseArea(G, "Ke: ");
            bool x = removePath(G, a, b);
            bool y = removePath(G, b, a);
            cout << (x || y ? "Jalur ditutup." : "Jalur tidak ditemukan.") << endl;
        } else if (menu == 7) {
            int a = chooseArea(G, "Dari: ");
            int b = chooseArea(G, "Ke: ");
            bool both = readInt("Dua arah? (1=ya, 0=tidak): ", 0, 1) == 1;
            bool x = addPath(G, a, b);
            bool y = both && addPath(G, b, a);
            cout << (x || y ? "Jalur dibuka." : "Jalur sudah ada atau tidak valid.") << endl;
        } else if (menu == 8) {
            string name;
            cout << "Nama area: ";
            getline(cin, name);
            if (addArea(G, name) != -1)
                cout << "Area ditambahkan. Hubungkan lewat menu 7." << endl;
            else
                cout << "Gagal: nama kosong, sudah ada, atau map penuh." << endl;
        } else if (menu == 9) {
            string name;
            cout << "Nama area: ";
            getline(cin, name);
            int id = findArea(G, name);
            if (id == -1) cout << "Area tidak ditemukan." << endl;
            else showNeighbors(G, id);
        }
    }
    return 0;
}
