#ifndef BST_H
#define BST_H
#include "tipe_data.h"

typedef struct NodeBST *adrBST;
struct NodeBST { infotypeOrder info; adrBST left, right; };

// I.S.: Root BST tersedia. F.S.: Root bernilai Nil.
void createBST(adrBST &root);

// I.S.: Data Order tersedia. F.S.: Alamat node BST baru dikembalikan.
adrBST allocateBST(infotypeOrder data);

// I.S.: BST dan data Order tersedia. F.S.: Node disisipkan menurut nomor Order.
void insertBST(adrBST &root, infotypeOrder data);

// I.S.: BST dan key tersedia. F.S.: Node yang cocok atau Nil dikembalikan.
adrBST searchBST(adrBST root, int nomorOrder);

// I.S.: Root BST tersedia. F.S.: Node ber-key minimum atau Nil dikembalikan.
adrBST findMinBST(adrBST root);

// I.S.: Root BST tersedia. F.S.: Node ber-key maksimum atau Nil dikembalikan.
adrBST findMaxBST(adrBST root);

// I.S.: BST dan key tersedia. F.S.: Node dengan key tersebut dihapus jika ada.
void deleteBST(adrBST &root, int nomorOrder);

// I.S.: Root BST terdefinisi. F.S.: Isi BST dicetak secara in-order.
void inOrderBST(adrBST root);

// I.S.: Root BST terdefinisi. F.S.: Isi BST dicetak secara pre-order.
void preOrderBST(adrBST root);

// I.S.: Root BST terdefinisi. F.S.: Isi BST dicetak secara post-order.
void postOrderBST(adrBST root);

// I.S.: Root BST terdefinisi. F.S.: Tinggi BST dikembalikan.
int heightBST(adrBST root);

// I.S.: Root BST terdefinisi. F.S.: Jumlah node BST dikembalikan.
int countNodesBST(adrBST root);

// I.S.: BST terdefinisi. F.S.: Statistik BST ditampilkan.
void showStatistikBST(adrBST root);

// I.S.: Root BST terdefinisi. F.S.: Semua node dilepas dan root menjadi Nil.
void deleteAllBST(adrBST &root);

// I.S.: Node tersedia. F.S.: Data node dicetak.
void cetakDataBST(adrBST node);
#endif
