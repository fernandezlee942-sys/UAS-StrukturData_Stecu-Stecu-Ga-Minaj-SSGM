#include <iostream>
#include <string>
#include <cctype>
#include <cstdlib>
#include <vector>
#include <climits>
#include <queue>
using namespace std;

const int MAX_MANIFEST = 50;
const int HASH_SIZE = 20;
const int M = 21;
const int KAPASITAS = 100;
const int TARIF = 4000;
const int JUMLAH_KOTA = 10;

class Item {
public:
    int id;
    string namaBarang;
    string kategori;
    double biayaDasar;

    Item() {
        id = 0;
        namaBarang = "";
        kategori = "";
        biayaDasar = 0;
    }

    Item(int id, string nama, string kategori, double biaya) {
        this->id = id;
        this->namaBarang = nama;
        this->kategori = kategori;
        this->biayaDasar = biaya;
    }
};

string kecilkan(string s) {
    for (int i = 0; i < (int)s.length(); i++) {
        s[i] = tolower(s[i]);
    }
    return s;
}

void printItem(Item item) {
    cout << item.id << " | " << item.namaBarang << " | " << item.kategori << " | Rp " << item.biayaDasar << endl;
}

// fungsi buat nampilin daftar itemnya
void tampil(Item Items[], int n){
    cout << "ID\tNama Barang\t\tKategori\tBiaya\n";
    for(int i = 0; i < n; i++){
        cout << Items[i].id << "\t"
             << Items[i].namaBarang << "\t"
             << Items[i].kategori << "\t"
             << Items[i].biayaDasar << "\n";
    }
}

vector<Item> hashTable[M];
int hashFunction(int id){
    return id % M;
}

void insertPaket(Item item){
    int idx = hashFunction(item.id);
    hashTable[idx].push_back(item);
}

bool cariPaket(int id, Item &hasil){
    int idx = hashFunction(id);

    for(int i = 0; i < (int)hashTable[idx].size(); i++){
        if(hashTable[idx][i].id == id){
            hasil = hashTable[idx][i];
            return true;
        }
    }
    return false;
}

void tampilHashTable(){
    cout << "\nISI HASH TABLE (ukuran " << M << " bucket):\n";
    for(int i = 0; i < M; i++){
        cout << "bucket[" << i << "] -> ";
        if(hashTable[i].empty()){
            cout << "(kosong)";
        } else {
            for(int j = 0; j < (int)hashTable[i].size(); j++){
                cout << hashTable[i][j].id;
                if(j < (int)hashTable[i].size() - 1) cout << " -> ";
            }
        }
        cout << "\n";
    }
}

void cariNama(Item items[], int n) {
    string cari;
    cout << "Nama barang: ";
    cin.ignore();
    getline(cin, cari);

    string key = kecilkan(cari);
    bool ada = false;

    for (int i = 0; i < n; i++) {
        if (kecilkan(items[i].namaBarang).find(key) != string::npos) {
            printItem(items[i]);
            ada = true;
        }
    }

    if (!ada) {
        cout << "Barang tidak ditemukan" << endl;
    }
}

void cariKategori(Item items[], int n) {
    string cari;
    cout << "Kategori: ";
    cin.ignore();
    getline(cin, cari);

    string key = kecilkan(cari);
    bool ada = false;

    for (int i = 0; i < n; i++) {
        if (kecilkan(items[i].kategori) == key) {
            printItem(items[i]);
            ada = true;
        }
    }

    if (!ada) {
        cout << "Kategori tidak ditemukan" << endl;
    }
}

void cariBiaya(Item items[], int n) {
    double minB, maxB;
    cout << "Biaya minimum: ";
    cin >> minB;
    cout << "Biaya maksimum: ";
    cin >> maxB;

    bool ada = false;
    for (int i = 0; i < n; i++) {
        if (items[i].biayaDasar >= minB && items[i].biayaDasar <= maxB) {
            printItem(items[i]);
            ada = true;
        }
    }

    if (!ada) {
        cout << "Tidak ada paket di rentang biaya itu" << endl;
    }
}

struct Transaksi {
    int idTransaksi;
    Item paket[MAX_MANIFEST];
    int jumlahPaket;
    double totalBiaya;
    bool terisi;

    Transaksi() {
        idTransaksi = 0;
        jumlahPaket = 0;
        totalBiaya = 0;
        terisi = false;
    }
};

class Pengiriman {
public:
    Item manifest[MAX_MANIFEST];
    int jumlahManifest;
    Transaksi riwayat[HASH_SIZE];
    int nextId;

    Pengiriman() {
        jumlahManifest = 0;
        nextId = 1001;
    }

    int hashFunc(int id) {
        return id % HASH_SIZE;
    }

    void tambahManifest(Item items[], int n) {
        if (jumlahManifest >= MAX_MANIFEST) {
            cout << "Manifest penuh" << endl;
            return;
        }

        int id;
        cout << "ID Paket (101-120): ";
        cin >> id;

        for (int i = 0; i < n; i++) {
            if (items[i].id == id) {
                manifest[jumlahManifest] = items[i];
                jumlahManifest++;
                cout << items[i].namaBarang << " masuk ke manifest" << endl;
                return;
            }
        }
        cout << "ID tidak ditemukan" << endl;
    }

    void lihatManifest() {
        if (jumlahManifest == 0) {
            cout << "Manifest kosong" << endl;
            return;
        }

        double total = 0;
        for (int i = 0; i < jumlahManifest; i++) {
            cout << i + 1 << ". ";
            printItem(manifest[i]);
            total += manifest[i].biayaDasar;
        }
        cout << "Total: Rp " << total << endl;
    }

    void hapusManifest() {
        if (jumlahManifest == 0) {
            cout << "Manifest kosong" << endl;
            return;
        }

        lihatManifest();
        int id;
        cout << "ID Paket yang mau dihapus: ";
        cin >> id;

        int pos = -1;
        for (int i = 0; i < jumlahManifest; i++) {
            if (manifest[i].id == id) {
                pos = i;
                break;
            }
        }

        if (pos == -1) {
            cout << "Paket tidak ada di manifest" << endl;
            return;
        }

        for (int i = pos; i < jumlahManifest - 1; i++) {
            manifest[i] = manifest[i + 1];
        }
        jumlahManifest--;
        cout << "Paket dihapus" << endl;
    }

    void prosesKirim() {
        if (jumlahManifest == 0) {
            cout << "Manifest masih kosong" << endl;
            return;
        }

        int idx = hashFunc(nextId);
        int awal = idx;
        while (riwayat[idx].terisi) {
            idx = (idx + 1) % HASH_SIZE;
            if (idx == awal) {
                cout << "Riwayat penuh" << endl;
                return;
            }
        }

        riwayat[idx].idTransaksi = nextId;
        riwayat[idx].jumlahPaket = jumlahManifest;
        riwayat[idx].totalBiaya = 0;
        riwayat[idx].terisi = true;

        for (int i = 0; i < jumlahManifest; i++) {
            riwayat[idx].paket[i] = manifest[i];
            riwayat[idx].totalBiaya += manifest[i].biayaDasar;
        }

        cout << "Pengiriman diproses. ID Transaksi: " << nextId << endl;
        cout << "Total Biaya: Rp " << riwayat[idx].totalBiaya << endl;

        nextId++;
        jumlahManifest = 0;
    }

    void cariRiwayat() {
        int id;
        cout << "ID Transaksi: ";
        cin >> id;

        int idx = hashFunc(id);
        int awal = idx;

        while (riwayat[idx].terisi) {
            if (riwayat[idx].idTransaksi == id) {
                cout << "Transaksi #" << riwayat[idx].idTransaksi << endl;
                for (int i = 0; i < riwayat[idx].jumlahPaket; i++) {
                    cout << i + 1 << ". ";
                    printItem(riwayat[idx].paket[i]);
                }
                cout << "Total: Rp " << riwayat[idx].totalBiaya << endl;
                return;
            }
            idx = (idx + 1) % HASH_SIZE;
            if (idx == awal) break;
        }

        cout << "Transaksi tidak ditemukan" << endl;
    }
};

Pengiriman pengiriman;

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

    bool adaJalan(int kota, int tetangga) const {
        for (int k = 0; k < jumlahEdge; k++) {
            if (edges[k].src == kota && edges[k].dest == tetangga) {
                return true;
            }
            if (edges[k].src == tetangga && edges[k].dest == kota) {
                return true;
            }
        }
        return false;
    }

    void dfsDari(int kota, bool dikunjungi[], int urutan[], int &jumlah) const {
        dikunjungi[kota] = true;
        urutan[jumlah++] = kota;

        for (int tetangga = 0; tetangga < JUMLAH_KOTA; tetangga++) {
            if (adaJalan(kota, tetangga) && !dikunjungi[tetangga]) {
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
            // cctype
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
            //jika u !=v maka graf tidka membentuk siklus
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
                if (adaJalan(kota, tetangga) && !dikunjungi[tetangga]) {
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

void isiData(Item Items[]) {
    Item item1(101, "Laptop Kerja 14 Inch", "Elektronik", 45000);
    Item item2(102, "Monitor LED 24 Inch", "Elektronik", 65000);
    Item item3(103,"Keyboard Mechanical","Elektronik",25000);
    Item item4(104,"Powerbank 20.000 mAh","Elektronik",20000);
    Item item5(105,"Printer Inkjet","Elektronik",75000);
    Item item6(106,"Berkas Kontrak Kerja","Dokumen",15000);
    Item item7(107,"Ijazah & Transkrip","Dokumen",18000);
    Item item8(108,"Sertifikat Tanah","Dokumen",22000);
    Item item9(109,"Buku Katalog Produk","Dokumen",12000);
    Item item10(110,"Dokumen Pajak Tahunan","Dokumen",16000);
    Item item11(111,"Jaket Denim Tebal","Pakaian",28000);
    Item item12(112,"Sepatu Lari Olahraga","Pakaian",32000);
    Item item13(113,"Kemeja Batik Lengan Panjang","Pakaian",18000);
    Item item14(114,"Tas Ransel Gunung","Pakaian",40000);
    Item item15(115,"Kaos Polos (1 Lusin)","Pakaian",35000);
    Item item16(116,"Kopi Biji Gayo 1 Kg","Makanan",24000);
    Item item17(117,"Kue Kering Lebaran","Makanan",30000);
    Item item18(118,"Madu Hutan Murni","Makanan",26000);
    Item item19(119,"Keripik Pisang Cokelat","Makanan",14000);
    Item item20(120,"Rendang Kemasan Vakum","Makanan",28000);

    Item semua[20] = {
        item1, item2, item3, item4, item5, item6, item7, item8, item9, item10,
        item11, item12, item13, item14, item15, item16, item17, item18, item19, item20
    };
    for (int i = 0; i < 20; i++) {
        Items[i] = semua[i];
    }
}

void bangunGraf(Graph &graph) {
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
    // src, des, weight
}

void fitur1(Item Items[], int n) {
    string jeda;
    int pilihan;
    do{
        system("cls");
        cout << "1. Urutkan berdasarkan Kategori\n";
        cout << "2. Urutkan berdasarkan Biaya\n";
        cout << "0. Keluar\n";
        cout << "Pilihan anda: ";
        cin >> pilihan;
        if(pilihan == 1){
            system("cls");
            // Berdasarkan Katergori
            for(int i = 0; i < n - 1; i++){
                for(int j = 0; j < n - 1 - i; j++){
                    if(Items[j].kategori > Items[j + 1].kategori){
                        Item temp = Items[j];
                        Items[j] = Items[j + 1];
                        Items[j + 1] = temp;
                    }
                    else if(Items[j].kategori == Items[j + 1].kategori && Items[j].biayaDasar > Items[j + 1].biayaDasar){
                        Item temp = Items[j];
                        Items[j] = Items[j + 1];
                        Items[j + 1] = temp;
                    }
                }
            }
            cout << "\nSesuai Urutan:\n";
            tampil(Items, n);
            cin.ignore();
            getline(cin, jeda);
        }
        else if(pilihan == 2){
            system("cls");
            int arah;
            cout << "Mau urutkan yang mana?\n";
            cout << "1. Murah ke mahal\n";
            cout << "2. Mahal ke murah\n";
            cout << "Pilihan anda: ";
            cin >> arah;

            if(arah == 1){
                // murah ke mahal
                for(int i = 0; i < n - 1; i++){
                    for(int j = 0; j < n - 1 - i; j++){
                        if(Items[j].biayaDasar > Items[j + 1].biayaDasar){
                            Item temp = Items[j];
                            Items[j] = Items[j + 1];
                            Items[j + 1] = temp;
                        }
                    }
                }
            }
            else if(arah == 2){
                // mahal ke murah
                for(int i = 0; i < n - 1; i++){
                    for(int j = 0; j < n - 1 - i; j++){
                        if(Items[j].biayaDasar < Items[j + 1].biayaDasar){
                            Item temp = Items[j];
                            Items[j] = Items[j + 1];
                            Items[j + 1] = temp;
                        }
                    }
                }
            }
            else{
                cout << "Pilihan salah!\n";
                cin.ignore();
                getchar();
                continue;
            }

            tampil(Items, n);
            cin.ignore();
            getline(cin, jeda);
        }

        else if(pilihan == 0){
            return;
        }

        else{
            cout << "Itu bukan pilihan yang ada!\n";
            cin.ignore();
            getchar();
        }

    } while(pilihan != 0);
}

void fitur2(Item Items[], int n) {
    for(int i = 0; i < n; i++){
        insertPaket(Items[i]);
    }

    int pilihan;
    do{
        system("cls");
        cout << "1. Cari paket berdasarkan ID / Nomor Resi\n";
        cout << "0. Keluar\n";
        cout << "Pilihan anda: ";
        cin >> pilihan;
        if(pilihan == 1){
            system("cls");
            int cariId;
            cout << "Masukkan ID / Nomor Resi paket (contoh: 101): ";
            cin >> cariId;

            Item hasil;
            if(cariPaket(cariId, hasil)){
                cout << "ID         : " << hasil.id << "\n";
                cout << "Nama Barang: " << hasil.namaBarang << "\n";
                cout << "Kategori   : " << hasil.kategori << "\n";
                cout << "Biaya Dasar: " << hasil.biayaDasar << "\n";
            } else {
                cout << "Paket tidak ditemukan di hash table!\n";
            }
            cin.ignore();
            getline(cin, hasil.namaBarang);
        }

        else if(pilihan == 0){
            return;
        }

        else{
            cout << "Itu bukan pilihan yang ada!\n";
            cin.ignore();
            getchar();
        }

    } while(pilihan != 0);
}

void fitur3(Item Items[], int n) {
    int pilih;
    do {
        cout << "\n1. Cari Nama Barang" << endl;
        cout << "2. Cari Kategori" << endl;
        cout << "3. Cari Rentang Biaya" << endl;
        cout << "0. Keluar" << endl;
        cout << "Pilih: ";
        cin >> pilih;

        if (pilih == 1) {
            cariNama(Items, n);
        }
        else if (pilih == 2) {
            cariKategori(Items, n);
        }
        else if (pilih == 3) {
            cariBiaya(Items, n);
        }
    } while (pilih != 0);
}

void fitur4(Item Items[], int n) {
    int pilih;

    do {
        cout << "\n1. Tambah ke Manifest" << endl;
        cout << "2. Lihat Manifest" << endl;
        cout << "3. Hapus dari Manifest" << endl;
        cout << "4. Proses Pengiriman" << endl;
        cout << "5. Cari Riwayat Transaksi" << endl;
        cout << "0. Keluar" << endl;
        cout << "Pilih: ";
        cin >> pilih;

        if (pilih == 1) {
            pengiriman.tambahManifest(Items, n);
        }
        else if (pilih == 2) {
            pengiriman.lihatManifest();
        }
        else if (pilih == 3) {
            pengiriman.hapusManifest();
        }
        else if (pilih == 4) {
            pengiriman.prosesKirim();
        }
        else if (pilih == 5) {
            pengiriman.cariRiwayat();
        }
    } while (pilih != 0);
}

void fitur5() {
    Graph graph(10);
    bangunGraf(graph);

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
        return;
    }

    if (pilihan == 1) {
        graph.bfs(0);
    }
    else if (pilihan == 2) {
        graph.dfs(0);
    }
    else if (pilihan == 3) {
        graph.bfs(0);
        graph.dfs(0);
    }
    else {
        cout << "Pilihan harus 1, 2, atau 3.\n";
        return;
    }
}

void fitur6() {
    Graph graph(10);
    bangunGraf(graph);

    int tujuan;
    cout << "Tujuan (0-9): ";
    cin >> tujuan;

    if (tujuan < 0 || tujuan >= 10) {
        cout << "Tujuan tidak valid" << endl;
        return;
    }

    graph.rutePendek(tujuan);
}

void fitur7() {
    Graph graph(10);
    bangunGraf(graph);

    graph.kruskal();
}

int main() {
    Item Items[20];
    int n = 20;
    isiData(Items);

    bool keluar = false;
    while (!keluar) {
        cout << endl;
        cout << "FastTrack Logistics" << endl;
        cout << "1. Urutkan Daftar Paket" << endl;
        cout << "2. Cari Paket Berdasarkan ID (Hash)" << endl;
        cout << "3. Cari Paket Berdasarkan Nama / Kategori / Rentang Biaya" << endl;
        cout << "4. Manifest & Riwayat Transaksi" << endl;
        cout << "5. Penelusuran Jaringan Cabang (BFS & DFS)" << endl;
        cout << "6. Rute Terpendek & Ongkos Kirim" << endl;
        cout << "7. Jalur Distribusi Utama (MST)" << endl;
        cout << "0. Keluar" << endl;
        cout << "Pilih menu: ";
        int pilih = 0;
        cin >> pilih;

        if (pilih == 1) {
            fitur1(Items, n);
        }
        else if (pilih == 2) {
            fitur2(Items, n);
        }
        else if (pilih == 3) {
            fitur3(Items, n);
        }
        else if (pilih == 4) {
            fitur4(Items, n);
        }
        else if (pilih == 5) {
            fitur5();
        }
        else if (pilih == 6) {
            fitur6();
        }
        else if (pilih == 7) {
            fitur7();
        }
        else if (pilih == 0) {
            keluar = true;
        }
        else {
            cout << "Pilihan tidak dikenal." << endl;
        }
    }

    return 0;
}
