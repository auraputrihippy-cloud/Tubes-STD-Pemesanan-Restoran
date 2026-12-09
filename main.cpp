#include "pemesanan.h"

// I.S.: Pilihan dan seluruh struktur terinisialisasi. F.S.: Aksi menu dijalankan.
void prosesPilihan(int pilihan, ListOrder &LO, ListMenu &LM, ListRelasi &LR, adrBST &rootBST) {
    switch (pilihan) {
        case 1: menuTambahOrder(LO, rootBST); break;
        case 2: menuTambahMenu(LM); break;
        case 3: menuTambahRelasi(LO, LM, LR); break;
        case 4: {
            int noOrder = inputInt("Nomor Order: ");
            string status = inputLine("Status baru: ");
            updateStatusOrder(LO, rootBST, noOrder, status);
            break;
        }
        case 5: deleteOrderByNomor(LO, LR, inputInt("Nomor Order: ")); break;
        case 6: deleteMenuByID(LM, LR, inputLine("ID Menu: ")); break;
        case 7: {
            int noOrder = inputInt("Nomor Order: ");
            string idMenu = inputLine("ID Menu: ");
            deleteRelasiTertentu(LR, noOrder, idMenu);
            break;
        }
        case 8: menuPencarianMLL(LO, LM, LR); break;
        case 9: menuTampilkanMLL(LO, LM, LR); break;
        case 10: menuHitungRelasi(LO, LM, LR); break;
        case 11: menuInsertBST(rootBST); break;
        case 12: menuCariBST(rootBST, LR); break;
        case 13: menuHapusBST(rootBST); break;
        case 14: menuTraversalBST(rootBST); break;
        case 15: showStatistikBST(rootBST); break;
        case 16: hitungTotalPorsiPerMenu(LM, LR); break;
        case 17: analisisMenuBersamaan(LO, LM, LR); break;
        case 18: hitungPendapatanPerMenu(LM, LR); break;
        case 19:
            analisisWaktuFavoritMenu(LM, LR, inputLine("ID Menu: "));
            break;
        case 0:
            dealokasiSemua(LO, LM, LR, rootBST);
            cout << "Memori MLL-02 dan BST dibersihkan. Program selesai." << endl;
            break;
        default: cout << "Pilihan tidak valid (0-19)." << endl;
    }
}

// I.S.: Program dimulai. F.S.: Struktur dibersihkan setelah pengguna memilih keluar.
int main() {
    ListOrder LO;
    ListMenu LM;
    ListRelasi LR;
    adrBST rootBST;

    createListOrder(LO);
    createListMenu(LM);
    createListRelasi(LR);
    createBST(rootBST);

    int pilihan = -1;

    while (pilihan != 0) {
        tampilkanMenuUtama();
        pilihan = inputInt("Pilih menu (0-19): ");

        prosesPilihan(pilihan, LO, LM, LR, rootBST);
    }

    return 0;
}