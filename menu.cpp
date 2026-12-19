#include "pemesanan.h"

// I.S.: Input tersedia. F.S.: Angka valid dibaca, atau 0 saat EOF.
int inputInt(string prompt) {
    int nilai = 0;
    bool selesai = false;
    while (!selesai) {
        cout << prompt;
        if (cin >> nilai) {
            cin.ignore(10000, '\n');
            selesai = true;
        } else if (cin.eof()) {
            nilai = 0;
            selesai = true;
        } else {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Masukkan angka bulat.\n";
        }
    }
    return nilai;
}

// I.S.: Input teks tersedia. F.S.: Satu baris dibaca.
string inputLine(string prompt) {
    string teks;
    cout << prompt;
    getline(cin, teks);
    return teks;
}

// I.S.: Program siap. F.S.: Pilihan operasi ditampilkan.
void tampilkanMenuUtama(ostream &out) {
    out << "\n=== Pemesanan Restoran ===\n"
         << "1 Tambah order       2 Tambah menu       3 Tambah item\n"
         << "4 Ubah status        5 Hapus order       6 Hapus menu\n"
         << "7 Hapus item         8 Cari MLL          9 Tampilkan MLL\n"
         << "10 Hitung relasi     11 Insert BST*      12 Cari BST\n"
         << "13 Delete BST*       14 Traversal BST    15 Statistik BST\n"
         << "16 Total porsi       17 Menu bersamaan   18 Pendapatan\n"
         << "19 Waktu favorit     0 Keluar\n"
         << "* Insert/delete order juga memperbarui MLL.\n";
}

// I.S.: LO dan BST siap. F.S.: Order unik masuk ke LO dan BST.
void menuTambahOrder(ListOrder &lo, adrBST &root) {
    infotypeOrder data;
    data.nomorOrder = inputInt("Nomor order: ");
    if (data.nomorOrder > 0 && findOrder(lo, data.nomorOrder) == NULL &&
        searchBST(root, data.nomorOrder) == NULL) {
        data.idPelanggan = inputLine("ID pelanggan: ");
        data.waktuPesan = inputLine("Waktu (HH:MM): ");
        data.statusPesanan = inputLine("Status: ");
        if (data.idPelanggan != "" && data.statusPesanan != "" &&
            getSlotWaktu(data.waktuPesan) != "Tidak Valid") {
            insertLastOrder(lo, allocateOrder(data));
            insertBST(root, data);
            cout << "Order ditambahkan.\n";
        } else cout << "Data order tidak valid.\n";
    } else cout << "Nomor harus positif dan unik.\n";
}

// I.S.: LM siap. F.S.: Menu valid ditambahkan jika ID unik.
void menuTambahMenu(ListMenu &lm) {
    infotypeMenu data;
    data.idMenu = inputLine("ID menu: ");
    if (data.idMenu != "" && findMenu(lm, data.idMenu) == NULL) {
        data.namaMenu = inputLine("Nama menu: ");
        data.kategori = inputLine("Kategori: ");
        data.hargaSatuan = inputInt("Harga satuan: ");
        if (data.namaMenu != "" && data.kategori != "" && data.hargaSatuan > 0) {
            insertFirstMenu(lm, allocateMenu(data));
            cout << "Menu ditambahkan.\n";
        } else cout << "Data menu tidak valid.\n";
    } else cout << "ID kosong atau sudah digunakan.\n";
}

// I.S.: Order dan menu tersedia. F.S.: Item valid ditambahkan ke list relasi.
void menuTambahRelasi(ListOrder lo, ListMenu lm, ListRelasi &lr) {
    int nomor = inputInt("Nomor order: ");
    string id = inputLine("ID menu: ");
    adrOrder p = findOrder(lo, nomor);
    adrMenu c = findMenu(lm, id);
    if (p == NULL || c == NULL) {
        cout << "Order atau menu tidak ditemukan.\n";
    } else if (findRelasi(lr, nomor, id) != NULL) {
        cout << "Item sudah ada. Hapus item lama jika ingin menggantinya.\n";
    } else {
        infotypeRelasi data;
        data.nomorOrder = nomor;
        data.jumlahPorsi = inputInt("Jumlah porsi: ");
        if (data.jumlahPorsi > 0) {
            data.hargaSaatPesan = c->info.hargaSatuan;
            data.catatan = inputLine("Catatan: ");
            insertFirstRelasi(lr, allocateRelasi(p, c, data));
            cout << "Item ditambahkan.\n";
        } else cout << "Porsi harus positif.\n";
    }
}

// I.S.: MLL siap. F.S.: Order, menu, atau keterhubungan ditampilkan.
void menuPencarianMLL(ListOrder lo, ListMenu lm, ListRelasi lr) {
    int pilihan = inputInt("1 Cari order | 2 Cari menu | 3 Cek relasi: ");
    if (pilihan == 1 || pilihan == 3) {
        int nomor = inputInt("Nomor order: ");
        adrOrder p = findOrder(lo, nomor);
        if (pilihan == 1) {
            if (p != NULL) cout << p->info.idPelanggan << " | " << p->info.waktuPesan
                                << " | " << p->info.statusPesanan << "\n";
            else cout << "Order tidak ditemukan.\n";
        } else {
            string id = inputLine("ID menu: ");
            cout << (isRelated(lr, nomor, id) ? "Berelasi.\n" : "Tidak berelasi.\n");
        }
    } else if (pilihan == 2) {
        adrMenu c = findMenu(lm, inputLine("ID menu: "));
        if (c != NULL) cout << c->info.namaMenu << " | " << c->info.kategori
                            << " | Rp " << c->info.hargaSatuan << "\n";
        else cout << "Menu tidak ditemukan.\n";
    } else cout << "Pilihan tidak valid.\n";
}

// I.S.: MLL siap. F.S.: Daftar yang dipilih ditampilkan.
void menuTampilkanMLL(ListOrder lo, ListMenu lm, ListRelasi lr) {
    int pilihan = inputInt("1 Order | 2 Menu | 3 Order-menu | 4 Menu-order: ");
    if (pilihan == 1) showAllOrder(lo);
    else if (pilihan == 2) showAllMenu(lm);
    else if (pilihan == 3) showAllOrderWithMenu(lo, lr);
    else if (pilihan == 4) showAllMenuWithOrder(lm, lr);
    else cout << "Pilihan tidak valid.\n";
}

// I.S.: MLL siap. F.S.: Jumlah relasi untuk data terpilih ditampilkan.
void menuHitungRelasi(ListOrder lo, ListMenu lm, ListRelasi lr) {
    int pilihan = inputInt("1 Menu per order | 2 Order per menu: ");
    if (pilihan == 1) {
        int nomor = inputInt("Nomor order: ");
        if (findOrder(lo, nomor) != NULL) cout << countMenuByOrder(lr, nomor) << "\n";
        else cout << "Order tidak ditemukan.\n";
    } else if (pilihan == 2) {
        string id = inputLine("ID menu: ");
        if (findMenu(lm, id) != NULL) cout << countOrderByMenu(lr, id) << "\n";
        else cout << "Menu tidak ditemukan.\n";
    } else cout << "Pilihan tidak valid.\n";
}

// I.S.: BST siap. F.S.: Riwayat dan status order ditampilkan jika ditemukan.
void menuCariBST(adrBST root, ListRelasi lr) {
    int nomor = inputInt("Nomor order: ");
    adrBST node = searchBST(root, nomor);
    if (node != NULL) {
        cout << node->info.nomorOrder << " | " << node->info.idPelanggan
             << " | " << node->info.waktuPesan << " | " << node->info.statusPesanan
             << " | Tagihan Rp " << calculateTotalBayarOrder(lr, nomor) << "\n";
    } else cout << "Order tidak ditemukan.\n";
}

// I.S.: LO, LR, dan BST siap. F.S.: Order terpilih dihapus dari kedua struktur.
void menuHapusBST(ListOrder &lo, ListRelasi &lr, adrBST &root) {
    int nomor = inputInt("Nomor order yang dihapus: ");
    if (findOrder(lo, nomor) != NULL) {
        deleteOrderByNomor(lo, lr, nomor);
        deleteBST(root, nomor);
    } else cout << "Order tidak ditemukan.\n";
}

// I.S.: BST siap. F.S.: Traversal yang dipilih ditampilkan.
void menuTraversalBST(adrBST root) {
    int pilihan = inputInt("1 In-order | 2 Pre-order | 3 Post-order | 4 Semua: ");
    if (pilihan == 1 || pilihan == 4) { cout << "In-order\n"; inOrderBST(root); }
    if (pilihan == 2 || pilihan == 4) { cout << "Pre-order\n"; preOrderBST(root); }
    if (pilihan == 3 || pilihan == 4) { cout << "Post-order\n"; postOrderBST(root); }
    if (pilihan < 1 || pilihan > 4) cout << "Pilihan tidak valid.\n";
}
