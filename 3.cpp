#include <iostream>
#include <string>
#include <cctype>

using namespace std;

class Item {
public:
    int id;
    string namaBarang;
    string kategori;
    double biayaDasar;

    Item(int id, string nama, string kategori, double biaya) {
        this->id = id;
        this->namaBarang = nama;
        this->kategori = kategori;
        this->biayaDasar = biaya;
    }
};

string kecilkan(string s) {
    for (int i = 0; i < s.length(); i++) {
        s[i] = tolower(s[i]);
    }
    return s;
}

void printItem(Item item) {
    cout << item.id << " | " << item.namaBarang << " | " << item.kategori << " | Rp " << item.biayaDasar << endl;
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

int main() {
    Item item1(101, "Laptop Kerja 14 Inch", "Elektronik", 45000);
    Item item2(102, "Monitor LED 24 Inch", "Elektronik", 65000);
    Item item3(103, "Keyboard Mechanical", "Elektronik", 25000);
    Item item4(104, "Powerbank 20.000 mAh", "Elektronik", 20000);
    Item item5(105, "Printer Inkjet", "Elektronik", 75000);
    Item item6(106, "Berkas Kontrak Kerja", "Dokumen", 15000);
    Item item7(107, "Ijazah & Transkrip", "Dokumen", 18000);
    Item item8(108, "Sertifikat Tanah", "Dokumen", 22000);
    Item item9(109, "Buku Katalog Produk", "Dokumen", 12000);
    Item item10(110, "Dokumen Pajak Tahunan", "Dokumen", 16000);
    Item item11(111, "Jaket Denim Tebal", "Pakaian", 28000);
    Item item12(112, "Sepatu Lari Olahraga", "Pakaian", 32000);
    Item item13(113, "Kemeja Batik Lengan Panjang", "Pakaian", 18000);
    Item item14(114, "Tas Ransel Gunung", "Pakaian", 40000);
    Item item15(115, "Kaos Polos (1 Lusin)", "Pakaian", 35000);
    Item item16(116, "Kopi Biji Gayo 1 Kg", "Makanan", 24000);
    Item item17(117, "Kue Kering Lebaran", "Makanan", 30000);
    Item item18(118, "Madu Hutan Murni", "Makanan", 26000);
    Item item19(119, "Keripik Pisang Cokelat", "Makanan", 14000);
    Item item20(120, "Rendang Kemasan Vakum", "Makanan", 28000);

    Item Items[20] = {
        item1, item2, item3, item4, item5, item6, item7, item8, item9, item10,
        item11, item12, item13, item14, item15, item16, item17, item18, item19, item20
    };
    int n = 20;

    int pilih;
    do {
        cout << "\n1. Cari Nama Barang" << endl;
        cout << "2. Cari Kategori" << endl;
        cout << "3. Cari Rentang Biaya" << endl;
        cout << "0. Keluar" << endl;
        cout << "Pilih: ";
        cin >> pilih;

        if (pilih == 1) cariNama(Items, n);
        else if (pilih == 2) cariKategori(Items, n);
        else if (pilih == 3) cariBiaya(Items, n);
    } while (pilih != 0);

    return 0;
}