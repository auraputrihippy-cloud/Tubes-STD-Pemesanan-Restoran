#include "pemesanan.h"
#include <iomanip>

// I.S.: Prompt tersedia. F.S.: Bilangan bulat hasil input dikembalikan.
int inputInt(string prompt) {
    int nilai = 0;
    bool selesai = false;
    while (!selesai) {
        cout << prompt;
        if (cin >> nilai) {
            selesai = true;
            cin.ignore(10000, '\n');
        } else if (cin.eof()) {
            nilai = 0;
            selesai = true;
        } else {
            cout << "Input tidak valid! Harap masukkan angka bulat." << endl;
            cin.clear();
            cin.ignore(10000, '\n');
        }
    }
    return nilai;
}

// I.S.: Prompt tersedia. F.S.: Satu baris teks hasil input dikembalikan.
string inputLine(string prompt) {
    string teks = "";
    cout << prompt;
    getline(cin, teks);
    return teks;
}

// I.S.: Judul tabel tersedia. F.S.: Header kolom BST ditampilkan.
void cetakHeaderTabelBST(string judul) {
    cout << "\n================ " << judul << " ================" << endl;
    cout << left << setw(10) << "NO ORDER"
         << setw(16) << "ID PELANGGAN"
         << setw(14) << "WAKTU PESAN"
         << setw(16) << "STATUS" << endl;
    cout << "--------------------------------------------------------" << endl;
}

// I.S.: Program siap menerima pilihan. F.S.: Daftar pilihan ditampilkan.
void tampilkanMenuUtama() {
    cout << "\n================================================================" << endl;
    cout << "     SISTEM PEMESANAN MENU RESTORAN (ONLINE) - MLL-02 & BST     " << endl;
    cout << "================================================================" << endl;
    cout << "--- MANAJEMEN MLL-02 (ORDER, MENU & RELASI) ---" << endl;
    cout << " [1]  Tambah Order Baru (Parent - Insert Last + Sync BST)" << endl;
    cout << " [2]  Tambah Menu Baru (Child - Insert First)" << endl;
    cout << " [3]  Tambah Item Pesanan / Relasi (Insert First)" << endl;
    cout << " [4]  Update Status Pesanan (Sinkron MLL & BST)" << endl;
    cout << " [5]  Hapus Order beserta Relasinya" << endl;
    cout << " [6]  Hapus Menu beserta Relasinya" << endl;
    cout << " [7]  Hapus Relasi Tertentu (Hapus Item dari Order)" << endl;
    cout << " [8]  Pencarian MLL (Cari Order / Cari Menu / Cek Relasi)" << endl;
    cout << " [9]  Tampilkan Data MLL (Order, Menu, Order->Menu, Menu->Order)" << endl;
    cout << " [10] Hitung Relasi (Jumlah Menu per Order & Order per Menu)" << endl;
    cout << "--- MANAJEMEN BST RIWAYAT TRANSAKSI (KEY: NOMOR ORDER) ---" << endl;
    cout << " [11] Insert Node Riwayat Order ke BST" << endl;
    cout << " [12] Cari Riwayat & Status Transaksi di BST" << endl;
    cout << " [13] Hapus Node dari BST (Kasus Daun, 1 Anak, 2 Anak)" << endl;
    cout << " [14] Traversal BST (In-Order, Pre-Order, Post-Order)" << endl;
    cout << " [15] Statistik BST (Min, Max, Tinggi Pohon, Jumlah Node)" << endl;
    cout << "--- FUNGSIONALITAS KHUSUS (TOPIK 13) ---" << endl;
    cout << " [16] Total Porsi per Menu & Menu Paling Diminati" << endl;
    cout << " [17] Menu Sering Dipesan Bersamaan dalam Satu Order" << endl;
    cout << " [18] Total Pendapatan per Menu" << endl;
    cout << " [19] Analisis Waktu Favorit Pemesanan Menu" << endl;
    cout << " [0]  Keluar Program" << endl;
    cout << "================================================================" << endl;
}

// I.S.: LO dan BST terinisialisasi. F.S.: Order baru dimasukkan ke kedua struktur jika valid.
void menuTambahOrder(ListOrder &LO, adrBST &root) {
    cout << "\n--- [1] TAMBAH ORDER BARU (INSERT LAST) ---" << endl;
    infotypeOrder data;
    data.nomorOrder = inputInt("Nomor Order (Angka Unik, misal 101) : ");

    if (findOrder(LO, data.nomorOrder) != NULL ||
        searchBST(root, data.nomorOrder) != NULL) {
        cout << "Gagal: Nomor Order #" << data.nomorOrder << " sudah terdaftar." << endl;
    } else {
        data.idPelanggan = inputLine("ID Pelanggan (misal CUST01)         : ");
        data.waktuPesan = inputLine("Waktu Pesan (HH:MM, misal 12:30)    : ");
        data.statusPesanan = inputLine("Status (Diproses/Selesai/Dibayar)   : ");

        adrOrder P = allocateOrder(data);
        insertLastOrder(LO, P);

        insertBST(root, data);
        cout << "Berhasil: Order #" << data.nomorOrder << " ditambahkan ke MLL dan BST." << endl;
    }
}

// I.S.: LM terinisialisasi. F.S.: Menu baru dimasukkan jika ID belum digunakan.
void menuTambahMenu(ListMenu &LM) {
    cout << "\n--- [2] TAMBAH MENU BARU (INSERT FIRST) ---" << endl;
    infotypeMenu data;
    data.idMenu = inputLine("ID Menu (Unik, misal MN01)          : ");

    if (findMenu(LM, data.idMenu) != NULL) {
        cout << "Gagal: Menu dengan ID '" << data.idMenu << "' sudah terdaftar." << endl;
    } else {
        data.namaMenu = inputLine("Nama Menu                           : ");
        data.kategori = inputLine("Kategori (Makanan/Minuman/Snack)    : ");
        data.hargaSatuan = inputInt("Harga Satuan (Rp)                   : ");

        adrMenu C = allocateMenu(data);
        insertFirstMenu(LM, C);
        cout << "Berhasil: Menu [" << data.idMenu << "] " << data.namaMenu << " ditambahkan." << endl;
    }
}

// I.S.: LO, LM, dan LR terinisialisasi. F.S.: Item pesanan ditambahkan atau data ditolak.
void menuTambahRelasi(ListOrder LO, ListMenu LM, ListRelasi &LR) {
    cout << "\n--- [3] TAMBAH ITEM PESANAN / RELASI (INSERT FIRST) ---" << endl;
    if (isEmptyOrder(LO) || isEmptyMenu(LM)) {
        cout << "Gagal: Pastikan minimal sudah ada 1 Order dan 1 Menu." << endl;
    } else {
        int noOrder = inputInt("Nomor Order Tujuan                  : ");
        adrOrder P = findOrder(LO, noOrder);
        if (P == NULL) {
            cout << "Gagal: Order #" << noOrder << " tidak ditemukan." << endl;
        } else {
            string idMenu = inputLine("ID Menu yang Dipesan                : ");
            adrMenu C = findMenu(LM, idMenu);
            if (C == NULL) {
                cout << "Gagal: Menu '" << idMenu << "' tidak ditemukan." << endl;
            } else {
                int porsi = inputInt("Jumlah Porsi                        : ");
                string catatan = inputLine("Catatan (isi '-' jika normal)       : ");

                if (porsi <= 0) {
                    cout << "Gagal: Jumlah porsi harus lebih dari 0." << endl;
                } else {
                    adrRelasi existing = findRelasi(LR, noOrder, C->info.idMenu);
                    if (existing != NULL) {
                        existing->info.jumlahPorsi += porsi;
                        if (catatan != "-" && catatan != "") {
                            if (existing->info.catatan == "-" || existing->info.catatan == "") {
                                existing->info.catatan = catatan;
                            } else {
                                existing->info.catatan = existing->info.catatan + "; " + catatan;
                            }
                        }
                        cout << "Menu sudah ada di Order #" << noOrder
                             << ". Jumlah porsi diakumulasi menjadi "
                             << existing->info.jumlahPorsi << "." << endl;
                    } else {
                        infotypeRelasi dataRel;
                        dataRel.nomorOrder = P->info.nomorOrder;
                        dataRel.jumlahPorsi = porsi;
                        dataRel.hargaSaatPesan = C->info.hargaSatuan;
                        dataRel.catatan = catatan;

                        adrRelasi R = allocateRelasi(P, C, dataRel);
                        insertFirstRelasi(LR, R);
                        cout << "Berhasil: [" << C->info.idMenu << "] " << C->info.namaMenu
                             << " (" << porsi << " porsi @ Rp " << dataRel.hargaSaatPesan
                             << ") ditambahkan ke Order #" << noOrder << "." << endl;
                    }
                }
            }
        }
    }
}

// I.S.: Data MLL tersedia. F.S.: Hasil pencarian/relasi ditampilkan.
void menuPencarianMLL(ListOrder LO, ListMenu LM, ListRelasi LR) {
    cout << "\n--- [8] PENCARIAN MLL ---" << endl;
    cout << " [1] Cari Order (Parent)" << endl;
    cout << " [2] Cari Menu (Child)" << endl;
    cout << " [3] Cek Apakah Order dan Menu Saling Berelasi" << endl;
    int sub = inputInt("Pilih sub-menu (1-3): ");

    if (sub == 1) {
        int noOrder = inputInt("Masukkan Nomor Order: ");
        adrOrder P = findOrder(LO, noOrder);
        if (P == NULL) {
            cout << "Order #" << noOrder << " tidak ditemukan." << endl;
        } else {
            cout << "Order Ditemukan -> #" << P->info.nomorOrder
                 << " | Pelanggan: " << P->info.idPelanggan
                 << " | Waktu: " << P->info.waktuPesan
                 << " | Status: " << P->info.statusPesanan
                 << " | Total Bayar: Rp " << calculateTotalBayarOrder(LR, noOrder) << endl;
        }
    } else if (sub == 2) {
        string idMenu = inputLine("Masukkan ID Menu: ");
        adrMenu C = findMenu(LM, idMenu);
        if (C == NULL) {
            cout << "Menu '" << idMenu << "' tidak ditemukan." << endl;
        } else {
            cout << "Menu Ditemukan -> [" << C->info.idMenu << "] " << C->info.namaMenu
                 << " | Kategori: " << C->info.kategori
                 << " | Harga: Rp " << C->info.hargaSatuan << endl;
        }
    } else if (sub == 3) {
        int noOrder = inputInt("Masukkan Nomor Order: ");
        string idMenu = inputLine("Masukkan ID Menu    : ");
        if (isRelated(LR, noOrder, idMenu)) {
            adrRelasi R = findRelasi(LR, noOrder, idMenu);
            cout << "BERELASI: Order #" << noOrder << " memesan ["
                 << R->child->info.idMenu << "] " << R->child->info.namaMenu
                 << " sebanyak " << R->info.jumlahPorsi << " porsi"
                 << " (Catatan: " << R->info.catatan << ")." << endl;
        } else {
            cout << "TIDAK BERELASI: Order #" << noOrder
                 << " tidak memesan Menu '" << idMenu << "'." << endl;
        }
    } else {
        cout << "Pilihan sub-menu tidak valid." << endl;
    }
}

// I.S.: Data MLL tersedia. F.S.: Tampilan sesuai pilihan dicetak.
void menuTampilkanMLL(ListOrder LO, ListMenu LM, ListRelasi LR) {
    cout << "\n--- [9] TAMPILKAN DATA MLL ---" << endl;
    cout << " [1] Tampilkan Semua Order (Parent)" << endl;
    cout << " [2] Tampilkan Semua Menu (Child)" << endl;
    cout << " [3] Tampilkan Semua Order beserta Menu-nya (Parent -> Child)" << endl;
    cout << " [4] Tampilkan Semua Menu beserta Order-nya (Child -> Parent)" << endl;
    int sub = inputInt("Pilih sub-menu (1-4): ");

    if (sub == 1) {
        showAllOrder(LO);
    } else if (sub == 2) {
        showAllMenu(LM);
    } else if (sub == 3) {
        showAllOrderWithMenu(LO, LR);
    } else if (sub == 4) {
        showAllMenuWithOrder(LM, LR);
    } else {
        cout << "Pilihan sub-menu tidak valid." << endl;
    }
}

// I.S.: Data MLL tersedia. F.S.: Jumlah relasi sesuai pilihan ditampilkan.
void menuHitungRelasi(ListOrder LO, ListMenu LM, ListRelasi LR) {
    cout << "\n--- [10] HITUNG JUMLAH RELASI ---" << endl;
    cout << " [1] Hitung Jumlah Jenis Menu (Child) dari Order Tertentu" << endl;
    cout << " [2] Hitung Jumlah Order (Parent) dari Menu Tertentu" << endl;
    int sub = inputInt("Pilih sub-menu (1-2): ");

    if (sub == 1) {
        int noOrder = inputInt("Masukkan Nomor Order: ");
        adrOrder P = findOrder(LO, noOrder);
        if (P == NULL) {
            cout << "Order #" << noOrder << " tidak ditemukan." << endl;
        } else {
            cout << "Order #" << noOrder << " memiliki "
                 << countMenuByOrder(LR, noOrder) << " jenis menu (child)." << endl;
        }
    } else if (sub == 2) {
        string idMenu = inputLine("Masukkan ID Menu: ");
        adrMenu C = findMenu(LM, idMenu);
        if (C == NULL) {
            cout << "Menu '" << idMenu << "' tidak ditemukan." << endl;
        } else {
            cout << "Menu [" << C->info.idMenu << "] " << C->info.namaMenu
                 << " dipesan pada " << countOrderByMenu(LR, C->info.idMenu)
                 << " transaksi order (parent)." << endl;
        }
    } else {
        cout << "Pilihan sub-menu tidak valid." << endl;
    }
}

// I.S.: BST terinisialisasi. F.S.: Node baru disisipkan jika key belum ada.
void menuInsertBST(adrBST &root) {
    cout << "\n--- [11] INSERT NODE RIWAYAT ORDER KE BST ---" << endl;
    infotypeOrder data;
    data.nomorOrder = inputInt("Nomor Order (Key BST)               : ");

    if (searchBST(root, data.nomorOrder) != NULL) {
        cout << "Gagal: Node dengan Nomor Order #" << data.nomorOrder << " sudah ada di BST." << endl;
    } else {
        data.idPelanggan = inputLine("ID Pelanggan                        : ");
        data.waktuPesan = inputLine("Waktu Pesan (HH:MM)                 : ");
        data.statusPesanan = inputLine("Status Pesanan                      : ");
        insertBST(root, data);
        cout << "Berhasil: Node Order #" << data.nomorOrder << " disisipkan ke BST." << endl;
    }
}

// I.S.: BST dan LR terinisialisasi. F.S.: Riwayat transaksi ditampilkan jika ditemukan.
void menuCariBST(adrBST root, ListRelasi LR) {
    cout << "\n--- [12] CARI RIWAYAT & STATUS TRANSAKSI DI BST ---" << endl;
    int noOrder = inputInt("Masukkan Nomor Order yang Dicari: ");
    adrBST hasil = searchBST(root, noOrder);

    if (hasil == NULL) {
        cout << "Riwayat Order #" << noOrder << " tidak ditemukan pada BST." << endl;
    } else {
        cout << "Riwayat Ditemukan pada BST:" << endl;
        cout << " * Nomor Order   : #" << hasil->info.nomorOrder << endl;
        cout << " * ID Pelanggan  : " << hasil->info.idPelanggan << endl;
        cout << " * Waktu Pesan   : " << hasil->info.waktuPesan
             << " (" << getSlotWaktu(hasil->info.waktuPesan) << ")" << endl;
        cout << " * Status Pesanan: " << hasil->info.statusPesanan << endl;
        int totalBayar = calculateTotalBayarOrder(LR, noOrder);
        if (totalBayar > 0) {
            cout << " * Total Tagihan : Rp " << totalBayar << endl;
        }
    }
}

// I.S.: BST terinisialisasi. F.S.: Node dengan key pilihan dihapus jika ada.
void menuHapusBST(adrBST &root) {
    cout << "\n--- [13] HAPUS NODE DARI BST ---" << endl;
    if (root == NULL) {
        cout << "BST masih kosong." << endl;
    } else {
        int noOrder = inputInt("Masukkan Nomor Order yang akan dihapus dari BST: ");
        if (searchBST(root, noOrder) == NULL) {
            cout << "Node Order #" << noOrder << " tidak ditemukan pada BST." << endl;
        } else {
            deleteBST(root, noOrder);
            cout << "Node Order #" << noOrder << " berhasil dihapus dari BST." << endl;
        }
    }
}

// I.S.: BST terinisialisasi. F.S.: Traversal pilihan dicetak.
void menuTraversalBST(adrBST root) {
    cout << "\n--- [14] TRAVERSAL BST ---" << endl;
    if (root == NULL) {
        cout << "BST masih kosong." << endl;
    } else {
        cout << " [1] In-Order   (Terurut Menanjak)" << endl;
        cout << " [2] Pre-Order  (Root -> Left -> Right)" << endl;
        cout << " [3] Post-Order (Left -> Right -> Root)" << endl;
        cout << " [4] Tampilkan Ketiganya" << endl;
        int sub = inputInt("Pilih jenis traversal (1-4): ");

        if (sub == 1 || sub == 4) {
            cetakHeaderTabelBST("BST IN-ORDER");
            inOrderBST(root);
        }
        if (sub == 2 || sub == 4) {
            cetakHeaderTabelBST("BST PRE-ORDER");
            preOrderBST(root);
        }
        if (sub == 3 || sub == 4) {
            cetakHeaderTabelBST("BST POST-ORDER");
            postOrderBST(root);
        }
        if (sub < 1 || sub > 4) {
            cout << "Pilihan traversal tidak valid." << endl;
        }
    }
}
