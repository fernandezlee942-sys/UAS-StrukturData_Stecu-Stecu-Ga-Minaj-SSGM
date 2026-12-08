# UAS Struktur Data — FastTrack Logistics (Versi A)

*Dibuat dengan cinta dan kekuatan persahabatan*

Repository ini berisi program UAS Praktikum Struktur Data kelompok **Stecu Stecu Ga Minaj (SSGM)**: sebuah aplikasi terminal (C++) untuk admin gudang perusahaan ekspedisi FastTrack Logistics.

## Kelompok

**Stecu Stecu Ga Minaj (SSGM)**

| No | Nama | NIM |
|----|------|-----|
| 1 | Muhammad Fadhlan Siregar | 251401004 |
| 2 | Muhammad Alfathi | 251401055 |
| 3 | Joshua Doharman Sinaga | 251401058 |
| 4 | Fernandez | 251401076 |
| 5 | Raffa Fadhlan Tsalasa Lubis | 251401148 |

## Deskripsi Program

**FastTrack Logistics (Versi A)** adalah aplikasi terminal (C++) untuk admin gudang perusahaan ekspedisi: mengelola paket, membuat manifest kurir, melacak riwayat pengiriman, dan merencanakan rute antarkota. Program memuat 20 data paket (ID 101 sampai 120) dan graf jaringan 10 kota cabang (titik 0 sampai 9) dengan 16 jalan berbobot. Seluruh fitur digabung dalam satu program dengan menu utama, dan setiap fitur dapat dibuka berulang kali tanpa keluar program.

| No | Fitur | Struktur Data / Algoritma |
|----|-------|---------------------------|
| 1 | Urutkan paket (kategori & biaya) | Bubble Sort |
| 2 | Cari paket berdasarkan ID | Hash Table (separate chaining, `id % 21`) |
| 3 | Cari berdasarkan nama/kategori/rentang biaya | Linear Search |
| 4 | Manifest & riwayat transaksi | Array + Hash Table (linear probing, key: ID transaksi) |
| 5 | Penelusuran jaringan cabang | BFS (queue) & DFS (rekursif) |
| 6 | Rute terpendek & ongkos (Rp 4.000/km) | Dijkstra |
| 7 | Jalur distribusi utama | Kruskal (MST) |

## Cara Menjalankan

Program utama adalah `Uas.cpp`. Compile dengan g++ (C++17):

```bash
g++ -std=c++17 Uas.cpp -o FastTrack
./FastTrack
```

```
FastTrack Logistics
1. Urutkan Daftar Paket
2. Cari Paket Berdasarkan ID (Hash)
3. Cari Paket Berdasarkan Nama / Kategori / Rentang Biaya
4. Manifest & Riwayat Transaksi
5. Penelusuran Jaringan Cabang (BFS & DFS)
6. Rute Terpendek & Ongkos Kirim
7. Jalur Distribusi Utama (MST)
0. Keluar
```

## Video Presentasi

Link YouTube: https://youtu.be/ZOd12j3oX0o?si=7Site1b5IsZSzq-0
## Video Presentasi

Link YouTube: https://youtu.be/ZOd12j3oX0o?si=7Site1b5IsZSzq-0
