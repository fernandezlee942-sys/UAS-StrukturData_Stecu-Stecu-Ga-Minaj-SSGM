#include <climits>
#include <iostream>

using namespace std;

const int TARIF = 4000;

class Graph {
public:
  int n;
  int bobot[10][10];

  Graph(int n) {
    this->n = n;
    for (int i = 0; i < n; i++) {
      for (int j = 0; j < n; j++) {
        bobot[i][j] = 0;
      }
    }
  }

  void tambahJalan(int a, int b, int jarak) {
    bobot[a][b] = jarak;
    bobot[b][a] = jarak;
  }

  void rutePendek(int tujuan) {
    int dist[10];
    int prev[10];
    bool selesai[10];

    for (int i = 0; i < n; i++) {
      dist[i] = INT_MAX;
      prev[i] = -1;
      selesai[i] = false;
    }
    dist[0] = 0;

    for (int i = 0; i < n; i++) {
      int u = -1;
      for (int j = 0; j < n; j++) {
        if (!selesai[j] && (u == -1 || dist[j] < dist[u])) {
          u = j;
        }
      }
      selesai[u] = true;

      for (int v = 0; v < n; v++) {
        if (bobot[u][v] != 0 && dist[u] + bobot[u][v] < dist[v]) {
          dist[v] = dist[u] + bobot[u][v];
          prev[v] = u;
        }
      }
    }

    int rute[10];
    int jumlah = 0;
    for (int v = tujuan; v != -1; v = prev[v]) {
      rute[jumlah] = v;
      jumlah++;
    }

    cout << "Rute: ";
    for (int i = jumlah - 1; i >= 0; i--) {
      cout << rute[i];
      if (i != 0) {
        cout << " -> ";
      }
    }
    cout << endl;
    cout << "Jarak: " << dist[tujuan] << " km" << endl;
    cout << "Ongkos: Rp " << dist[tujuan] * TARIF << endl;
  }
};

int main() {
  Graph graph(10);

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

  int tujuan;
  cout << "Tujuan (0-9): ";
  cin >> tujuan;

  if (tujuan < 0 || tujuan >= 10) {
    cout << "Tujuan tidak valid" << endl;
    return 0;
  }

  graph.rutePendek(tujuan);
  return 0;
}
