# Pemesanan Menu Restoran

Program konsol C++ untuk topik 13. Kode ini merupakan penyesuaian dari repositori awal dengan bantuan AI. Sesuai aturan tugas, kelompok perlu mengerjakan dan memahami sendiri hasil akhir yang dikumpulkan.

## Menjalankan

Buka `TUBES_RESTORAN.cbp` di Code::Blocks lalu pilih Build and Run. Melalui terminal, gunakan perintah berikut dari folder proyek.

```sh
g++ -std=c++11 -Wall -Wextra -pedantic main.cpp menu.cpp pemesanan.cpp mll_laporan.cpp bst.cpp analisis.cpp -o restoran
./restoran
```

## Struktur

- `pemesanan.h` berisi tipe data dan deklarasi ADT.
- `pemesanan.cpp` berisi operasi list Order, Menu, dan Relasi. Relasi berdiri sendiri dan menunjuk Order serta Menu. Order memakai insert last, Menu dan Relasi memakai insert first.
- `bst.cpp` menyimpan riwayat berdasarkan nomor order.
- `mll_laporan.cpp` menampilkan dan menghitung relasi serta memperbarui status.
- `analisis.cpp` menghitung porsi, pasangan menu, pendapatan, dan waktu favorit.
- `menu.cpp` menangani input. `main.cpp` menjalankan pilihan.

Penambahan dan penghapusan order juga memperbarui BST. Menghapus menu menghapus relasinya. Data disimpan selama program berjalan.

## Contoh

Tambah order dengan pilihan 1, menu dengan pilihan 2, lalu item dengan pilihan 3. Pilihan 16–19 menampilkan analisis. Waktu favorit dihitung berdasarkan porsi pada slot pagi (05–10), siang (11–14), sore (15–17), dan malam (18–04). Pendapatan memakai harga saat item dimasukkan.

Untuk latihan COTS, telusuri penghapusan node BST dengan nol, satu, dan dua anak, serta penghapusan relasi ketika order dihapus.
