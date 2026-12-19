#include "pemesanan.h"

// I.S.: LO dan BST siap. F.S.: Status order pada keduanya diperbarui jika ada.
void updateStatusOrder(ListOrder &lo, adrBST &root, int nomor, string status) {
    adrOrder p = findOrder(lo, nomor);
    adrBST b = searchBST(root, nomor);
    if (p != NULL && b != NULL && status != "") {
        p->info.statusPesanan = status;
        b->info.statusPesanan = status;
        cout << "Status diperbarui.\n";
    } else cout << "Order atau status tidak valid.\n";
}

// I.S.: LO siap. F.S.: Semua order ditampilkan.
void showAllOrder(ListOrder lo) {
    adrOrder p = lo.first;
    if (p == NULL) cout << "Belum ada order.\n";
    while (p != NULL) {
        cout << p->info.nomorOrder << " | " << p->info.idPelanggan << " | "
             << p->info.waktuPesan << " | " << p->info.statusPesanan << "\n";
        p = p->next;
    }
}

// I.S.: LM siap. F.S.: Semua menu ditampilkan.
void showAllMenu(ListMenu lm) {
    adrMenu c = lm.first;
    if (c == NULL) cout << "Belum ada menu.\n";
    while (c != NULL) {
        cout << c->info.idMenu << " | " << c->info.namaMenu << " | "
             << c->info.kategori << " | Rp " << c->info.hargaSatuan << "\n";
        c = c->next;
    }
}

// I.S.: LO dan LR siap. F.S.: Setiap order dan itemnya ditampilkan.
void showAllOrderWithMenu(ListOrder lo, ListRelasi lr) {
    adrOrder p = lo.first;
    while (p != NULL) {
        cout << "Order " << p->info.nomorOrder << " | " << p->info.idPelanggan << "\n";
        adrRelasi r = lr.first;
        while (r != NULL) {
            if (r->parent == p) {
                cout << "  " << r->child->info.namaMenu << " | " << r->info.jumlahPorsi
                     << " porsi @ Rp " << r->info.hargaSaatPesan
                     << " | " << r->info.catatan << "\n";
            }
            r = r->next;
        }
        cout << "  Total Rp " << calculateTotalBayarOrder(lr, p->info.nomorOrder) << "\n";
        p = p->next;
    }
    if (lo.first == NULL) cout << "Belum ada order.\n";
}

// I.S.: LM dan LR siap. F.S.: Setiap menu dan order terkait ditampilkan.
void showAllMenuWithOrder(ListMenu lm, ListRelasi lr) {
    adrMenu c = lm.first;
    while (c != NULL) {
        cout << c->info.namaMenu << "\n";
        adrRelasi r = lr.first;
        while (r != NULL) {
            if (r->child == c) {
                cout << "  Order " << r->parent->info.nomorOrder
                     << " | " << r->info.jumlahPorsi << " porsi\n";
            }
            r = r->next;
        }
        c = c->next;
    }
    if (lm.first == NULL) cout << "Belum ada menu.\n";
}

// I.S.: LR dan nomor order tersedia. F.S.: Jumlah jenis menu dikembalikan.
int countMenuByOrder(ListRelasi lr, int nomor) {
    int jumlah = 0;
    adrRelasi r = lr.first;
    while (r != NULL) {
        if (r->parent->info.nomorOrder == nomor) jumlah++;
        r = r->next;
    }
    return jumlah;
}

// I.S.: LR dan ID menu tersedia. F.S.: Jumlah order terkait dikembalikan.
int countOrderByMenu(ListRelasi lr, string id) {
    int jumlah = 0;
    string target = toLowerString(id);
    adrRelasi r = lr.first;
    while (r != NULL) {
        if (toLowerString(r->child->info.idMenu) == target) jumlah++;
        r = r->next;
    }
    return jumlah;
}

// I.S.: LR dan nomor order tersedia. F.S.: Total tagihan dikembalikan.
long long calculateTotalBayarOrder(ListRelasi lr, int nomor) {
    long long total = 0;
    adrRelasi r = lr.first;
    while (r != NULL) {
        if (r->parent->info.nomorOrder == nomor)
            total += 1LL * r->info.jumlahPorsi * r->info.hargaSaatPesan;
        r = r->next;
    }
    return total;
}
