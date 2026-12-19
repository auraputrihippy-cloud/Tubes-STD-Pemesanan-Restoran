#include "pemesanan.h"

// I.S.: Struktur siap. F.S.: Pilihan pengguna dijalankan.
void prosesPilihan(int pilihan, ListOrder &lo, ListMenu &lm, ListRelasi &lr, adrBST &root) {
    switch (pilihan) {
        case 1: menuTambahOrder(lo, root); break;
        case 2: menuTambahMenu(lm); break;
        case 3: menuTambahRelasi(lo, lm, lr); break;
        case 4: {
            int nomor = inputInt("Nomor order: ");
            string status = inputLine("Status baru: ");
            updateStatusOrder(lo, root, nomor, status);
            break;
        }
        case 5: {
            int nomor = inputInt("Nomor order: ");
            if (findOrder(lo, nomor) != NULL) {
                deleteOrderByNomor(lo, lr, nomor);
                deleteBST(root, nomor);
            } else cout << "Order tidak ditemukan.\n";
            break;
        }
        case 6: deleteMenuByID(lm, lr, inputLine("ID menu: ")); break;
        case 7: {
            int nomor = inputInt("Nomor order: ");
            string id = inputLine("ID menu: ");
            deleteRelasiTertentu(lr, nomor, id);
            break;
        }
        case 8: menuPencarianMLL(lo, lm, lr); break;
        case 9: menuTampilkanMLL(lo, lm, lr); break;
        case 10: menuHitungRelasi(lo, lm, lr); break;
        case 11: menuTambahOrder(lo, root); break;
        case 12: menuCariBST(root, lr); break;
        case 13: menuHapusBST(lo, lr, root); break;
        case 14: menuTraversalBST(root); break;
        case 15: showStatistikBST(root); break;
        case 16: hitungTotalPorsiPerMenu(lm, lr); break;
        case 17: analisisMenuBersamaan(lo, lm, lr); break;
        case 18: hitungPendapatanPerMenu(lm, lr); break;
        case 19: analisisWaktuFavoritMenu(lm, lr, inputLine("ID menu: ")); break;
        default: if (pilihan != 0) cout << "Pilihan tidak valid.\n";
    }
}

// I.S.: Program dimulai. F.S.: Semua node dibersihkan saat keluar.
int main() {
    ListOrder lo;
    ListMenu lm;
    ListRelasi lr;
    adrBST root;
    createListOrder(lo);
    createListMenu(lm);
    createListRelasi(lr);
    createBST(root);
    int pilihan = -1;
    while (pilihan != 0) {
        tampilkanMenuUtama(cout);
        pilihan = inputInt("Pilihan: ");
        prosesPilihan(pilihan, lo, lm, lr, root);
    }
    dealokasiSemua(lo, lm, lr, root);
    return 0;
}
