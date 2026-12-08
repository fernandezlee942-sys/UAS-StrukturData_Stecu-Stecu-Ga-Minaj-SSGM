#include <climits>
#include <iostream>
using namespace std;

const int KAPASITAS = 100;
const int TARIF = 4000;

struct Edge {
    int src, dest, weight;
};

void printPath(int prev[], int tujuan) {
    if (prev[tujuan] == -1) {
        cout << tujuan;
        return;
    }
    printPath(prev, prev[tujuan]);
    cout << " -> " << tujuan;
}

class Graph {
private:
    int V;
    Edge edges[KAPASITAS];
    int jumlahEdge;

public:
    Graph(int jumlahVertex) {
        V = jumlahVertex;
        jumlahEdge = 0;
    }

    void addEdge(int u, int v, int weight) {
        edges[jumlahEdge].src = u;
        edges[jumlahEdge].dest = v;
        edges[jumlahEdge].weight = weight;
        jumlahEdge++;
    }

    void rutePendek(int tujuan) {
        int dist[KAPASITAS];
        int prev[KAPASITAS];
        bool selesai[KAPASITAS];

        for (int i = 0; i < V; i++) {
            dist[i] = INT_MAX;
            prev[i] = -1;
            selesai[i] = false;
        }

        dist[0] = 0;

        for (int i = 0; i < V; i++) {
            int u = -1;
            for (int j = 0; j < V; j++) {
                if (!selesai[j] && (u == -1 || dist[j] < dist[u])) {
                    u = j;
                }
            }
            selesai[u] = true;

            for (int k = 0; k < jumlahEdge; k++) {
                int v = -1;
                if (edges[k].src == u) {
                    v = edges[k].dest;
                }
                if (edges[k].dest == u) {
                    v = edges[k].src;
                }
                if (v != -1 && dist[u] + edges[k].weight < dist[v]) {
                    dist[v] = dist[u] + edges[k].weight;
                    prev[v] = u;
                }
            }
        }

        cout << "Rute: ";
        printPath(prev, tujuan);
        cout << endl;
        cout << "Jarak: " << dist[tujuan] << " km" << endl;
        cout << "Ongkos: Rp " << dist[tujuan] * TARIF << endl;
    }

    void kruskal() {
        for (int i = 0; i < jumlahEdge - 1; i++) {
            for (int j = 0; j < jumlahEdge - 1 - i; j++) {
                if (edges[j].weight > edges[j + 1].weight) {
                    Edge sementara = edges[j];
                    edges[j] = edges[j + 1];
                    edges[j + 1] = sementara;
                }
            }
        }

        int parent[KAPASITAS];
        for (int i = 0; i < V; i++) {
            parent[i] = i;
        }

        int totalWeight = 0;
        int edgeCount = 0;

        cout << "Edge pada MST:" << endl;
        for (int i = 0; i < jumlahEdge; i++) {
            Edge e = edges[i];
            int u = e.src;
            int v = e.dest;

            while (parent[u] != u) {
                u = parent[u];
            }
            while (parent[v] != v) {
                v = parent[v];
            }
            if (u != v) {
                cout << e.src << " - " << e.dest << " : " << e.weight << endl;
                totalWeight += e.weight;
                parent[u] = v;
                edgeCount++;
                if (edgeCount == V - 1) {
                    break;
                }
            }
        }
        if (edgeCount == V - 1) {
            cout << "Total Bobot MST: " << totalWeight << endl;
            cout << "Perkiraan biaya operasional: Rp" << totalWeight * TARIF << endl;
        }
        else {
            cout << "Graf tidak terhubung!" << endl;
        }
    }
};

int main() {
    Graph graph(10);
    graph.addEdge(0, 1, 4);
    graph.addEdge(0, 2, 6);
    graph.addEdge(0, 3, 5);
    graph.addEdge(1, 4, 7);
    graph.addEdge(1, 5, 3);
    graph.addEdge(2, 3, 2);
    graph.addEdge(2, 6, 8);
    graph.addEdge(3, 5, 6);
    graph.addEdge(3, 6, 4);
    graph.addEdge(4, 7, 5);
    graph.addEdge(4, 8, 9);
    graph.addEdge(5, 7, 4);
    graph.addEdge(5, 9, 10);
    graph.addEdge(6, 9, 3);
    graph.addEdge(7, 8, 2);
    graph.addEdge(8, 9, 6);

    cout << "1. Rute Terpendek (Dijkstra)" << endl;
    cout << "2. Jalur Distribusi Utama (Kruskal)" << endl;
    cout << "Pilih: ";
    int pilihan;
    cin >> pilihan;

    if (pilihan == 1) {
        int tujuan;
        cout << "Tujuan (0-9): ";
        cin >> tujuan;

        if (tujuan < 0 || tujuan >= 10) {
            cout << "Tujuan tidak valid" << endl;
            return 0;
        }

        graph.rutePendek(tujuan);
    }
    else if (pilihan == 2) {
        graph.kruskal();
    }
    else {
        cout << "Pilihan tidak valid" << endl;
    }

    return 0;
}
