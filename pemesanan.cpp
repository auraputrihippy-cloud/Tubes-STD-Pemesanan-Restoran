#include "pemesanan.h"

// I.S.: LO dan nomor Order tersedia. F.S.: Node yang cocok atau Nil dikembalikan.
adrOrder findOrder(ListOrder LO, int nomorOrder) {
    adrOrder P = LO.first;
    adrOrder hasil = Nil;
    while (P != Nil && hasil == Nil) {
        if (P->info.nomorOrder == nomorOrder) {
            hasil = P;
        } else {
            P = P->next;
        }
    }
    return hasil;
}

// I.S.: LM dan ID Menu tersedia. F.S.: Node yang cocok atau Nil dikembalikan.
adrMenu findMenu(ListMenu LM, string idMenu) {
    adrMenu C = LM.first;
    adrMenu hasil = Nil;
    string target = toLowerString(idMenu);
    while (C != Nil && hasil == Nil) {
        if (toLowerString(C->info.idMenu) == target) {
            hasil = C;
        } else {
            C = C->next;
        }
    }
    return hasil;
}

// I.S.: LR, nomor Order, dan ID Menu tersedia. F.S.: Relasi yang cocok atau Nil dikembalikan.
adrRelasi findRelasi(ListRelasi LR, int nomorOrder, string idMenu) {
    adrRelasi R = LR.first;
    adrRelasi hasil = Nil;
    string targetMenu = toLowerString(idMenu);
    while (R != Nil && hasil == Nil) {
        if (R->parent != Nil && R->child != Nil &&
            R->parent->info.nomorOrder == nomorOrder &&
            toLowerString(R->child->info.idMenu) == targetMenu) {
            hasil = R;
        } else {
            R = R->next;
        }
    }
    return hasil;
}

// I.S.: LR dan key relasi tersedia. F.S.: Status keterhubungan dikembalikan.
bool isRelated(ListRelasi LR, int nomorOrder, string idMenu) {
    return (findRelasi(LR, nomorOrder, idMenu) != Nil);
}

// I.S.: LR dan nomor Order tersedia. F.S.: Semua relasi Order tersebut dihapus.
void deleteAllRelasiByOrder(ListRelasi &LR, int nomorOrder) {
    adrRelasi curr = LR.first;
    adrRelasi prev = Nil;
    while (curr != Nil) {
        if (curr->parent != Nil && curr->parent->info.nomorOrder == nomorOrder) {
            adrRelasi del = Nil;
            if (prev == Nil) {
                deleteFirstRelasi(LR, del);
                curr = LR.first;
            } else {
                deleteAfterRelasi(LR, prev, del);
                curr = prev->next;
            }
            delete del;
        } else {
            prev = curr;
            curr = curr->next;
        }
    }
}

// I.S.: LR dan ID Menu tersedia. F.S.: Semua relasi Menu tersebut dihapus.
void deleteAllRelasiByMenu(ListRelasi &LR, string idMenu) {
    adrRelasi curr = LR.first;
    adrRelasi prev = Nil;
    string target = toLowerString(idMenu);
    while (curr != Nil) {
        if (curr->child != Nil && toLowerString(curr->child->info.idMenu) == target) {
            adrRelasi del = Nil;
            if (prev == Nil) {
                deleteFirstRelasi(LR, del);
                curr = LR.first;
            } else {
                deleteAfterRelasi(LR, prev, del);
                curr = prev->next;
            }
            delete del;
        } else {
            prev = curr;
            curr = curr->next;
        }
    }
}

// I.S.: LO dan LR terinisialisasi. F.S.: Order dan relasinya dihapus dari MLL jika ditemukan.
void deleteOrderByNomor(ListOrder &LO, ListRelasi &LR, int nomorOrder) {
    adrOrder target = findOrder(LO, nomorOrder);
    if (target == Nil) {
        cout << "Order #" << nomorOrder << " tidak ditemukan pada MLL." << endl;
    } else {
        deleteAllRelasiByOrder(LR, nomorOrder);
        adrOrder del = Nil;
        if (target == LO.first) {
            deleteFirstOrder(LO, del);
        } else if (target == LO.last) {
            deleteLastOrder(LO, del);
        } else {
            deleteAfterOrder(LO, target->prev, del);
        }
        delete del;
        cout << "Order #" << nomorOrder << " beserta seluruh item relasinya berhasil dihapus dari MLL." << endl;
    }
}

// I.S.: LM dan LR terinisialisasi. F.S.: Menu dan relasinya dihapus jika ditemukan.
void deleteMenuByID(ListMenu &LM, ListRelasi &LR, string idMenu) {
    adrMenu target = findMenu(LM, idMenu);
    if (target == Nil) {
        cout << "Menu dengan ID '" << idMenu << "' tidak ditemukan." << endl;
    } else {
        string idAsli = target->info.idMenu;
        deleteAllRelasiByMenu(LR, idAsli);
        adrMenu del = Nil;
        if (target == LM.first) {
            deleteFirstMenu(LM, del);
        } else if (target == LM.last) {
            deleteLastMenu(LM, del);
        } else {
            deleteAfterMenu(LM, target->prev, del);
        }
        delete del;
        cout << "Menu '" << idAsli << "' beserta seluruh relasinya berhasil dihapus." << endl;
    }
}

// I.S.: LR dan key relasi tersedia. F.S.: Relasi yang cocok dihapus jika ditemukan.
void deleteRelasiTertentu(ListRelasi &LR, int nomorOrder, string idMenu) {
    adrRelasi curr = LR.first;
    adrRelasi prev = Nil;
    bool found = false;
    string targetMenu = toLowerString(idMenu);

    while (curr != Nil && !found) {
        if (curr->parent != Nil && curr->child != Nil &&
            curr->parent->info.nomorOrder == nomorOrder &&
            toLowerString(curr->child->info.idMenu) == targetMenu) {
            found = true;
        } else {
            prev = curr;
            curr = curr->next;
        }
    }

    if (found) {
        adrRelasi del = Nil;
        if (prev == Nil) {
            deleteFirstRelasi(LR, del);
        } else {
            deleteAfterRelasi(LR, prev, del);
        }
        delete del;
        cout << "Relasi antara Order #" << nomorOrder << " dan Menu '" << idMenu << "' berhasil dihapus." << endl;
    } else {
        cout << "Relasi antara Order #" << nomorOrder << " dan Menu '" << idMenu << "' tidak ditemukan." << endl;
    }
}
