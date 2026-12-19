#ifndef LIST_H
#define LIST_H
#include "tipe_data.h"

typedef struct elmOrder *adrOrder;
typedef struct elmMenu *adrMenu;
typedef struct elmRelasi *adrRelasi;
struct elmOrder { infotypeOrder info; adrOrder next, prev; };
struct ListOrder { adrOrder first, last; };
struct elmMenu { infotypeMenu info; adrMenu next, prev; };
struct ListMenu { adrMenu first, last; };
struct elmRelasi { infotypeRelasi info; adrOrder parent; adrMenu child; adrRelasi next; };
struct ListRelasi { adrRelasi first; };

// Order dan Menu memakai doubly linked list. Relasi memakai singly linked list.
// I.S.: LO tersedia. F.S.: first dan last bernilai Nil.
void createListOrder(ListOrder &LO);

// I.S.: LM tersedia. F.S.: first dan last bernilai Nil.
void createListMenu(ListMenu &LM);

// I.S.: LR tersedia. F.S.: first bernilai Nil.
void createListRelasi(ListRelasi &LR);

// I.S.: LO terdefinisi. F.S.: Status kosong dikembalikan.
bool isEmptyOrder(ListOrder LO);

// I.S.: LM terdefinisi. F.S.: Status kosong dikembalikan.
bool isEmptyMenu(ListMenu LM);

// I.S.: LR terdefinisi. F.S.: Status kosong dikembalikan.
bool isEmptyRelasi(ListRelasi LR);

// I.S.: Data Order tersedia. F.S.: Alamat node Order baru dikembalikan.
adrOrder allocateOrder(infotypeOrder data);

// I.S.: Data Menu tersedia. F.S.: Alamat node Menu baru dikembalikan.
adrMenu allocateMenu(infotypeMenu data);

// I.S.: Parent, child, dan data relasi tersedia. F.S.: Alamat node relasi dikembalikan.
adrRelasi allocateRelasi(adrOrder P, adrMenu C, infotypeRelasi data);

// I.S.: P teralokasi. F.S.: P ditambahkan di akhir LO.
void insertLastOrder(ListOrder &LO, adrOrder P);

// I.S.: C teralokasi. F.S.: C ditambahkan di awal LM.
void insertFirstMenu(ListMenu &LM, adrMenu C);

// I.S.: R teralokasi. F.S.: R ditambahkan di awal LR.
void insertFirstRelasi(ListRelasi &LR, adrRelasi R);

// I.S.: LO terdefinisi. F.S.: Node pertama dilepas jika ada.
void deleteFirstOrder(ListOrder &LO, adrOrder &P);

// I.S.: LO terdefinisi. F.S.: Node terakhir dilepas jika ada.
void deleteLastOrder(ListOrder &LO, adrOrder &P);

// I.S.: LO tersedia, prec adalah anggota LO atau Nil. F.S.: Node setelah predecessor dilepas jika ada.
void deleteAfterOrder(ListOrder &LO, adrOrder prec, adrOrder &P);

// I.S.: LM terdefinisi. F.S.: Node pertama dilepas jika ada.
void deleteFirstMenu(ListMenu &LM, adrMenu &C);

// I.S.: LM terdefinisi. F.S.: Node terakhir dilepas jika ada.
void deleteLastMenu(ListMenu &LM, adrMenu &C);

// I.S.: LM tersedia, prec adalah anggota LM atau Nil. F.S.: Node setelah predecessor dilepas jika ada.
void deleteAfterMenu(ListMenu &LM, adrMenu prec, adrMenu &C);

// I.S.: LR terdefinisi. F.S.: Relasi pertama dilepas jika ada.
void deleteFirstRelasi(ListRelasi &LR, adrRelasi &R);

// I.S.: LR tersedia, prec adalah anggota LR atau Nil. F.S.: Relasi berikutnya dilepas jika ada.
void deleteAfterRelasi(ListRelasi &LR, adrRelasi prec, adrRelasi &R);

#endif
