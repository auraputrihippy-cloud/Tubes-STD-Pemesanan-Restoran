#include "pemesanan.h"

// I.S.: LR dan menu siap. F.S.: Total porsi menu dikembalikan.
long long totalPorsiMenu(ListRelasi lr, adrMenu c) {
    long long total = 0;
    adrRelasi r = lr.first;
    while (r != Nil) {
        if (r->child == c) total += r->info.jumlahPorsi;
        r = r->next;
    }
    return total;
}

// I.S.: LM dan LR siap. F.S.: Total porsi dan menu terlaris ditampilkan.
void hitungTotalPorsiPerMenu(ListMenu lm, ListRelasi lr) {
    long long terbanyak = 0;
    adrMenu c = lm.first;
    while (c != Nil) {
        long long total = totalPorsiMenu(lr, c);
        cout << c->info.namaMenu << " | " << total << " porsi\n";
        if (total > terbanyak) terbanyak = total;
        c = c->next;
    }
    if (terbanyak == 0) cout << "Belum ada pesanan.\n";
    else {
        cout << "Paling diminati: ";
        c = lm.first;
        while (c != Nil) {
            if (totalPorsiMenu(lr, c) == terbanyak) cout << c->info.namaMenu << " ";
            c = c->next;
        }
        cout << "\n";
    }
}

// I.S.: LO, LM, dan LR siap. F.S.: Frekuensi pasangan menu per order ditampilkan.
void analisisMenuBersamaan(ListOrder lo, ListMenu lm, ListRelasi lr) {
    int tertinggi = 0;
    adrMenu a = lm.first;
    while (a != Nil) {
        adrMenu b = a->next;
        while (b != Nil) {
            int jumlah = 0;
            adrOrder p = lo.first;
            while (p != Nil) {
                int nomor = p->info.nomorOrder;
                if (findRelasi(lr, nomor, a->info.idMenu) != Nil &&
                    findRelasi(lr, nomor, b->info.idMenu) != Nil) jumlah++;
                p = p->next;
            }
            if (jumlah > 0) cout << a->info.namaMenu << " + " << b->info.namaMenu
                                 << " | " << jumlah << " order\n";
            if (jumlah > tertinggi) tertinggi = jumlah;
            b = b->next;
        }
        a = a->next;
    }
    if (tertinggi == 0) cout << "Belum ada pasangan menu.\n";
    else cout << "Frekuensi tertinggi: " << tertinggi << " order\n";
}

// I.S.: LM dan LR siap. F.S.: Pendapatan dihitung memakai harga saat pesan.
void hitungPendapatanPerMenu(ListMenu lm, ListRelasi lr) {
    adrMenu c = lm.first;
    while (c != Nil) {
        long long total = 0;
        adrRelasi r = lr.first;
        while (r != Nil) {
            if (r->child == c) total += 1LL * r->info.jumlahPorsi * r->info.hargaSaatPesan;
            r = r->next;
        }
        cout << c->info.namaMenu << " | Rp " << total << "\n";
        c = c->next;
    }
}

// I.S.: ID menu dan data tersedia. F.S.: Slot favorit berdasarkan jumlah porsi ditampilkan.
void analisisWaktuFavoritMenu(ListMenu lm, ListRelasi lr, string id) {
    adrMenu c = findMenu(lm, id);
    if (c == Nil) cout << "Menu tidak ditemukan.\n";
    else {
        string slot[4] = {"Pagi", "Siang", "Sore", "Malam"};
        long long porsi[4] = {0, 0, 0, 0};
        adrRelasi r = lr.first;
        while (r != Nil) {
            if (r->child == c) {
                string waktu = getSlotWaktu(r->parent->info.waktuPesan);
                for (int i = 0; i < 4; i++)
                    if (waktu == slot[i]) porsi[i] += r->info.jumlahPorsi;
            }
            r = r->next;
        }
        long long tertinggi = 0;
        for (int i = 0; i < 4; i++) {
            cout << slot[i] << " | " << porsi[i] << " porsi\n";
            if (porsi[i] > tertinggi) tertinggi = porsi[i];
        }
        if (tertinggi == 0) cout << "Belum ada pesanan.\n";
        else {
            cout << "Waktu favorit: ";
            for (int i = 0; i < 4; i++)
                if (porsi[i] == tertinggi) cout << slot[i] << " ";
            cout << "\n";
        }
    }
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

// I.S.: Seluruh struktur terdefinisi. F.S.: Semua node MLL dan BST dilepas.
void dealokasiSemua(ListOrder &LO, ListMenu &LM, ListRelasi &LR, adrBST &root) {
    adrRelasi R = Nil;
    while (!isEmptyRelasi(LR)) {
        deleteFirstRelasi(LR, R);
        delete R;
    }

    adrOrder P = Nil;
    while (!isEmptyOrder(LO)) {
        deleteFirstOrder(LO, P);
        delete P;
    }

    adrMenu C = Nil;
    while (!isEmptyMenu(LM)) {
        deleteFirstMenu(LM, C);
        delete C;
    }

    deleteAllBST(root);
}