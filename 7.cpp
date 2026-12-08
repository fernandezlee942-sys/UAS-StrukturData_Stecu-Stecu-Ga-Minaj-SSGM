#include <iostream>
#include <algorithm>
using namespace std;

const int KAPASITAS = 100;

struct Edge {
    int src, dest, weight;
};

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

    void kruskal() {
        sort(edges, edges + jumlahEdge,
             [](Edge a, Edge b) {
                 return a.weight < b.weight;
             });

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
                cout << e.src << " - " << e.dest
                     << " : " << e.weight << endl;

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
            cout << "Perkiraan biaya operasional: Rp" << totalWeight * 4000 << endl;
        } else {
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

    graph.kruskal();

    return 0;
}
