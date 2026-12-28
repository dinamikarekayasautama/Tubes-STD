#include <iostream>
#include <iomanip> //untuk atur lebar ruang pada format penulisan setw()
#include <windows.h> //untuk keperluan character 
#include <cstdlib> //untuk keperluan cls
#include <ctime> //untuk keperluan random pelanggan
#include "game.h"

using namespace std;

int main () {
    SetConsoleOutputCP(CP_UTF8);
    ListBarang B;
    ListPelanggan P;

    int day = 1;
    int money = 50;

    srand(time(0));
    createListBarang(B);
    createListPelanggan(P);
    susunInventoryAwal(B);
    susunanPelanggan(P);
    startGame(B, P, money, day);
}
