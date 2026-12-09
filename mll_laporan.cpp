#include "pemesanan.h"
#include <iomanip>

// I.S.: LO, BST, nomor Order, dan status baru tersedia. F.S.: Status node yang cocok diperbarui.
void updateStatusOrder(ListOrder &LO, adrBST &root, int nomorOrder, string statusBaru) {
    adrOrder P = findOrder(LO, nomorOrder);
    adrBST B = searchBST(root, nomorOrder);

    if (P == NULL && B == NULL) {
        cout << "Order #" << nomorOrder << " tidak ditemukan." << endl;
    } else {
        if (P != NULL) {
            P->info.statusPesanan = statusBaru;
        }
        if (B != NULL) {
            B->info.statusPesanan = statusBaru;
        }
        cout << "Status Order #" << nomorOrder << " berhasil diperbarui menjadi '" << statusBaru << "'." << endl;
    }
}

// I.S.: LO terdefinisi. F.S.: Seluruh Order ditampilkan.
void showAllOrder(ListOrder LO) {
    cout << "\n==================== DAFTAR ORDER (PARENT) ====================" << endl;
    cout << left << setw(10) << "NO ORDER"
         << setw(16) << "ID PELANGGAN"
         << setw(14) << "WAKTU PESAN"
         << setw(16) << "STATUS" << endl;
    cout << "---------------------------------------------------------------" << endl;

    if (isEmptyOrder(LO)) {
        cout << "(Belum ada data order)" << endl;
    } else {
        adrOrder P = LO.first;
        while (P != NULL) {
            cout << left << setw(10) << P->info.nomorOrder
                 << setw(16) << P->info.idPelanggan
                 << setw(14) << P->info.waktuPesan
                 << setw(16) << P->info.statusPesanan << endl;
            P = P->next;
        }
    }
    cout << "===============================================================" << endl;
}

// I.S.: LM terdefinisi. F.S.: Seluruh Menu ditampilkan.
void showAllMenu(ListMenu LM) {
    cout << "\n======================== DAFTAR MENU (CHILD) ========================" << endl;
    cout << left << setw(10) << "ID MENU"
         << setw(26) << "NAMA MENU"
         << setw(14) << "KATEGORI"
         << setw(14) << "HARGA SATUAN" << endl;
    cout << "---------------------------------------------------------------------" << endl;

    if (isEmptyMenu(LM)) {
        cout << "(Belum ada data menu)" << endl;
    } else {
        adrMenu C = LM.first;
        while (C != NULL) {
            cout << left << setw(10) << C->info.idMenu
                 << setw(26) << C->info.namaMenu
                 << setw(14) << C->info.kategori
                 << "Rp " << C->info.hargaSatuan << endl;
            C = C->next;
        }
    }
    cout << "=====================================================================" << endl;
}

// I.S.: LO dan LR terdefinisi. F.S.: Order beserta Menu terkait ditampilkan.
void showAllOrderWithMenu(ListOrder LO, ListRelasi LR) {
    cout << "\n=============== DAFTAR SELURUH ORDER BESERTA MENU ===============" << endl;
    if (isEmptyOrder(LO)) {
        cout << "(Belum ada data order)" << endl;
    } else {
        adrOrder P = LO.first;
        while (P != NULL) {
            cout << "\n[Order #" << P->info.nomorOrder << "]"
                 << " | Pelanggan: " << P->info.idPelanggan
                 << " | Waktu: " << P->info.waktuPesan
                 << " (" << getSlotWaktu(P->info.waktuPesan) << ")"
                 << " | Status: " << P->info.statusPesanan << endl;

            adrRelasi R = LR.first;
            bool adaItem = false;
            int totalJenisMenu = 0, totalBayar = 0;

            while (R != NULL) {
                if (R->parent == P && R->child != NULL) {
                    int subtotal = R->info.jumlahPorsi * R->info.hargaSaatPesan;
                    totalBayar += subtotal;
                    totalJenisMenu++;
                    cout << "   -> [" << R->child->info.idMenu << "] "
                         << R->child->info.namaMenu
                         << " (" << R->info.jumlahPorsi << " x Rp " << R->info.hargaSaatPesan
                         << " = Rp " << subtotal << ")"
                         << " | Catatan: " << R->info.catatan << endl;
                    adaItem = true;
                }
                R = R->next;
            }

            if (!adaItem) {
                cout << "   -> (Belum ada item menu yang dipesan)" << endl;
            } else {
                cout << "   Total Jenis Menu: " << totalJenisMenu
                     << " | Total Bayar: Rp " << totalBayar << endl;
            }
            P = P->next;
        }
    }
    cout << "=================================================================" << endl;
}

// I.S.: LM dan LR terdefinisi. F.S.: Menu beserta Order terkait ditampilkan.
void showAllMenuWithOrder(ListMenu LM, ListRelasi LR) {
    cout << "\n=============== DAFTAR SELURUH MENU BESERTA ORDER ===============" << endl;
    if (isEmptyMenu(LM)) {
        cout << "(Belum ada data menu)" << endl;
    } else {
        adrMenu C = LM.first;
        while (C != NULL) {
            cout << "\n[" << C->info.idMenu << "] " << C->info.namaMenu
                 << " (" << C->info.kategori << " | Rp " << C->info.hargaSatuan << ")" << endl;

            adrRelasi R = LR.first;
            bool adaOrder = false;

            while (R != NULL) {
                if (R->child == C && R->parent != NULL) {
                    cout << "   -> Order #" << R->parent->info.nomorOrder
                         << " (Pelanggan: " << R->parent->info.idPelanggan
                         << ", Waktu: " << R->parent->info.waktuPesan
                         << ", Porsi: " << R->info.jumlahPorsi
                         << ", Status: " << R->parent->info.statusPesanan << ")" << endl;
                    adaOrder = true;
                }
                R = R->next;
            }

            if (!adaOrder) {
                cout << "   -> (Belum pernah dipesan)" << endl;
            } else {
                cout << "   Total Order Memesan Menu Ini: " << countOrderByMenu(LR, C->info.idMenu) << endl;
            }
            C = C->next;
        }
    }
    cout << "=================================================================" << endl;
}

// I.S.: LR dan nomor Order tersedia. F.S.: Jumlah Menu terkait dikembalikan.
int countMenuByOrder(ListRelasi LR, int nomorOrder) {
    int count = 0;
    adrRelasi R = LR.first;
    while (R != NULL) {
        if (R->parent != NULL && R->parent->info.nomorOrder == nomorOrder) {
            count++;
        }
        R = R->next;
    }
    return count;
}

// I.S.: LR dan ID Menu tersedia. F.S.: Jumlah Order terkait dikembalikan.
int countOrderByMenu(ListRelasi LR, string idMenu) {
    int count = 0;
    string target = toLowerString(idMenu);
    adrRelasi R = LR.first;
    while (R != NULL) {
        if (R->child != NULL && toLowerString(R->child->info.idMenu) == target) {
            count++;
        }
        R = R->next;
    }
    return count;
}

// I.S.: LR dan nomor Order tersedia. F.S.: Total tagihan dikembalikan.
int calculateTotalBayarOrder(ListRelasi LR, int nomorOrder) {
    int total = 0;
    adrRelasi R = LR.first;
    while (R != NULL) {
        if (R->parent != NULL && R->parent->info.nomorOrder == nomorOrder) {
            total += (R->info.jumlahPorsi * R->info.hargaSaatPesan);
        }
        R = R->next;
    }
    return total;
}
