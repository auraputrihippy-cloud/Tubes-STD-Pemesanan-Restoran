# 🍽️ Sistem Pemesanan Menu Restoran

Program konsol C++ untuk **Topik 13: Pemesanan Menu Restoran Online**. Program menerapkan **MLL-02** untuk Order, Menu, dan item pesanan, serta **BST** untuk menyimpan riwayat Order berdasarkan `nomorOrder`.

## 🚀 Cara Menjalankan

### Pilihan A — Code::Blocks

1. Simpan seluruh berkas proyek dalam satu folder.
2. Buka `TUBES_RESTORAN.cbp` dengan Code::Blocks.
3. Pilih **Build and Run** (biasanya tombol `F9`).
4. Ikuti menu yang muncul di jendela konsol.

### Pilihan B — Terminal macOS / Linux

Buka Terminal, pindah ke folder proyek, lalu kompilasi dan jalankan:

```sh
cd ~/Desktop/TUBES_STD
g++ -std=c++11 -Wall main.cpp menu.cpp pemesanan.cpp mll_laporan.cpp bst.cpp analisis.cpp -o TUBES_RESTORAN
./TUBES_RESTORAN
```

Jika folder proyek berada di lokasi lain, ganti `~/Desktop/TUBES_STD` dengan lokasi folder tersebut.

## 🗂️ Berkas Proyek

| Berkas | Isinya |
|---|---|
| `main.cpp` | Loop utama dan dispatcher pilihan menu |
| `menu.cpp` | Input konsol dan handler untuk menu program |
| `pemesanan.h` | Tipe data serta deklarasi fungsi ADT |
| `pemesanan.cpp` | Operasi dasar dan penghapusan MLL |
| `mll_laporan.cpp` | Tampilan data, hitung relasi, dan pembaruan status |
| `bst.cpp` | Operasi Binary Search Tree |
| `analisis.cpp` | Analisis Topik 13 dan dealokasi struktur |
| [`dummy_data.txt`](dummy_data.txt) | Panduan data contoh untuk dimasukkan secara manual |
| `TUBES_RESTORAN.cbp` | Berkas proyek Code::Blocks |
| `TUBES_RESTORAN.depend` | Informasi dependensi Code::Blocks |
| `TUBES_RESTORAN.layout` | Tata letak berkas Code::Blocks |

## 🧭 Urutan Memasukkan Data Contoh

Program **belum membaca `dummy_data.txt` secara otomatis**. Gunakan [dummy_data.txt](dummy_data.txt) sebagai contekan, lalu ketik datanya melalui menu program. Masukkan data dengan urutan berikut:

1. **Order** — pilih menu `1`. Isi nomor Order, ID pelanggan, waktu pesan, dan status.
2. **Menu** — pilih menu `2`. Isi ID Menu, nama, kategori, dan harga satuan.
3. **Item pesanan** — pilih menu `3`. Isi nomor Order, ID Menu, jumlah porsi, dan catatan.

Setelah satu data selesai dimasukkan, program kembali ke menu utama. Pilih nomor menu yang sama untuk memasukkan data berikutnya. Order dan Menu harus sudah dibuat sebelum item pesanan yang menghubungkan keduanya ditambahkan.

Contoh: untuk data pertama di `dummy_data.txt`, pilih `1`, lalu masukkan `104`, `CUST04`, `12:15`, dan `Dibayar` sesuai urutan prompt.

## 📋 Ringkasan Menu Program

| Pilihan | Fungsi |
|---:|---|
| `1–3` | Tambah Order, Menu, dan item pesanan |
| `4` | Perbarui status Order di MLL dan BST |
| `5–7` | Hapus Order beserta relasinya, Menu beserta relasinya, atau satu relasi |
| `8–10` | Cari data/relasi, tampilkan MLL, dan hitung jumlah relasi |
| `11–15` | Kelola dan tampilkan BST: insert, cari, hapus, traversal, dan statistik |
| `16–19` | Analisis porsi, menu yang dipesan bersama, pendapatan, dan waktu favorit |
| `0` | Keluar dan membebaskan memori program |

## 🧱 Struktur Data dan Fitur

- **MLL-02:** satu Order dapat berisi beberapa Menu; satu Menu dapat muncul di banyak Order. Relasi disimpan dalam list terpisah.
- **BST:** menyimpan data riwayat Order menggunakan `nomorOrder` sebagai key.
- **Analisis Topik 13:** total porsi per Menu, pasangan Menu yang sering dipesan bersama, pendapatan per Menu, dan slot waktu favorit.
- Penambahan memakai strategi berbeda: Order masuk di akhir list, sedangkan Menu dan relasi masuk di awal list.

## ℹ️ Catatan

- Masukkan nomor Order unik dan ID Menu yang sudah terdaftar saat membuat item pesanan.
- Status dan catatan dimasukkan sebagai teks sesuai prompt.
- Saat nomor `0` dipilih, program membersihkan struktur MLL dan BST sebelum selesai.
