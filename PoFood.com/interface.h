#ifndef INTERFACE_H_INCLUDED
#define INTERFACE_H_INCLUDED

#include <string>
#include <iostream>
#include "MLL-01/header/PenjualMakanan.h"
#include "BST/header/pesananBST.h"

using namespace std;

// input
string inputTeks(const string &label);
int inputAngka(const string &label, int minimal, int maksimal);

// menu
void tampilMenuUtama();
void menuTambahPenjual(ListPenjual &LPj);
void menuTambahMenu(ListMenu &LM);
void menuTambahPenawaran(ListPenjual &LPj, const ListMenu &LM);
void menuHapusPenjual(ListPenjual &LPj);
void menuHapusMenu(ListPenjual &LPj, ListMenu &LM);
void menuHapusPenawaran(ListPenjual &LPj);
void tampilPenjual(const ListPenjual &LPj);

void jalankanAplikasi(ListPenjual &LPj, ListMenu &LM, BST &T);

#endif // INTERFACE_H_INCLUDED