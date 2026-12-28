#include <iostream>
#include <iomanip> //untuk atur lebar ruang pada format penulisan setw()
#include <windows.h> //untuk keperluan character 
#include <cstdlib> //untuk keperluan cls dan system pause
#include <ctime> //untuk keperluan random pelanggan
#include "game.h"

using namespace std;

void startGame(ListBarang &B, ListPelanggan &P, int money, int day){
//F.S terdefinisi string decision sebagai inputan yang mewakili aksi user
//I.S Menampilkan judul dan opsi game

    int decision; 
    cls ();
    string spasi = "                                        ";
    cout << spasi <<"┌─────────────────────────────────────────────────────────────────────────────────────────────────────────────────────────────────────────────────┐" << endl;
    cout << spasi <<"                             ⊹₊˚‧︵‿₊୨ᰔ୧₊‿︵‧˚₊⊹                 WELCOME TO YOUR MARKET                ⊹₊˚‧︵‿₊୨ᰔ୧₊‿︵‧˚₊⊹           " << endl;
    cout << endl;
    cout << endl;
    cout << endl;
    cout << spasi << " ┌─┐                                                                      GRAB                                                           ┌─┐ " << endl;
    cout << spasi << "   └─────────┐                                                            YOUR                                                 ┌─────────┘   " << endl;
    cout << spasi << "   │ ┌─┬─┬─┐ │                                                            CART                                                 │ ┌─┬─┬─┐ │   " << endl;
    cout << spasi << "   │ └─┴─┴─┘ │                                                           LET'S                                                 │ └─┴─┴─┘ │   " << endl;
    cout << spasi << "   └─────────┘                                                             GO                                                  └─────────┘   " << endl;
    cout << spasi << "    (o)   (o)                                                             SHOP!                                                 (o)   (o)    " << endl;
    cout << endl;
    cout << spasi << "                               +∘.‿︵+୭ৎ+︵‿.∘+                                                         +∘.‿︵+୭ৎ+︵‿.∘+" << endl;
    cout << spasi << "└────────────────────────────────────────────────────────────────────────────────────────────────────────────────────────────────────────────────┘" << endl;
    cout << endl;
    cout << spasi << "[1] 🥬 Open Shop" << endl;
    cout << spasi << "[2] 🧆 Manage Inventory" << endl;
    cout << spasi << "[3] 😵 Exit Game" << endl;
    cout << spasi << "Choose your action: " ;
    cin >> decision ;

    if (decision == 1) {
        openShop(B, P, day, money);
    }else if (decision == 2) {
        manageInventory(B, P, money, day);
    }else if (decision == 3){
        exit(0);
    }else{
        startGame(B, P, day, money);
    }
}

void cls() {
/* digunakan untuk menghapus tampilan terminal yang tidak perlu */

    system("cls");
}


void openShop(ListBarang &B, ListPelanggan &P, int day, int &money) {
//I.S 
//F.S memulai game dari progress yang paling pertama, barang2 yang ada di susunanInventoryAwal balik kesetelah semula//

    string spasi;
    int revenue = 0;
    int startingBalance = money;

    for (int i=0 ; i<5 ; i++) {
        cls();
        spasi = "                                        ";
        cout << spasi << " ˚₊‧꒰ა  MY SHOP  ໒꒱ ‧₊˚ " << endl;
        cout << endl;
        cout << spasi <<"┌───────┐" << endl;
        cout << spasi << "DAY: " << day << endl;
        cout << spasi <<"└───────┘" << endl;
        cout << endl;
        cout << spasi << "┌───────────┐" << endl;
        cout << spasi << " MONEY: " << money << endl;
        cout << spasi << "└───────────┘" << endl;
        cout << endl;
        cout << endl;
        cout << spasi << "꒷꒦︶꒷꒦︶ ๋ ࣭ ⭑꒷꒦                     ꒷꒦︶꒷꒦︶ ๋ ࣭ ⭑꒷꒦" << endl;
        cout << spasi << "Items in my shelves                " << endl;
        displayListBarang(B);

        cout << spasi << "Customer Request                 " << endl;

        adrPelanggan p;
        p = randomPelanggan(P);
        cout << spasi << "Customer-" << i+1 << " : " << p->info.namaPelanggan << endl;
        adrBarang b;
        b = randomBarang(B);
        cout << spasi << "Request : I'd like to buy a " << b->info.namaBarang << "!" << endl ;

        cout << " " << endl;

        cout << spasi << "[1] Serve customer" << endl;
        cout << spasi << "[2] Skip customer " << endl;
        cout << spasi << "Chose your action: " << endl;
        cout << spasi << "╰┈➤ ";

        int decision;
        cin >> decision;
        if (decision == 1) {
            serveCustomer(B, P, b, p, money, revenue, day);
        }else if (decision == 2) {
            cout << spasi << "Customer skipped." << endl;
            cout << spasi;
            system("pause");
        }
    }
    
    nextDay(day, revenue, money, B, P, startingBalance);
}

void nextDay(int day, int revenue, int money, ListBarang B, ListPelanggan P, int startingBalance) {
    string spasi;

    cls();
    spasi = "                                        ";
    cout << spasi << "Day " << day << " has ended! here's your daily report" << endl; 
    cout << " " << endl;
    cout << spasi << "Total revenue : $" << revenue << endl;
    cout << spasi << "Starting balance : $" << startingBalance << endl;
    cout << spasi << "Ending balance : $" << revenue + startingBalance << endl;

    cout << " " << endl;
    cout << spasi << "Sales history : " << endl;
    displayRelasi(B);

    cout << " " << endl;
    cout << spasi << "Day " << day+1 << " is about to begin!" << endl;
    cout << spasi << "Get ready to open your shop and welcome new customers 🍒" << endl;
    displayListBarang(B);
    cout << " " << endl;

    int decision;
    cout << spasi << "[1] Continue for the next day" << endl;
    cout << spasi << "[2] Exit game" << endl; 
    cout << spasi << "Chose your action: " << endl;
    cout << spasi << "╰┈➤ ";

    cin >> decision;
    if (decision == 1) {
        openShop(B, P, day+1, money);
    }else if (decision == 2){
        startGame(B, P, money, day);
    }
}

void serveCustomer(ListBarang &B, ListPelanggan &P, adrBarang b, adrPelanggan k, int &money, int &revenue, int day) {
    adrBarang p;
    adrRelasi r;
    string spasi;
    int decision;
    
    spasi = "                                        ";
    if (b->info.stok > 1) {
        r = searchElemenRelasi(b, k);
        if (r!=nullptr) {
            r->info.jumlahBarang = r->info.jumlahBarang + 1;
        }else {
            r = createElemenRelasi(b, k);
            addElemenRelasi(r, b);
        }
        r = createElemenRelasi(b, k);
        p = searchBarang(B, b->info.idBarang);
        p->info.stok = p->info.stok - 1;
        money = money + p->info.harga;
        revenue = revenue + p->info.harga;
    } else if (b->info.stok == 1) {
        r = createElemenRelasi(b, k);
        money = money + b->info.harga;
        revenue = revenue + b->info.harga;
        deleteBarang(B, b->info.idBarang);
    } else {
        cls();

        cout << spasi << " ˚₊‧꒰ა  MY SHOP  ໒꒱ ‧₊˚ " << endl;
        cout << endl;
        cout << spasi <<"┌───────┐" << endl;
        cout << spasi << "DAY: " << day << endl;
        cout << spasi <<"└───────┘" << endl;
        cout << endl;
        cout << spasi << "┌───────────┐" << endl;
        cout << spasi << " MONEY: " << money << endl;
        cout << spasi << "└───────────┘" << endl;
        cout << endl;
        cout << endl;
        cout << spasi << "꒷꒦︶꒷꒦︶ ๋ ࣭ ⭑꒷꒦                     ꒷꒦︶꒷꒦︶ ๋ ࣭ ⭑꒷꒦" << endl;
        cout << spasi << "Items in my shelves                " << endl;

        displayListBarang(B);
        cout << " " << endl;
        cout << spasi << "You don't have enough stock 🥲" << endl;
        cout << spasi << "[1] Skip customer " << endl;
        cout << spasi << "[2] Manage inventory" << endl; 
        cout << spasi << "Chose your action: " ;

        cin >> decision;
        if (decision == 2) {
            manageInventory(B, P, money, day);
        }
    }
}

void manageInventory(ListBarang &B, ListPelanggan &P, int money, int day) {
    int choice;
    int id, tambahStock, hargaBaru, harga, stok;
    string nama;
    adrBarang curr, prev, baru;
    string spasi = "                                        ";

    cls();
    cout << spasi << spasi << " ˚₊‧꒰ა  MANAGE INVENTORY  ໒꒱ ‧₊˚ " << endl;
    displayListBarang(B);

    cout << spasi << "[1] Restock item" << endl;
    cout << spasi << "[2] Update item price" << endl;
    cout << spasi << "[3] Add new item" << endl;
    cout << spasi << "[4] Delete item" << endl;
    cout << spasi << "[5] Back" << endl;
    cout << spasi << "Choose your action: " << endl;
    cout << spasi << "╰┈➤ ";
    cin >> choice;

    if (choice == 1) {
        if (B.first == nullptr){
            cout << spasi << "Inventory is empty 🥺" << endl;
        }else{
            curr = nullptr;
            while (curr == nullptr){
                cout << spasi << "Enter item ID: ";
                cin >> id;
                curr = searchBarang(B, id);
                if (curr == nullptr){
                    cout << spasi << "Item not found, please enter an available ID" << endl;
                    cout << spasi;
                    system("pause");
                }
            }
            cout << spasi << "Add stock amount (must be greater than 0): ";
            cin >> tambahStock;
            curr->info.stok = curr->info.stok + tambahStock;
            cout << spasi << "for " << curr->info.namaBarang << " with ID " << curr->info.idBarang << " stock updated to " << curr->info.stok << ". " << endl;
        }
        cout << spasi;
        system("pause");
        manageInventory(B, P, money, day);
    }else if (choice == 2) {
        if (B.first == nullptr){
            cout << spasi << "Inventory is empty 🥺" << endl;
        }else{
            curr = nullptr;
            while (curr == nullptr){
                cout << spasi << "Enter item ID: ";
                cin >> id;
                curr = searchBarang(B, id);
                if (curr == nullptr){
                    cout << spasi << "Item not found, please enter an available ID" << endl;
                    cout << spasi;
                    system("pause");
                }
            }
            cout << spasi << "New Price (must be greater than 0): ";
            cin >> hargaBaru;
            curr->info.harga = hargaBaru;
            cout << spasi << "for " << curr->info.namaBarang << " with ID " << curr->info.idBarang << " Price updated to " << curr->info.harga << ". " << endl;
        }
        cout << spasi;
        system("pause");
        manageInventory(B, P, money, day);
    }else if (choice == 3){
        cout << spasi << "Enter new item ID: ";
        cin >> id;

        if (searchBarang(B, id) != nullptr) {
            cout << spasi << "ID already exists." << endl;
        }else{
            cout << spasi << "Item name (no spaces): ";
            cin >> nama;
            cout << spasi << "Price (must be greater than 0): ";
            cin >> harga;
            cout << spasi << "Initial stock (must be greater than 0): ";
            cin >> stok;

            baru = createElemenBarang(harga, id, nama, stok);
            addElemenBarang(baru, B);
            cout << spasi << "Item added." << endl;
            
        }
        cout << spasi;
        system("pause");
        manageInventory(B, P, money, day);
    }else if (choice == 4){
        if (B.first == nullptr){
            cout << spasi << "Inventory is empty 🥺" << endl;
        }else{
            curr = nullptr;
            while (curr == nullptr){
                cout << spasi << "Enter item ID: ";
                cin >> id;
                curr = searchBarang(B, id);
                if (curr == nullptr){
                    cout << spasi << "Item not found, please enter an available ID" << endl;
                    cout << spasi;
                    system("pause");
                }
            }
            if (curr == B.first && curr == B.last) {
                B.first = nullptr;
                B.last = nullptr;
            }else if (curr == B.first) {
                B.first = curr->next;
                B.first->prev = nullptr;
            }else if (curr == B.last) {
                prev = curr->prev;
                B.last = prev;
                B.last->next = nullptr;
            }else{
                prev = curr->prev;
                prev->next = curr->next;
                curr->next->prev = prev;
            }
            delete curr;
            cout << spasi << "Item deleted." << endl;
        }
        cout << spasi;
        system("pause");
        manageInventory(B, P, money, day);
    }else if (choice == 5){
        startGame(B, P, money, day);
    }else{
        manageInventory(B, P, money, day);
    }
    
}     



//----------Fungsi-fungsi utk list barang----------//
void createListBarang(ListBarang &B) {
    B.first = nullptr;
    B.last = nullptr;
}

adrBarang createElemenBarang(int harga, int idBarang, string namaBarang, int stok) {
//I.S terdefinisi x info barang 
//F.S menghasilkan sebuah elemen baru dengan pointer p
    adrBarang p;
    p = new elemenBarang;

    p->info.harga = harga;
    p->info.idBarang = idBarang;
    p->info.namaBarang = namaBarang;
    p->info.stok = stok;
    p->next = nullptr;
    p->nextRelasi = nullptr;
    p->prev = nullptr;

    return p;
}

void addElemenBarang(adrBarang p, ListBarang &B) {
//I.S terdefinisi sebuah elemen dengan pointer p dan list barang
//F.S menambahkan elemen baru di urutan terakhir
    if (B.first == nullptr) {
        B.first = p;
        B.last = p;
    }else {
        adrBarang q;
        q = B.first;
        while (q->next != nullptr) {
            q = q->next;
        }
        q->next = p;
        B.last = p;
        p->prev = q;
    }
}

adrBarang searchBarang(ListBarang B, int id) {
    adrBarang p;

    p = B.first;
    while (p != nullptr && p->info.idBarang != id) {
        p = p->next;
    }

    return p;
}

void displayListBarang(ListBarang B){
//I.S terdefinisi sebuah list tidak kosong 
//F.S menampilkan seluruh data dalam list
    adrBarang k;
    string spasi;
    spasi = "                                        ";
    k = B.first;
    cout << spasi << "┌───────────────────────────────────────┐" << endl;
    while (k != nullptr) {
        cout << spasi << left << setw(3) << "│ " << k->info.idBarang << " " << "│ " << left << setw(10) << k->info.namaBarang << "│ Cost:" << setw(5) << k->info.harga << "│ Stock: " << setw(3) << k->info.stok << "│" << endl;
        k = k->next;
    }
    cout << spasi << "└───────────────────────────────────────┘" << endl;
    cout << endl;


}

void susunInventoryAwal(ListBarang &B) {
//I.S terdefinisi sebuah list 
//F.S membentuk sebuah list awal, barang yang disediakan di awal game
    adrBarang p;

    p = createElemenBarang(15, 1, "Grape", 3);
    addElemenBarang(p, B);

    p = createElemenBarang(15, 2, "Mango", 3);
    addElemenBarang(p, B);

    p = createElemenBarang(15, 3, "Watermelon", 3);
    addElemenBarang(p, B);

    p = createElemenBarang(15, 4, "Orange", 3);
    addElemenBarang(p, B);

    p = createElemenBarang(15, 5, "Banana", 3);
    addElemenBarang(p, B);
}

adrBarang randomBarang(ListBarang B) {
    adrBarang p;
    int hitung = 0;

    p = B.first;
    while (p != nullptr) {
        hitung++;
        p = p->next; 
    }

    int random = rand() % hitung;

    p = B.first;
    for (int i=0 ; i<random ; i++) {
        p = p->next;
    }

    return p;
}

void deleteBarang(ListBarang &B, int id) {
    adrBarang p;

    p = searchBarang(B, id);

    if (p==nullptr) {
        cout << "Barang tidak ditemukan" << endl;
    }else if (p == B.first){
       B.first = p->next;
       p->next->prev = nullptr;
       p->next = nullptr;
    }else if (p == B.last) {
        B.last = p->prev;
        p->prev->next = nullptr;
        p->prev = nullptr;
    }
}


//----------Fungsi-fungsi utk list pelanggan----------//
void createListPelanggan(ListPelanggan &P) {
    P.first = nullptr;
    P.last = nullptr;
}

void susunanPelanggan(ListPelanggan &P) {
    adrPelanggan p;

    p = createElemenPelanggan(1, "Kaveh");
    addElemenPelanggan(p, P);

    p = createElemenPelanggan(2, "Lohen");
    addElemenPelanggan(p, P);

    p = createElemenPelanggan(3, "Kazuha");
    addElemenPelanggan(p, P);

    p = createElemenPelanggan(4, "Hutao");
    addElemenPelanggan(p, P);

    p = createElemenPelanggan(5, "Linette");
    addElemenPelanggan(p, P);
}

void addElemenPelanggan(adrPelanggan p, ListPelanggan &P) {
    if (P.first == nullptr) {
        P.first = p;
        P.last = p;
    }else {
        adrPelanggan q;
        q = P.first;
        while (q->next != nullptr) {
            q = q->next;
        }
        q->next = p;
        P.last = p;
        p->prev = q;
    }
}

adrPelanggan createElemenPelanggan(int idPelanggan, string namaPelanggan) {
    adrPelanggan p;
    p = new elemenPelanggan;

    p->info.idPelanggan = idPelanggan;
    p->info.namaPelanggan = namaPelanggan;
    p->next = nullptr;
    p->prev = nullptr;

    return p;
}

adrPelanggan randomPelanggan(ListPelanggan P) {
    int random = rand() % 5;
    adrPelanggan p;

    p = P.first;
    for (int i=0 ; i<random ; i++) {
        p = p->next;
    }

    return p;
}

//----------Fungsi-fungsi utk list relasi----------//

adrRelasi createElemenRelasi(adrBarang b, adrPelanggan p) {
    adrRelasi r = new elemenRelasi;

    r->info.jumlahBarang = 1;
    r->nextBarang = b;
    r->nextPelanggan = p;
    r->next = nullptr;

    return r;
}

void addElemenRelasi(adrRelasi r, adrBarang b) {
    adrRelasi k;
    if (b->nextRelasi == nullptr) {
        b->nextRelasi = r;
    }else {
        k = b->nextRelasi;
        while (k->next != nullptr) {
            k = k->next;
        }
        k->next = r;
    }
}

adrRelasi searchElemenRelasi(adrBarang b, adrPelanggan p) {
    adrRelasi r;

    r = b->nextRelasi;
    while (r!=nullptr && r->nextPelanggan!=p) {
        r = r->next;
    }

    return r;
}

void displayRelasi(ListBarang B) {
    adrBarang b;
    string spasi;

    spasi = "                                        ";
    b = B.first;
    cout << spasi << "┌───────────────────────────────────────┐" << endl;
    while (b!=nullptr) {
        adrRelasi r;

        r = b->nextRelasi;
        while (r!=nullptr) {
            cout << spasi << "│ " << left << setw(10) << r->nextPelanggan->info.namaPelanggan << ": " << r->info.jumlahBarang << " " << left << setw(24) << r->nextBarang->info.namaBarang << "│ " << endl;
            r = r->next; 
        }
        b = b->next;
    }
    cout << spasi << "└───────────────────────────────────────┘" << endl;
    cout << endl;
}
