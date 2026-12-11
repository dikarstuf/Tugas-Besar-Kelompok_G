#include "dummy.h"

// ===== DATA DUMMY PENJUAL, MENU, DAN PENAWARAN (MLL) =====

/* subprogram bantu internal: menambah satu penawaran ke penjual idPenjual */
static void tambahPenawaran(ListPenjual &LPj, const ListMenu &LM, const string &idPenjual,
                            const string &idMenu, int harga, int stok, const string &status)
{
    addressPenjual PJ = findElm(LPj, idPenjual);
    addressMenu PM = findElm(LM, idMenu);
    if (PJ != NULL && PM != NULL)
    {
        insertLast(PJ->LP, createElemen(Penawaran{harga, stok, status}, PM));
    }
}

void buatDataDummy(ListPenjual &LPj, ListMenu &LM)
{
    // 5 penjual (parent)
    insertLast(LPj, createElemen(Penjual{"P01", "Warung Bu Sri",     "081234567801"}));
    insertLast(LPj, createElemen(Penjual{"P02", "Dapur Mama Rina",   "081234567802"}));
    insertLast(LPj, createElemen(Penjual{"P03", "Kedai Pak Joko",    "081234567803"}));
    insertLast(LPj, createElemen(Penjual{"P04", "Cemilan Nusantara", "081234567804"}));
    insertLast(LPj, createElemen(Penjual{"P05", "Pofood Kitchen",    "081234567805"}));

    // 5 menu (child)
    insertLast(LM, createElemen(Menu{"M01", "Nasi Goreng Spesial", "Makanan Berat"}));
    insertLast(LM, createElemen(Menu{"M02", "Ayam Geprek",         "Makanan Berat"}));
    insertLast(LM, createElemen(Menu{"M03", "Es Teh Jumbo",        "Minuman"}));
    insertLast(LM, createElemen(Menu{"M04", "Brownies Panggang",   "Dessert"}));
    insertLast(LM, createElemen(Menu{"M05", "Dimsum Mentai",       "Makanan Ringan"}));

    // 10 penawaran (relasi): satu menu bisa ditawarkan beberapa penjual dengan harga berbeda
    tambahPenawaran(LPj, LM, "P01", "M01", 15000, 20, "tersedia");
    tambahPenawaran(LPj, LM, "P01", "M02", 18000, 15, "tersedia");
    tambahPenawaran(LPj, LM, "P02", "M01", 17000, 10, "tersedia");
    tambahPenawaran(LPj, LM, "P02", "M04", 25000,  0, "habis");
    tambahPenawaran(LPj, LM, "P03", "M02", 16000, 12, "PO");
    tambahPenawaran(LPj, LM, "P03", "M03",  8000, 30, "tersedia");
    tambahPenawaran(LPj, LM, "P04", "M04", 23000,  8, "PO");
    tambahPenawaran(LPj, LM, "P04", "M05", 20000, 25, "tersedia");
    tambahPenawaran(LPj, LM, "P05", "M03",  7500, 40, "tersedia");
    tambahPenawaran(LPj, LM, "P05", "M05", 22000,  0, "habis");
}

// ===== DATA DUMMY PESANAN (BST) =====

void buatDataDummy(BST &T)
{
    // id penjual dan id menu mengacu pada data dummy MLL (P01-P05, M01-M05)
    // total harga = harga penawaran x jumlah pesanan
    insertNode(T, createNode(Pesanan{"Andi",  "P01", "M01",  5,  75000, "lunas",       "diambil"}));
    insertNode(T, createNode(Pesanan{"Budi",  "P02", "M01",  3,  51000, "lunas",       "dikirim"}));
    insertNode(T, createNode(Pesanan{"Citra", "P03", "M03",  8,  64000, "belum bayar", "menunggu"}));
    insertNode(T, createNode(Pesanan{"Dina",  "P04", "M05",  2,  40000, "lunas",       "diambil"}));
    insertNode(T, createNode(Pesanan{"Eka",   "P01", "M02",  4,  72000, "lunas",       "dikirim"}));
    insertNode(T, createNode(Pesanan{"Fajar", "P03", "M02",  7, 112000, "belum bayar", "menunggu"}));
    insertNode(T, createNode(Pesanan{"Gita",  "P05", "M03", 10,  75000, "lunas",       "diambil"}));
    insertNode(T, createNode(Pesanan{"Hadi",  "P04", "M04",  1,  23000, "lunas",       "dikirim"}));
    insertNode(T, createNode(Pesanan{"Indah", "P01", "M01",  6,  90000, "belum bayar", "menunggu"}));
    insertNode(T, createNode(Pesanan{"Joko",  "P04", "M05",  9, 180000, "lunas",       "diambil"}));
    insertNode(T, createNode(Pesanan{"Andi",  "P03", "M03",  3,  24000, "lunas",       "dikirim"}));   // key kembar (3)
    insertNode(T, createNode(Pesanan{"Budi",  "P01", "M02",  5,  90000, "lunas",       "diambil"}));   // key kembar (5)
}

void isiDummy(ListPenjual &LPj, ListMenu &LM, BST &T)
{
    buatDataDummy(LPj, LM);
    buatDataDummy(T);
}
