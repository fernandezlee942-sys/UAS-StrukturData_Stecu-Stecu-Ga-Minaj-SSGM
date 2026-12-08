#include <iostream>
#include <queue>

using namespace std;

const int JUMLAH_KOTA = 10;

class Graph {
private:
    int bobot[JUMLAH_KOTA][JUMLAH_KOTA];

    void dfsDari(int kota, bool dikunjungi[], int urutan[], int &jumlah) const {
        dikunjungi[kota] = true;
        urutan[jumlah++] = kota;

        for (int tetangga = 0; tetangga < JUMLAH_KOTA; tetangga++) {
            if (bobot[kota][tetangga] > 0 && !dikunjungi[tetangga]) {
                dfsDari(tetangga, dikunjungi, urutan, jumlah);
            }
        }
    }

    void tampilkanUrutan(const char *metode, const int urutan[], int jumlah) const {
        cout << metode << ": ";
        for (int i = 0; i < jumlah; i++) {
            if (i > 0) {
                cout << " -> ";
            }
            cout << urutan[i];
        }
        cout << '\n';
    }

public:
    Graph() {
        for (int i = 0; i < JUMLAH_KOTA; i++) {
            for (int j = 0; j < JUMLAH_KOTA; j++) {
                bobot[i][j] = 0;
            }
        }
    }

    void tambahJalan(int kotaA, int kotaB, int jarak) {
        bobot[kotaA][kotaB] = jarak;
        bobot[kotaB][kotaA] = jarak;
    }

    void bfs(int mulai) const {
        bool dikunjungi[JUMLAH_KOTA] = {};
        int urutan[JUMLAH_KOTA];
        int jumlah = 0;
        queue<int> antrean;

        dikunjungi[mulai] = true;
        antrean.push(mulai);

        while (!antrean.empty()) {
            int kota = antrean.front();
            antrean.pop();
            urutan[jumlah++] = kota;

            for (int tetangga = 0; tetangga < JUMLAH_KOTA; tetangga++) {
                if (bobot[kota][tetangga] > 0 && !dikunjungi[tetangga]) {
                    dikunjungi[tetangga] = true;
                    antrean.push(tetangga);
                }
            }
        }

        tampilkanUrutan("BFS", urutan, jumlah);
    }

    void dfs(int mulai) const {
        bool dikunjungi[JUMLAH_KOTA] = {};
        int urutan[JUMLAH_KOTA];
        int jumlah = 0;

        dfsDari(mulai, dikunjungi, urutan, jumlah);
        tampilkanUrutan("DFS", urutan, jumlah);
    }
};

int main() {
    Graph graph;

    graph.tambahJalan(0, 1, 4);
    graph.tambahJalan(0, 2, 6);
    graph.tambahJalan(0, 3, 5);
    graph.tambahJalan(1, 4, 7);
    graph.tambahJalan(1, 5, 3);
    graph.tambahJalan(2, 3, 2);
    graph.tambahJalan(2, 6, 8);
    graph.tambahJalan(3, 5, 6);
    graph.tambahJalan(3, 6, 4);
    graph.tambahJalan(4, 7, 5);
    graph.tambahJalan(4, 8, 9);
    graph.tambahJalan(4, 9, 9);
    graph.tambahJalan(5, 7, 4);
    graph.tambahJalan(5, 9, 10);
    graph.tambahJalan(6, 9, 3);
    graph.tambahJalan(7, 8, 2);
    graph.tambahJalan(8, 9, 6);

    cout << "FastTrack Logistics - Penelusuran Jaringan Cabang\n";
    cout << "Gudang Pusat: titik 0\n";
    cout << "Urutan tetangga diproses dari nomor titik terkecil.\n\n";
    cout << "1. BFS\n";
    cout << "2. DFS\n";
    cout << "3. BFS dan DFS\n";
    cout << "Pilih: ";

    int pilihan;
    if (!(cin >> pilihan)) {
        cout << "Input tidak valid.\n";
        return 1;
    }

    if (pilihan == 1) {
        graph.bfs(0);
    } else if (pilihan == 2) {
        graph.dfs(0);
    } else if (pilihan == 3) {
        graph.bfs(0);
        graph.dfs(0);
    } else {
        cout << "Pilihan harus 1, 2, atau 3.\n";
        return 1;
    }

    return 0;
}
