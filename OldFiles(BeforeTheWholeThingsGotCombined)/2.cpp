#include <iostream>
#include <string>
#include <vector>
#include <cstdlib>
using namespace std;

class Item{
    public:
        int id;
        string namaBarang;
        string kategori;
        double biayaDasar;

    Item() : id(0), namaBarang(""), kategori(""), biayaDasar(0) {}

    Item(int id, string nama, string kategori, double biaya){
        this->id = id;
        this->namaBarang = nama;
        this->kategori = kategori;
        this->biayaDasar = biaya;
    }
};

const int M = 21;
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

    for(int i = 0; i < hashTable[idx].size(); i++){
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
            for(int j = 0; j < hashTable[i].size(); j++){
                cout << hashTable[i][j].id;
                if(j < hashTable[i].size() - 1) cout << " -> ";
            }
        }
        cout << "\n";
    }
}

int main(){
    Item item1(101, "Laptop Kerja 14 Inch", "Elektronik", 45000);
    Item item2(102, "Monitor LED 24 Inch", "Elektronik", 65000);
    Item item3(103,"Keyboard Mechanical","Elektronik",25000);
    Item item4(104,"Powerbank 20.000 mAh","Elektronik",20000);
    Item item5(105,"Prinkter Inkjet","Elektronik",75000);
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

    Item Items[20]{
        item1, item2, item3, item4, item5, item6, item7, item8, item9, item10, item11, item12, item13, item14, item15, item16, item17, item18, item19, item20
    };
    int n = 20;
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
            exit(0);
        }

        else{
            cout << "Itu bukan pilihan yang ada!\n";
            cin.ignore();
            getchar();
        }

    } while(pilihan != 0);

    return 0;
}
