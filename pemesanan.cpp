#include "pemesanan.h"

// I.S.: LO tersedia. F.S.: first dan last bernilai NULL.
void createListOrder(ListOrder &LO) {
    LO.first = NULL;
    LO.last = NULL;
}

// I.S.: LM tersedia. F.S.: first dan last bernilai NULL.
void createListMenu(ListMenu &LM) {
    LM.first = NULL;
    LM.last = NULL;
}

// I.S.: LR tersedia. F.S.: first bernilai NULL.
void createListRelasi(ListRelasi &LR) {
    LR.first = NULL;
}

// I.S.: LO terdefinisi. F.S.: Status kosong dikembalikan.
bool isEmptyOrder(ListOrder LO) {
    return (LO.first == NULL);
}

// I.S.: LM terdefinisi. F.S.: Status kosong dikembalikan.
bool isEmptyMenu(ListMenu LM) {
    return (LM.first == NULL);
}

// I.S.: LR terdefinisi. F.S.: Status kosong dikembalikan.
bool isEmptyRelasi(ListRelasi LR) {
    return (LR.first == NULL);
}

// I.S.: Data Order tersedia. F.S.: Alamat node Order baru dikembalikan.
adrOrder allocateOrder(infotypeOrder data) {
    adrOrder P = new elmOrder;
    P->info = data;
    P->next = NULL;
    P->prev = NULL;
    return P;
}

// I.S.: Data Menu tersedia. F.S.: Alamat node Menu baru dikembalikan.
adrMenu allocateMenu(infotypeMenu data) {
    adrMenu C = new elmMenu;
    C->info = data;
    C->next = NULL;
    C->prev = NULL;
    return C;
}

// I.S.: Parent, child, dan data relasi tersedia. F.S.: Alamat node relasi dikembalikan.
adrRelasi allocateRelasi(adrOrder P, adrMenu C, infotypeRelasi data) {
    adrRelasi R = new elmRelasi;
    R->info = data;
    R->parent = P;
    R->child = C;
    R->next = NULL;
    return R;
}

// I.S.: P teralokasi. F.S.: P ditambahkan di akhir LO.
void insertLastOrder(ListOrder &LO, adrOrder P) {
    if (P != NULL) {
        if (isEmptyOrder(LO)) {
            LO.first = P;
            LO.last = P;
        } else {
            P->prev = LO.last;
            LO.last->next = P;
            LO.last = P;
        }
    }
}

// I.S.: C teralokasi. F.S.: C ditambahkan di awal LM.
void insertFirstMenu(ListMenu &LM, adrMenu C) {
    if (C != NULL) {
        if (isEmptyMenu(LM)) {
            LM.first = C;
            LM.last = C;
        } else {
            C->next = LM.first;
            LM.first->prev = C;
            LM.first = C;
        }
    }
}

// I.S.: R teralokasi. F.S.: R ditambahkan di awal LR.
void insertFirstRelasi(ListRelasi &LR, adrRelasi R) {
    if (R != NULL) {
        if (isEmptyRelasi(LR)) {
            LR.first = R;
        } else {
            R->next = LR.first;
            LR.first = R;
        }
    }
}

// I.S.: LO dan nomor Order tersedia. F.S.: Node yang cocok atau NULL dikembalikan.
adrOrder findOrder(ListOrder LO, int nomorOrder) {
    adrOrder P = LO.first;
    adrOrder hasil = NULL;
    while (P != NULL && hasil == NULL) {
        if (P->info.nomorOrder == nomorOrder) {
            hasil = P;
        } else {
            P = P->next;
        }
    }
    return hasil;
}

// I.S.: LM dan ID Menu tersedia. F.S.: Node yang cocok atau NULL dikembalikan.
adrMenu findMenu(ListMenu LM, string idMenu) {
    adrMenu C = LM.first;
    adrMenu hasil = NULL;
    string target = toLowerString(idMenu);
    while (C != NULL && hasil == NULL) {
        if (toLowerString(C->info.idMenu) == target) {
            hasil = C;
        } else {
            C = C->next;
        }
    }
    return hasil;
}

// I.S.: LR, nomor Order, dan ID Menu tersedia. F.S.: Relasi yang cocok atau NULL dikembalikan.
adrRelasi findRelasi(ListRelasi LR, int nomorOrder, string idMenu) {
    adrRelasi R = LR.first;
    adrRelasi hasil = NULL;
    string targetMenu = toLowerString(idMenu);
    while (R != NULL && hasil == NULL) {
        if (R->parent != NULL && R->child != NULL &&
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
    return (findRelasi(LR, nomorOrder, idMenu) != NULL);
}

// I.S.: LO terdefinisi. F.S.: Node pertama dilepas jika ada.
void deleteFirstOrder(ListOrder &LO, adrOrder &P) {
    if (isEmptyOrder(LO)) {
        P = NULL;
    } else if (LO.first == LO.last) {
        P = LO.first;
        LO.first = NULL;
        LO.last = NULL;
    } else {
        P = LO.first;
        LO.first = P->next;
        LO.first->prev = NULL;
        P->next = NULL;
    }
}

// I.S.: LO terdefinisi. F.S.: Node terakhir dilepas jika ada.
void deleteLastOrder(ListOrder &LO, adrOrder &P) {
    if (isEmptyOrder(LO)) {
        P = NULL;
    } else if (LO.first == LO.last) {
        P = LO.last;
        LO.first = NULL;
        LO.last = NULL;
    } else {
        P = LO.last;
        LO.last = P->prev;
        LO.last->next = NULL;
        P->prev = NULL;
    }
}

// I.S.: LO dan predecessor tersedia. F.S.: Node setelah predecessor dilepas jika ada.
void deleteAfterOrder(ListOrder &LO, adrOrder prec, adrOrder &P) {
    if (prec == NULL || prec->next == NULL) {
        P = NULL;
    } else if (prec->next == LO.last) {
        deleteLastOrder(LO, P);
    } else {
        P = prec->next;
        prec->next = P->next;
        P->next->prev = prec;
        P->next = NULL;
        P->prev = NULL;
    }
}

// I.S.: LM terdefinisi. F.S.: Node pertama dilepas jika ada.
void deleteFirstMenu(ListMenu &LM, adrMenu &C) {
    if (isEmptyMenu(LM)) {
        C = NULL;
    } else if (LM.first == LM.last) {
        C = LM.first;
        LM.first = NULL;
        LM.last = NULL;
    } else {
        C = LM.first;
        LM.first = C->next;
        LM.first->prev = NULL;
        C->next = NULL;
    }
}

// I.S.: LM terdefinisi. F.S.: Node terakhir dilepas jika ada.
void deleteLastMenu(ListMenu &LM, adrMenu &C) {
    if (isEmptyMenu(LM)) {
        C = NULL;
    } else if (LM.first == LM.last) {
        C = LM.last;
        LM.first = NULL;
        LM.last = NULL;
    } else {
        C = LM.last;
        LM.last = C->prev;
        LM.last->next = NULL;
        C->prev = NULL;
    }
}

// I.S.: LM dan predecessor tersedia. F.S.: Node setelah predecessor dilepas jika ada.
void deleteAfterMenu(ListMenu &LM, adrMenu prec, adrMenu &C) {
    if (prec == NULL || prec->next == NULL) {
        C = NULL;
    } else if (prec->next == LM.last) {
        deleteLastMenu(LM, C);
    } else {
        C = prec->next;
        prec->next = C->next;
        C->next->prev = prec;
        C->next = NULL;
        C->prev = NULL;
    }
}

// I.S.: LR terdefinisi. F.S.: Relasi pertama dilepas jika ada.
void deleteFirstRelasi(ListRelasi &LR, adrRelasi &R) {
    if (isEmptyRelasi(LR)) {
        R = NULL;
    } else {
        R = LR.first;
        LR.first = R->next;
        R->next = NULL;
    }
}

// I.S.: LR dan predecessor tersedia. F.S.: Relasi berikutnya dilepas jika ada.
void deleteAfterRelasi(ListRelasi &LR, adrRelasi prec, adrRelasi &R) {
    if (LR.first == NULL || prec == NULL || prec->next == NULL) {
        R = NULL;
    } else {
        R = prec->next;
        prec->next = R->next;
        R->next = NULL;
    }
}

// I.S.: LR dan nomor Order tersedia. F.S.: Semua relasi Order tersebut dihapus.
void deleteAllRelasiByOrder(ListRelasi &LR, int nomorOrder) {
    adrRelasi curr = LR.first;
    adrRelasi prev = NULL;
    while (curr != NULL) {
        if (curr->parent != NULL && curr->parent->info.nomorOrder == nomorOrder) {
            adrRelasi del = NULL;
            if (prev == NULL) {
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
    adrRelasi prev = NULL;
    string target = toLowerString(idMenu);
    while (curr != NULL) {
        if (curr->child != NULL && toLowerString(curr->child->info.idMenu) == target) {
            adrRelasi del = NULL;
            if (prev == NULL) {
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
    if (target == NULL) {
        cout << "Order #" << nomorOrder << " tidak ditemukan pada MLL." << endl;
    } else {
        deleteAllRelasiByOrder(LR, nomorOrder);
        adrOrder del = NULL;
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
    if (target == NULL) {
        cout << "Menu dengan ID '" << idMenu << "' tidak ditemukan." << endl;
    } else {
        string idAsli = target->info.idMenu;
        deleteAllRelasiByMenu(LR, idAsli);
        adrMenu del = NULL;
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
    adrRelasi prev = NULL;
    bool found = false;
    string targetMenu = toLowerString(idMenu);

    while (curr != NULL && !found) {
        if (curr->parent != NULL && curr->child != NULL &&
            curr->parent->info.nomorOrder == nomorOrder &&
            toLowerString(curr->child->info.idMenu) == targetMenu) {
            found = true;
        } else {
            prev = curr;
            curr = curr->next;
        }
    }

    if (found) {
        adrRelasi del = NULL;
        if (prev == NULL) {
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
