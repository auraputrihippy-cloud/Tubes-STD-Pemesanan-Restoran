#ifndef TIPE_DATA_H
#define TIPE_DATA_H
#include <iostream>
#include <string>
using namespace std;
#define Nil NULL

struct infotypeOrder { int nomorOrder; string idPelanggan, waktuPesan, statusPesanan; };
struct infotypeMenu { string idMenu, namaMenu, kategori; int hargaSatuan; };
struct infotypeRelasi { int nomorOrder, jumlahPorsi, hargaSaatPesan; string catatan; };

#endif
