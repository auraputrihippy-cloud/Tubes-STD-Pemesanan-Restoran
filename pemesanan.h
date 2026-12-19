#ifndef PEMESANAN_H
#define PEMESANAN_H

#include <iostream>
#include <string>

using namespace std;

struct infotypeOrder { int nomorOrder; string idPelanggan, waktuPesan, statusPesanan; };
struct infotypeMenu { string idMenu, namaMenu, kategori; int hargaSatuan; };
struct infotypeRelasi { int nomorOrder, jumlahPorsi, hargaSaatPesan; string catatan; };

typedef struct elmOrder *adrOrder;
typedef struct elmMenu *adrMenu;
typedef struct elmRelasi *adrRelasi;
typedef struct NodeBST *adrBST;

struct elmOrder { infotypeOrder info; adrOrder next, prev; };
struct ListOrder { adrOrder first, last; };
struct elmMenu { infotypeMenu info; adrMenu next, prev; };
struct ListMenu { adrMenu first, last; };
struct elmRelasi { infotypeRelasi info; adrOrder parent; adrMenu child; adrRelasi next; };
struct ListRelasi { adrRelasi first; };
struct NodeBST { infotypeOrder info; adrBST left, right; };

// I.S.: List terdefinisi atau belum diinisialisasi. F.S.: List siap digunakan.
void createListOrder(ListOrder &LO);
void createListMenu(ListMenu &LM);
void createListRelasi(ListRelasi &LR);
bool isEmptyOrder(ListOrder LO);
bool isEmptyMenu(ListMenu LM);
bool isEmptyRelasi(ListRelasi LR);
adrOrder allocateOrder(infotypeOrder data);
adrMenu allocateMenu(infotypeMenu data);
adrRelasi allocateRelasi(adrOrder P, adrMenu C, infotypeRelasi data);

// I.S.: Elemen teralokasi. F.S.: Elemen ditautkan ke list sesuai strategi insert.
void insertLastOrder(ListOrder &LO, adrOrder P);
void insertFirstMenu(ListMenu &LM, adrMenu C);
void insertFirstRelasi(ListRelasi &LR, adrRelasi R);
adrOrder findOrder(ListOrder LO, int nomorOrder);
adrMenu findMenu(ListMenu LM, string idMenu);
adrRelasi findRelasi(ListRelasi LR, int nomorOrder, string idMenu);
bool isRelated(ListRelasi LR, int nomorOrder, string idMenu);

// I.S.: List berisi elemen yang mungkin dihapus. F.S.: Elemen dilepas; alamat hasil dikembalikan.
void deleteFirstOrder(ListOrder &LO, adrOrder &P);
void deleteLastOrder(ListOrder &LO, adrOrder &P);
void deleteAfterOrder(ListOrder &LO, adrOrder prec, adrOrder &P);
void deleteFirstMenu(ListMenu &LM, adrMenu &C);
void deleteLastMenu(ListMenu &LM, adrMenu &C);
void deleteAfterMenu(ListMenu &LM, adrMenu prec, adrMenu &C);
void deleteFirstRelasi(ListRelasi &LR, adrRelasi &R);
void deleteAfterRelasi(ListRelasi &LR, adrRelasi prec, adrRelasi &R);
void deleteAllRelasiByOrder(ListRelasi &LR, int nomorOrder);
void deleteAllRelasiByMenu(ListRelasi &LR, string idMenu);
void deleteOrderByNomor(ListOrder &LO, ListRelasi &LR, int nomorOrder);
void deleteMenuByID(ListMenu &LM, ListRelasi &LR, string idMenu);
void deleteRelasiTertentu(ListRelasi &LR, int nomorOrder, string idMenu);

// I.S.: Data Order dapat tersimpan di MLL dan/atau BST. F.S.: Status pada node yang ada diperbarui.
void updateStatusOrder(ListOrder &LO, adrBST &root, int nomorOrder, string statusBaru);
void showAllOrder(ListOrder LO);
void showAllMenu(ListMenu LM);
void showAllOrderWithMenu(ListOrder LO, ListRelasi LR);
void showAllMenuWithOrder(ListMenu LM, ListRelasi LR);
int countMenuByOrder(ListRelasi LR, int nomorOrder);
int countOrderByMenu(ListRelasi LR, string idMenu);
long long calculateTotalBayarOrder(ListRelasi LR, int nomorOrder);

// I.S.: root BST terdefinisi. F.S.: Operasi BST dijalankan pada root.
void createBST(adrBST &root);
adrBST allocateBST(infotypeOrder data);
void insertBST(adrBST &root, infotypeOrder data);
adrBST searchBST(adrBST root, int nomorOrder);
adrBST findMinBST(adrBST root);
adrBST findMaxBST(adrBST root);
void deleteBST(adrBST &root, int nomorOrder);
void inOrderBST(adrBST root);
void preOrderBST(adrBST root);
void postOrderBST(adrBST root);
int heightBST(adrBST root);
int countNodesBST(adrBST root);
void showStatistikBST(adrBST root);

// I.S.: Data relasi/menu/order tersedia. F.S.: Hasil analisis ditampilkan.
long long totalPorsiMenu(ListRelasi LR, adrMenu C);
void hitungTotalPorsiPerMenu(ListMenu LM, ListRelasi LR);
void analisisMenuBersamaan(ListOrder LO, ListMenu LM, ListRelasi LR);
void hitungPendapatanPerMenu(ListMenu LM, ListRelasi LR);
void analisisWaktuFavoritMenu(ListMenu LM, ListRelasi LR, string idMenu);
string getSlotWaktu(string waktuPesan);
string toLowerString(string teks);
void deleteAllBST(adrBST &root);
void dealokasiSemua(ListOrder &LO, ListMenu &LM, ListRelasi &LR, adrBST &root);

// I.S.: Struktur telah diinisialisasi. F.S.: Handler menu menjalankan operasi yang dipilih.
int inputInt(string prompt);
string inputLine(string prompt);
void tampilkanMenuUtama(ostream &out);
void menuTambahOrder(ListOrder &LO, adrBST &root);
void menuTambahMenu(ListMenu &LM);
void menuTambahRelasi(ListOrder LO, ListMenu LM, ListRelasi &LR);
void menuPencarianMLL(ListOrder LO, ListMenu LM, ListRelasi LR);
void menuTampilkanMLL(ListOrder LO, ListMenu LM, ListRelasi LR);
void menuHitungRelasi(ListOrder LO, ListMenu LM, ListRelasi LR);
void menuCariBST(adrBST root, ListRelasi LR);
void menuHapusBST(ListOrder &LO, ListRelasi &LR, adrBST &root);
void menuTraversalBST(adrBST root);
void prosesPilihan(int pilihan, ListOrder &LO, ListMenu &LM, ListRelasi &LR, adrBST &rootBST);

#endif
