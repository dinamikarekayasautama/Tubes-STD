#ifndef GAME_H_INCLUDED
#define GAME_H_INCLUDED
#include <iostream>
#include <string>
using namespace std;

typedef struct elemenPelanggan *adrPelanggan;
typedef struct elemenBarang *adrBarang;
typedef struct elemenRelasi *adrRelasi;

struct barang {
    int idBarang;
    string namaBarang;
    int harga;
    int stok;
};

struct pelanggan {
    int idPelanggan;
    string namaPelanggan;
};

struct relasi {
    int jumlahBarang;
};

struct elemenBarang {
    barang info;
    adrBarang next;
    adrBarang prev;
    adrRelasi nextRelasi;
};

struct elemenPelanggan {
    pelanggan info;
    adrPelanggan next;
    adrPelanggan prev;
};

struct elemenRelasi {
    relasi info;
    adrRelasi next;
    adrBarang nextBarang;
    adrPelanggan nextPelanggan;
};

struct ListBarang {
    adrBarang first;
    adrBarang last;
};

struct ListPelanggan {
    adrPelanggan first;
    adrPelanggan last;
};

//----------Fungsi-fungsi utk game----------//
void startGame(ListBarang &B, ListPelanggan &P, int money, int day);
void cls();
void openShop(ListBarang &B, ListPelanggan &P, int day, int &money);
void manageInventory(ListBarang &B, ListPelanggan &P, int money, int day);
void susunInventoryAwal(ListBarang &B);
void serveCustomer(ListBarang &B, ListPelanggan &P, adrBarang b, adrPelanggan p, int &money, int &revenue, int day);
void nextDay(int day, int revenue, int money, ListBarang B, ListPelanggan P, int startingBalance);

//----------Fungsi-fungsi utk list barang----------//
void createListBarang(ListBarang &B);
void displayListBarang(ListBarang B);
void addElemenBarang(adrBarang p, ListBarang &B);
adrBarang createElemenBarang(int harga, int idBarang, string namaBarang, int stok);
adrBarang randomBarang(ListBarang P);
adrBarang searchBarang(ListBarang B, int id);
void deleteBarang(ListBarang &B, int id);

//----------Fungsi-fungsi utk list pelanggan----------//
void createListPelanggan(ListPelanggan &P);
void susunanPelanggan(ListPelanggan &P);
void addElemenPelanggan(adrPelanggan p, ListPelanggan &P);
adrPelanggan createElemenPelanggan(int idPelanggan, string namaPelanggan);
adrPelanggan randomPelanggan(ListPelanggan P);

//----------Fungsi-fungsi utk list relasi----------//
adrRelasi createElemenRelasi(adrBarang b, adrPelanggan p);
void addElemenRelasi(adrRelasi r, adrBarang b);
adrRelasi searchElemenRelasi(adrBarang b, adrPelanggan p);
void displayRelasi(ListBarang B);

#endif //GAME_H_INCLUDED
