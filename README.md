# Pemesanan Menu Restoran

Draf pembelajaran C++ untuk topik 13. Penyesuaian kode menggunakan bantuan AI. Aturan tugas melarang hasil LLM sebagai karya kelompok. Kelompok perlu menyusun dan mengerjakan solusi sendiri sesuai ketentuan dosen.

## Menjalankan

Buka `TUBES_RESTORAN.cbp` di Code::Blocks lalu pilih Build and Run. Di terminal, dari folder proyek gunakan

```sh
g++ -std=c++11 -Wall -Wextra -pedantic main.cpp menu.cpp list.cpp pemesanan.cpp mll_laporan.cpp bst.cpp analisis.cpp -o restoran
./restoran
```

## Peta materi

- Modul 3, halaman 32–35: deklarasi ADT di header dan implementasi di cpp. Spesifikasi operasi dicantumkan pada header.
- Modul 4 dan 6, halaman 36–46 dan 51–57: list dengan pointer. Order dan Menu menggunakan first, last, next, prev. Relasi menggunakan first dan next.
- Modul 10, halaman 78–87: hubungan antarlist. Tugas meminta MLL-02 sehingga list relasi berada di luar parent.
- Modul 12, halaman 89–100: BST dengan left dan right, pencarian, traversal rekursif, tinggi, dan jumlah node.

## Berkas

`tipe_data.h` memuat data. `list.h` dan `list.cpp` memuat operasi dasar list. `bst.h` dan `bst.cpp` memuat BST. `pemesanan.h` dan `pemesanan.cpp` memuat operasi pemesanan. Berkas lain menangani laporan, analisis, dan menu konsol.

## Alur

Pilih 1 untuk order, 2 untuk menu, lalu 3 untuk item. Penambahan dan penghapusan order juga memperbarui BST. Pilihan 16–19 menghitung porsi, pasangan menu, pendapatan, dan waktu favorit. Waktu favorit memakai jumlah porsi per slot. Data hanya tersimpan selama program berjalan.

Untuk latihan COTS, telusuri perubahan pointer saat menghapus relasi dan saat menghapus BST dengan nol, satu, atau dua anak.
