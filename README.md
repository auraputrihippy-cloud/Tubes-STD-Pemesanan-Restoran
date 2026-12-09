# Sistem Pemesanan Menu Restoran

Program C++ untuk Topik 13 menggunakan MLL-02 dan BST dengan key `nomorOrder`.

## Berkas

- `main.cpp`: loop utama dan dispatcher pilihan.
- `menu.cpp`: input konsol dan handler menu.
- `pemesanan.h`: tipe data dan deklarasi ADT.
- `pemesanan.cpp`: operasi dasar dan penghapusan MLL.
- `mll_laporan.cpp`: tampilan, hitung relasi, dan pembaruan status MLL/BST.
- `bst.cpp`: implementasi BST.
- `analisis.cpp`: analisis Topik 13 dan dealokasi semua struktur.
- `dummy_data.txt`: urutan data contoh untuk dimasukkan melalui menu interaktif.
- `TUBES_RESTORAN.cbp`: proyek Code::Blocks.

## Fitur

MLL menyediakan penambahan Order, Menu, dan item pesanan; pencarian; penghapusan beserta relasi; tampilan dari sisi Order maupun Menu; dan hitung jumlah relasi. BST menyediakan insert, pencarian, penghapusan, traversal in-order/pre-order/post-order, minimum, maksimum, tinggi, dan jumlah node. Perhitungan total porsi menggunakan helper agar akumulasi relasi per menu tidak diduplikasi. Analisis pasangan menu memindai relasi sekali per Order dan pasangan, lalu hanya menghitung setiap pasangan sekali. Tampilan Order menghitung jumlah menu saat memproses relasinya, tanpa memindai relasi kedua kali. Cetak node BST traversal memakai satu helper bersama. Dispatcher pilihan dipisahkan dari loop utama. Analisis topik mencakup total porsi, menu yang sering dipesan bersama, pendapatan per menu, serta slot waktu favorit.

## Build

Buka `TUBES_RESTORAN.cbp` di Code::Blocks lalu pilih **Build and Run**. Kompilasi manual dapat memakai:

```sh
g++ -Wall -o TUBES_RESTORAN main.cpp menu.cpp pemesanan.cpp mll_laporan.cpp bst.cpp analisis.cpp
```

`dummy_data.txt` berisi urutan pilihan menu dan data untuk dimasukkan manual; program belum memuat file itu secara otomatis. Angka `1`, `2`, dan `3` di awal setiap kelompok data adalah pilihan menu tambah Order, Menu, dan Relasi.
