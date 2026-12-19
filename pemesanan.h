#ifndef PEMESANAN_H
#define PEMESANAN_H
#include "list.h"
#include "bst.h"

// I.S.: LO dan nomor Order tersedia. F.S.: Node yang cocok atau Nil dikembalikan.
adrOrder findOrder(ListOrder LO, int nomorOrder);

// I.S.: LM dan ID Menu tersedia. F.S.: Node yang cocok atau Nil dikembalikan.
adrMenu findMenu(ListMenu LM, string idMenu);

// I.S.: LR, nomor Order, dan ID Menu tersedia. F.S.: Relasi yang cocok atau Nil dikembalikan.
adrRelasi findRelasi(ListRelasi LR, int nomorOrder, string idMenu);

// I.S.: LR dan key relasi tersedia. F.S.: Status keterhubungan dikembalikan.
bool isRelated(ListRelasi LR, int nomorOrder, string idMenu);

// I.S.: LR dan nomor Order tersedia. F.S.: Semua relasi Order tersebut dihapus.
void deleteAllRelasiByOrder(ListRelasi &LR, int nomorOrder);

// I.S.: LR dan ID Menu tersedia. F.S.: Semua relasi Menu tersebut dihapus.
void deleteAllRelasiByMenu(ListRelasi &LR, string idMenu);

// I.S.: LO dan LR terinisialisasi. F.S.: Order dan relasinya dihapus dari MLL jika ditemukan.
void deleteOrderByNomor(ListOrder &LO, ListRelasi &LR, int nomorOrder);

// I.S.: LM dan LR terinisialisasi. F.S.: Menu dan relasinya dihapus jika ditemukan.
void deleteMenuByID(ListMenu &LM, ListRelasi &LR, string idMenu);

// I.S.: LR dan key relasi tersedia. F.S.: Relasi yang cocok dihapus jika ditemukan.
void deleteRelasiTertentu(ListRelasi &LR, int nomorOrder, string idMenu);

// I.S.: LO dan BST siap. F.S.: Status order pada keduanya diperbarui jika ada.
void updateStatusOrder(ListOrder &LO, adrBST &root, int nomorOrder, string statusBaru);

// I.S.: LO siap. F.S.: Semua order ditampilkan.
void showAllOrder(ListOrder LO);

// I.S.: LM siap. F.S.: Semua menu ditampilkan.
void showAllMenu(ListMenu LM);

// I.S.: LO dan LR siap. F.S.: Setiap order dan itemnya ditampilkan.
void showAllOrderWithMenu(ListOrder LO, ListRelasi LR);

// I.S.: LM dan LR siap. F.S.: Setiap menu dan order terkait ditampilkan.
void showAllMenuWithOrder(ListMenu LM, ListRelasi LR);

// I.S.: LR dan nomor order tersedia. F.S.: Jumlah jenis menu dikembalikan.
int countMenuByOrder(ListRelasi LR, int nomorOrder);

// I.S.: LR dan ID menu tersedia. F.S.: Jumlah order terkait dikembalikan.
int countOrderByMenu(ListRelasi LR, string idMenu);

// I.S.: LR dan nomor order tersedia. F.S.: Total tagihan dikembalikan.
long long calculateTotalBayarOrder(ListRelasi LR, int nomorOrder);

// I.S.: LR dan menu siap. F.S.: Total porsi menu dikembalikan.
long long totalPorsiMenu(ListRelasi LR, adrMenu C);

// I.S.: LM dan LR siap. F.S.: Total porsi dan menu terlaris ditampilkan.
void hitungTotalPorsiPerMenu(ListMenu LM, ListRelasi LR);

// I.S.: LO, LM, dan LR siap. F.S.: Frekuensi pasangan menu per order ditampilkan.
void analisisMenuBersamaan(ListOrder LO, ListMenu LM, ListRelasi LR);

// I.S.: LM dan LR siap. F.S.: Pendapatan dihitung memakai harga saat pesan.
void hitungPendapatanPerMenu(ListMenu LM, ListRelasi LR);

// I.S.: ID menu dan data tersedia. F.S.: Slot favorit berdasarkan jumlah porsi ditampilkan.
void analisisWaktuFavoritMenu(ListMenu LM, ListRelasi LR, string idMenu);

// I.S.: String waktu tersedia. F.S.: Slot waktu atau status tidak valid dikembalikan.
string getSlotWaktu(string waktuPesan);

// I.S.: Teks tersedia. F.S.: Teks huruf kecil dikembalikan.
string toLowerString(string teks);

// I.S.: Seluruh struktur terdefinisi. F.S.: Semua node MLL dan BST dilepas.
void dealokasiSemua(ListOrder &LO, ListMenu &LM, ListRelasi &LR, adrBST &root);

// I.S.: Input tersedia. F.S.: Angka valid dibaca, atau 0 saat EOF.
int inputInt(string prompt);

// I.S.: Input teks tersedia. F.S.: Satu baris dibaca.
string inputLine(string prompt);

// I.S.: Program siap. F.S.: Pilihan operasi ditampilkan.
void tampilkanMenuUtama(ostream &out);

// I.S.: LO dan BST siap. F.S.: Order unik masuk ke LO dan BST.
void menuTambahOrder(ListOrder &LO, adrBST &root);

// I.S.: LM siap. F.S.: Menu valid ditambahkan jika ID unik.
void menuTambahMenu(ListMenu &LM);

// I.S.: Order dan menu tersedia. F.S.: Item valid ditambahkan ke list relasi.
void menuTambahRelasi(ListOrder LO, ListMenu LM, ListRelasi &LR);

// I.S.: MLL siap. F.S.: Order, menu, atau keterhubungan ditampilkan.
void menuPencarianMLL(ListOrder LO, ListMenu LM, ListRelasi LR);

// I.S.: MLL siap. F.S.: Daftar yang dipilih ditampilkan.
void menuTampilkanMLL(ListOrder LO, ListMenu LM, ListRelasi LR);

// I.S.: MLL siap. F.S.: Jumlah relasi untuk data terpilih ditampilkan.
void menuHitungRelasi(ListOrder LO, ListMenu LM, ListRelasi LR);

// I.S.: BST siap. F.S.: Riwayat dan status order ditampilkan jika ditemukan.
void menuCariBST(adrBST root, ListRelasi LR);

// I.S.: LO, LR, dan BST siap. F.S.: Order terpilih dihapus dari kedua struktur.
void menuHapusBST(ListOrder &LO, ListRelasi &LR, adrBST &root);

// I.S.: BST siap. F.S.: Traversal yang dipilih ditampilkan.
void menuTraversalBST(adrBST root);

// I.S.: Struktur siap. F.S.: Pilihan pengguna dijalankan.
void prosesPilihan(int pilihan, ListOrder &LO, ListMenu &LM, ListRelasi &LR, adrBST &rootBST);

#endif
