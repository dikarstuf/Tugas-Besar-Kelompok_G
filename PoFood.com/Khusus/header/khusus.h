#ifndef KHUSUS_H_INCLUDED
#define KHUSUS_H_INCLUDED

#include "../../MLL-01/header/PenjualMakanan.h"
#include "../../BST/header/pesananBST.h"

void khusus1(ListPenjual &LPj, BST &T);          // buat pesanan pre-order
void khusus2(BST &T, infotypePesanan x);         // simpan pesanan ke BST
void khusus3(const ListPenjual &LPj, const BST &T);  // pendapatan tertinggi
void khusus4(const BST &T);                      // total transaksi

#endif // KHUSUS_H_INCLUDED