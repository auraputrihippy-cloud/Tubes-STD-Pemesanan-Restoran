#include "pemesanan.h"
#include <iomanip>

// I.S.: LR dan node Menu tersedia. F.S.: Akumulasi porsi Menu dikembalikan.
int totalPorsiMenu(ListRelasi LR, adrMenu C) {
    int total = 0;
    adrRelasi R = LR.first;
    while (R != NULL) {
        if (R->child == C) total += R->info.jumlahPorsi;
        R = R->next;
    }
    return total;
}

// I.S.: LM dan LR terdefinisi. F.S.: Rekap porsi per Menu ditampilkan.
void hitungTotalPorsiPerMenu(ListMenu LM, ListRelasi LR) {
    cout << "\n============ TOTAL PORSI TERJUAL PER MENU ============" << endl;
    cout << left << setw(10) << "ID MENU"
         << setw(26) << "NAMA MENU"
         << setw(14) << "TOTAL PORSI" << endl;
    cout << "------------------------------------------------------" << endl;

    if (isEmptyMenu(LM)) {
        cout << "(Belum ada data menu)" << endl;
    } else {
        adrMenu C = LM.first;
        int maxPorsi = -1;

        while (C != NULL) {
            int totalPorsi = totalPorsiMenu(LR, C);
            cout << left << setw(10) << C->info.idMenu
                 << setw(26) << C->info.namaMenu
                 << setw(14) << totalPorsi << endl;

            if (totalPorsi > maxPorsi) {
                maxPorsi = totalPorsi;
            }
            C = C->next;
        }

        cout << "------------------------------------------------------" << endl;
        if (maxPorsi <= 0) {
            cout << "Belum ada porsi menu yang terjual." << endl;
        } else {
            cout << "Menu Paling Diminati (" << maxPorsi << " porsi):" << endl;
            C = LM.first;
            while (C != NULL) {
                int totalPorsi = totalPorsiMenu(LR, C);
                if (totalPorsi == maxPorsi) {
                    cout << " * [" << C->info.idMenu << "] " << C->info.namaMenu << endl;
                }
                C = C->next;
            }
        }
    }
    cout << "======================================================" << endl;
}

// I.S.: Relasi, Order, dan dua Menu tersedia. F.S.: Status kedua Menu dalam Order dikembalikan.
bool orderMemilikiKeduaMenu(ListRelasi LR, adrOrder P, adrMenu M1, adrMenu M2) {
    bool adaM1 = false, adaM2 = false;
    adrRelasi R = LR.first;
    while (R != NULL && (!adaM1 || !adaM2)) {
        if (R->parent == P) {
            if (R->child == M1) adaM1 = true;
            if (R->child == M2) adaM2 = true;
        }
        R = R->next;
    }
    return adaM1 && adaM2;
}

// I.S.: LO, LM, dan LR terdefinisi. F.S.: Frekuensi pasangan Menu dan nilai tertingginya ditampilkan.
void analisisMenuBersamaan(ListOrder LO, ListMenu LM, ListRelasi LR) {
    cout << "\n========= ANALISIS MENU YANG DIPESAN BERSAMAAN =========" << endl;
    if (isEmptyOrder(LO) || isEmptyMenu(LM) || isEmptyRelasi(LR)) {
        cout << "(Data order, menu, atau relasi belum mencukupi untuk analisis)" << endl;
    } else {
        int maxBersamaan = 0;
        bool adaPasangan = false;
        adrMenu M1 = LM.first;

        while (M1 != NULL) {
            adrMenu M2 = M1->next;
            while (M2 != NULL) {
                int frekuensi = 0;
                adrOrder P = LO.first;
                while (P != NULL) {
                    if (orderMemilikiKeduaMenu(LR, P, M1, M2)) frekuensi++;
                    P = P->next;
                }

                if (frekuensi > 0) {
                    adaPasangan = true;
                    cout << " - [" << M1->info.idMenu << "] " << M1->info.namaMenu
                         << " + [" << M2->info.idMenu << "] " << M2->info.namaMenu
                         << " : " << frekuensi << " order bersamaan" << endl;
                    if (frekuensi > maxBersamaan) maxBersamaan = frekuensi;
                }
                M2 = M2->next;
            }
            M1 = M1->next;
        }

        if (!adaPasangan) {
            cout << "Belum ada pasangan menu yang dipesan bersamaan dalam satu order." << endl;
        } else {
            cout << "Frekuensi pasangan tertinggi: " << maxBersamaan
                 << " order (lihat pasangan dengan nilai tersebut di atas)." << endl;
        }
    }
    cout << "========================================================" << endl;
}

// I.S.: LM dan LR terdefinisi. F.S.: Pendapatan per Menu ditampilkan.
void hitungPendapatanPerMenu(ListMenu LM, ListRelasi LR) {
    cout << "\n================ TOTAL PENDAPATAN PER MENU ================" << endl;
    cout << left << setw(10) << "ID MENU"
         << setw(26) << "NAMA MENU"
         << setw(20) << "TOTAL PENDAPATAN" << endl;
    cout << "-----------------------------------------------------------" << endl;

    if (isEmptyMenu(LM)) {
        cout << "(Belum ada data menu)" << endl;
    } else {
        int grandTotal = 0;
        adrMenu C = LM.first;
        while (C != NULL) {
            int pendapatan = 0;
            adrRelasi R = LR.first;
            while (R != NULL) {
                if (R->child == C) {
                    pendapatan += (R->info.jumlahPorsi * R->info.hargaSaatPesan);
                }
                R = R->next;
            }
            grandTotal += pendapatan;
            cout << left << setw(10) << C->info.idMenu
                 << setw(26) << C->info.namaMenu
                 << "Rp " << pendapatan << endl;
            C = C->next;
        }
        cout << "-----------------------------------------------------------" << endl;
        cout << "TOTAL PENDAPATAN KESELURUHAN: Rp " << grandTotal << endl;
    }
    cout << "===========================================================" << endl;
}

// I.S.: LM, LR, dan ID Menu tersedia. F.S.: Rekap waktu pemesanan ditampilkan.
void analisisWaktuFavoritMenu(ListMenu LM, ListRelasi LR, string idMenu) {
    adrMenu C = findMenu(LM, idMenu);
    cout << "\n=========== ANALISIS WAKTU FAVORIT PEMESANAN MENU ===========" << endl;

    if (C == NULL) {
        cout << "Menu dengan ID '" << idMenu << "' tidak ditemukan." << endl;
    } else {
        int pagi = 0, siang = 0, sore = 0, malam = 0;
        int porsiPagi = 0, porsiSiang = 0, porsiSore = 0, porsiMalam = 0;

        cout << "Menu: [" << C->info.idMenu << "] " << C->info.namaMenu << endl;
        cout << "Detail Pemesanan:" << endl;

        adrRelasi R = LR.first;
        bool adaData = false;
        while (R != NULL) {
            if (R->child == C && R->parent != NULL) {
                adaData = true;
                string slot = getSlotWaktu(R->parent->info.waktuPesan);
                cout << " - Order #" << R->parent->info.nomorOrder
                     << " | Waktu: " << R->parent->info.waktuPesan
                     << " (" << slot << ") | Porsi: " << R->info.jumlahPorsi << endl;

                if (slot == "Pagi") {
                    pagi++;
                    porsiPagi += R->info.jumlahPorsi;
                } else if (slot == "Siang") {
                    siang++;
                    porsiSiang += R->info.jumlahPorsi;
                } else if (slot == "Sore") {
                    sore++;
                    porsiSore += R->info.jumlahPorsi;
                } else if (slot == "Malam") {
                    malam++;
                    porsiMalam += R->info.jumlahPorsi;
                }
            }
            R = R->next;
        }

        if (!adaData) {
            cout << "(Menu ini belum memiliki riwayat pemesanan)" << endl;
        } else {
            cout << "-------------------------------------------------------------" << endl;
            cout << "Rekap Distribusi Waktu:" << endl;
            cout << " * Pagi  (05:00-10:59) : " << pagi << " transaksi (" << porsiPagi << " porsi)" << endl;
            cout << " * Siang (11:00-14:59) : " << siang << " transaksi (" << porsiSiang << " porsi)" << endl;
            cout << " * Sore  (15:00-17:59) : " << sore << " transaksi (" << porsiSore << " porsi)" << endl;
            cout << " * Malam (18:00-04:59) : " << malam << " transaksi (" << porsiMalam << " porsi)" << endl;

            int maxPorsi = porsiPagi;
            if (porsiSiang > maxPorsi) maxPorsi = porsiSiang;
            if (porsiSore > maxPorsi) maxPorsi = porsiSore;
            if (porsiMalam > maxPorsi) maxPorsi = porsiMalam;

            cout << "Waktu Favorit Pelanggan (" << maxPorsi << " porsi): ";
            bool pertama = true;
            if (porsiPagi == maxPorsi) {
                cout << "Pagi";
                pertama = false;
            }
            if (porsiSiang == maxPorsi) {
                if (!pertama) cout << ", ";
                cout << "Siang";
                pertama = false;
            }
            if (porsiSore == maxPorsi) {
                if (!pertama) cout << ", ";
                cout << "Sore";
                pertama = false;
            }
            if (porsiMalam == maxPorsi) {
                if (!pertama) cout << ", ";
                cout << "Malam";
            }
            cout << endl;
        }
    }
    cout << "=============================================================" << endl;
}

// I.S.: String waktu tersedia. F.S.: Slot waktu atau status tidak valid dikembalikan.
string getSlotWaktu(string waktuPesan) {
    string slot = "Tidak Valid";
    bool valid = waktuPesan.length() == 5 && waktuPesan[2] == ':';
    if (valid) {
        valid = waktuPesan[0] >= '0' && waktuPesan[0] <= '9' &&
                waktuPesan[1] >= '0' && waktuPesan[1] <= '9' &&
                waktuPesan[3] >= '0' && waktuPesan[3] <= '9' &&
                waktuPesan[4] >= '0' && waktuPesan[4] <= '9';
    }
    if (valid) {
        int jam = (waktuPesan[0] - '0') * 10 + waktuPesan[1] - '0';
        int menit = (waktuPesan[3] - '0') * 10 + waktuPesan[4] - '0';
        if (jam <= 23 && menit <= 59) {
            if (jam >= 5 && jam <= 10) slot = "Pagi";
            else if (jam <= 14 && jam >= 11) slot = "Siang";
            else if (jam <= 17 && jam >= 15) slot = "Sore";
            else slot = "Malam";
        }
    }
    return slot;
}

// I.S.: Teks tersedia. F.S.: Teks huruf kecil dikembalikan.
string toLowerString(string teks) {
    string hasil = "";
    for (size_t i = 0; i < teks.length(); i++) {
        if (teks[i] >= 'A' && teks[i] <= 'Z') {
            hasil += char(teks[i] + 32);
        } else {
            hasil += teks[i];
        }
    }
    return hasil;
}

// I.S.: Root BST terdefinisi. F.S.: Semua node dilepas dan root menjadi NULL.
void deleteAllBST(adrBST &root) {
    if (root != NULL) {
        deleteAllBST(root->left);
        deleteAllBST(root->right);
        delete root;
        root = NULL;
    }
}

// I.S.: Seluruh struktur terdefinisi. F.S.: Semua node MLL dan BST dilepas.
void dealokasiSemua(ListOrder &LO, ListMenu &LM, ListRelasi &LR, adrBST &root) {
    adrRelasi R = NULL;
    while (!isEmptyRelasi(LR)) {
        deleteFirstRelasi(LR, R);
        delete R;
    }

    adrOrder P = NULL;
    while (!isEmptyOrder(LO)) {
        deleteFirstOrder(LO, P);
        delete P;
    }

    adrMenu C = NULL;
    while (!isEmptyMenu(LM)) {
        deleteFirstMenu(LM, C);
        delete C;
    }

    deleteAllBST(root);
}