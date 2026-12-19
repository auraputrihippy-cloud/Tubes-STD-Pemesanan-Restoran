#include "list.h"

// I.S.: LO tersedia. F.S.: first dan last bernilai Nil.
void createListOrder(ListOrder &LO) {
    LO.first = Nil;
    LO.last = Nil;
}

// I.S.: LM tersedia. F.S.: first dan last bernilai Nil.
void createListMenu(ListMenu &LM) {
    LM.first = Nil;
    LM.last = Nil;
}

// I.S.: LR tersedia. F.S.: first bernilai Nil.
void createListRelasi(ListRelasi &LR) {
    LR.first = Nil;
}

// I.S.: LO terdefinisi. F.S.: Status kosong dikembalikan.
bool isEmptyOrder(ListOrder LO) {
    return (LO.first == Nil);
}

// I.S.: LM terdefinisi. F.S.: Status kosong dikembalikan.
bool isEmptyMenu(ListMenu LM) {
    return (LM.first == Nil);
}

// I.S.: LR terdefinisi. F.S.: Status kosong dikembalikan.
bool isEmptyRelasi(ListRelasi LR) {
    return (LR.first == Nil);
}

// I.S.: Data Order tersedia. F.S.: Alamat node Order baru dikembalikan.
adrOrder allocateOrder(infotypeOrder data) {
    adrOrder P = new elmOrder;
    P->info = data;
    P->next = Nil;
    P->prev = Nil;
    return P;
}

// I.S.: Data Menu tersedia. F.S.: Alamat node Menu baru dikembalikan.
adrMenu allocateMenu(infotypeMenu data) {
    adrMenu C = new elmMenu;
    C->info = data;
    C->next = Nil;
    C->prev = Nil;
    return C;
}

// I.S.: Parent, child, dan data relasi tersedia. F.S.: Alamat node relasi dikembalikan.
adrRelasi allocateRelasi(adrOrder P, adrMenu C, infotypeRelasi data) {
    adrRelasi R = new elmRelasi;
    R->info = data;
    R->parent = P;
    R->child = C;
    R->next = Nil;
    return R;
}

// I.S.: P teralokasi. F.S.: P ditambahkan di akhir LO.
void insertLastOrder(ListOrder &LO, adrOrder P) {
    if (P != Nil) {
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
    if (C != Nil) {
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
    if (R != Nil) {
        if (isEmptyRelasi(LR)) {
            LR.first = R;
        } else {
            R->next = LR.first;
            LR.first = R;
        }
    }
}

// I.S.: LO terdefinisi. F.S.: Node pertama dilepas jika ada.
void deleteFirstOrder(ListOrder &LO, adrOrder &P) {
    if (isEmptyOrder(LO)) {
        P = Nil;
    } else if (LO.first == LO.last) {
        P = LO.first;
        LO.first = Nil;
        LO.last = Nil;
    } else {
        P = LO.first;
        LO.first = P->next;
        LO.first->prev = Nil;
        P->next = Nil;
    }
}

// I.S.: LO terdefinisi. F.S.: Node terakhir dilepas jika ada.
void deleteLastOrder(ListOrder &LO, adrOrder &P) {
    if (isEmptyOrder(LO)) {
        P = Nil;
    } else if (LO.first == LO.last) {
        P = LO.last;
        LO.first = Nil;
        LO.last = Nil;
    } else {
        P = LO.last;
        LO.last = P->prev;
        LO.last->next = Nil;
        P->prev = Nil;
    }
}

// I.S.: LO dan predecessor tersedia. F.S.: Node setelah predecessor dilepas jika ada.
void deleteAfterOrder(ListOrder &LO, adrOrder prec, adrOrder &P) {
    if (prec == Nil || prec->next == Nil) {
        P = Nil;
    } else if (prec->next == LO.last) {
        deleteLastOrder(LO, P);
    } else {
        P = prec->next;
        prec->next = P->next;
        P->next->prev = prec;
        P->next = Nil;
        P->prev = Nil;
    }
}

// I.S.: LM terdefinisi. F.S.: Node pertama dilepas jika ada.
void deleteFirstMenu(ListMenu &LM, adrMenu &C) {
    if (isEmptyMenu(LM)) {
        C = Nil;
    } else if (LM.first == LM.last) {
        C = LM.first;
        LM.first = Nil;
        LM.last = Nil;
    } else {
        C = LM.first;
        LM.first = C->next;
        LM.first->prev = Nil;
        C->next = Nil;
    }
}

// I.S.: LM terdefinisi. F.S.: Node terakhir dilepas jika ada.
void deleteLastMenu(ListMenu &LM, adrMenu &C) {
    if (isEmptyMenu(LM)) {
        C = Nil;
    } else if (LM.first == LM.last) {
        C = LM.last;
        LM.first = Nil;
        LM.last = Nil;
    } else {
        C = LM.last;
        LM.last = C->prev;
        LM.last->next = Nil;
        C->prev = Nil;
    }
}

// I.S.: LM dan predecessor tersedia. F.S.: Node setelah predecessor dilepas jika ada.
void deleteAfterMenu(ListMenu &LM, adrMenu prec, adrMenu &C) {
    if (prec == Nil || prec->next == Nil) {
        C = Nil;
    } else if (prec->next == LM.last) {
        deleteLastMenu(LM, C);
    } else {
        C = prec->next;
        prec->next = C->next;
        C->next->prev = prec;
        C->next = Nil;
        C->prev = Nil;
    }
}

// I.S.: LR terdefinisi. F.S.: Relasi pertama dilepas jika ada.
void deleteFirstRelasi(ListRelasi &LR, adrRelasi &R) {
    if (isEmptyRelasi(LR)) {
        R = Nil;
    } else {
        R = LR.first;
        LR.first = R->next;
        R->next = Nil;
    }
}

// I.S.: LR dan predecessor tersedia. F.S.: Relasi berikutnya dilepas jika ada.
void deleteAfterRelasi(ListRelasi &LR, adrRelasi prec, adrRelasi &R) {
    if (LR.first == Nil || prec == Nil || prec->next == Nil) {
        R = Nil;
    } else {
        R = prec->next;
        prec->next = R->next;
        R->next = Nil;
    }
}
