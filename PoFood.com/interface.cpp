#include "interface.h"
#include "Khusus/header/khusus.h"
#include "Bonus/header/bonus.h"
#include <cstdlib>

string inputTeks(const string &label)
{
    string s;
    cout << label;
    if (!getline(cin >> ws, s))
    {
        exit(0);                        // input ditutup
    }
    return s;
}

int inputAngka(const string &label, int minimal, int maksimal)
{
    while (true)
    {
        string s = inputTeks(label);
        if (s.length() <= 7 && s.find_first_not_of("0123456789") == string::npos)
        {
            int n = atoi(s.c_str());
            if (n >= minimal && n <= maksimal)
            {
                return n;
            }
        }
        cout << "Masukkan angka " << minimal << " - " << maksimal << "." << endl;
    }
}

void tampilMenuUtama()
{
    cout << "\n=============== POFOOD.COM ===============\n";
    cout << " 1. Tambah penjual\n";
    cout << " 2. Tambah menu\n";
    cout << " 3. Tambah penawaran menu\n";
    cout << " 4. Hapus penjual\n";
    cout << " 5. Hapus menu\n";
    cout << " 6. Hapus penawaran\n";
    cout << " 7. Tampilkan penjual\n";
    cout << " 8. Tampilkan menu\n";
    cout << " 9. Tampilkan penawaran per penjual\n";
    cout << "10. Buat pesanan pre-order\n";
    cout << "11. Tampilkan semua pesanan\n";
    cout << "12. Penjual dengan pendapatan tertinggi\n";
    cout << "13. Total transaksi aplikasi\n";
    cout << "14. Menu dengan pemesanan terbanyak\n";
    cout << "15. Penawaran termurah suatu menu\n";
    cout << "16. Riwayat transaksi pelanggan\n";
    cout << " 0. Keluar\n";
    cout << "==========================================\n";
}

void menuTambahPenjual(ListPenjual &LPj)
{
    infotypePenjual x = inputPenjual();
    if (findElm(LPj, x.idPenjual) != NULL)
    {
        cout << "Gagal: ID penjual sudah dipakai." << endl;
        return;
    }
    insertLast(LPj, createElemen(x));
    cout << "Penjual berhasil ditambahkan." << endl;
}

void menuTambahMenu(ListMenu &LM)
{
    infotypeMenu x = inputMenu();
    if (findElm(LM, x.idMenu) != NULL)
    {
        cout << "Gagal: ID menu sudah dipakai." << endl;
        return;
    }
    insertLast(LM, createElemen(x));
    cout << "Menu berhasil ditambahkan." << endl;
}

void menuTambahPenawaran(ListPenjual &LPj, const ListMenu &LM)
{
    addressPenjual J = findElm(LPj, inputTeks("ID penjual : "));
    addressMenu M = findElm(LM, inputTeks("ID menu    : "));
    if (J == NULL || M == NULL)
    {
        cout << "Gagal: penjual atau menu tidak ditemukan." << endl;
        return;
    }
    if (findElm(J->LP, M->info.idMenu) != NULL)
    {
        cout << "Gagal: penawaran sudah ada." << endl;
        return;
    }

    infotypePenawaran x;
    x.harga = inputAngka("Harga      : ", 1, 1000000);
    x.stok = inputAngka("Stok       : ", 0, 1000);
    if (x.stok == 0)
    {
        x.status = "habis";
    }
    else
    {
        int pilih = inputAngka("Status (1. tersedia, 2. PO) : ", 1, 2);
        x.status = (pilih == 1) ? "tersedia" : "PO";
    }
    insertLast(J->LP, createElemen(x, M));
    cout << "Penawaran berhasil ditambahkan." << endl;
}

void menuHapusPenjual(ListPenjual &LPj)
{
    addressPenjual J = findElm(LPj, inputTeks("ID penjual : "));
    if (J == NULL)
    {
        cout << "Gagal: penjual tidak ditemukan." << endl;
        return;
    }

    addressPenjual P;
    if (J == LPj.first)
    {
        deleteFirst(LPj, P);
    }
    else
    {
        addressPenjual Prec = LPj.first;
        while (Prec->next != J)
        {
            Prec = Prec->next;
        }
        deleteAfter(LPj, Prec, P);
    }
    dealokasi(P);                       // penawaran miliknya ikut terhapus
    cout << "Penjual berhasil dihapus." << endl;
}

/* melepas satu penawaran K dari list LP lalu men-dealokasinya */
static void hapusPenawaran(ListPenawaran &LP, addressPenawaran K)
{
    addressPenawaran P;
    if (K == LP.first)
    {
        deleteFirst(LP, P);
    }
    else
    {
        deleteAfter(LP, K->prev, P);
    }
    dealokasi(P);
}

void menuHapusMenu(ListPenjual &LPj, ListMenu &LM)
{
    addressMenu M = findElm(LM, inputTeks("ID menu : "));
    if (M == NULL)
    {
        cout << "Gagal: menu tidak ditemukan." << endl;
        return;
    }

    // hapus dulu semua penawaran yang menunjuk menu ini
    for (addressPenjual J = LPj.first; J != NULL; J = J->next)
    {
        addressPenawaran K = findElm(J->LP, M->info.idMenu);
        if (K != NULL)
        {
            hapusPenawaran(J->LP, K);
        }
    }

    addressMenu P;
    if (M == LM.first)
    {
        deleteFirst(LM, P);
    }
    else
    {
        addressMenu Prec = LM.first;
        while (Prec->next != M)
        {
            Prec = Prec->next;
        }
        deleteAfter(LM, Prec, P);
    }
    dealokasi(P);
    cout << "Menu berhasil dihapus." << endl;
}

void menuHapusPenawaran(ListPenjual &LPj)
{
    addressPenjual J = findElm(LPj, inputTeks("ID penjual : "));
    string idMenu = inputTeks("ID menu    : ");
    addressPenawaran K = NULL;
    if (J != NULL)
    {
        K = findElm(J->LP, idMenu);
    }
    if (K == NULL)
    {
        cout << "Gagal: penawaran tidak ditemukan." << endl;
        return;
    }
    hapusPenawaran(J->LP, K);
    cout << "Penawaran berhasil dihapus." << endl;
}

void tampilPenjual(const ListPenjual &LPj)
{
    if (isEmpty(LPj))
    {
        cout << "(List penjual kosong)" << endl;
        return;
    }
    for (addressPenjual J = LPj.first; J != NULL; J = J->next)
    {
        cout << "[" << J->info.idPenjual << "] " << J->info.nama
             << " | Kontak: " << J->info.kontak << endl;
    }
}

void jalankanAplikasi(ListPenjual &LPj, ListMenu &LM, BST &T)
{
    int pilihan;
    do
    {
        tampilMenuUtama();
        pilihan = inputAngka("Pilih : ", 0, 16);
        cout << endl;
        switch (pilihan)
        {
            case 1:  menuTambahPenjual(LPj); break;
            case 2:  menuTambahMenu(LM); break;
            case 3:  menuTambahPenawaran(LPj, LM); break;
            case 4:  menuHapusPenjual(LPj); break;
            case 5:  menuHapusMenu(LPj, LM); break;
            case 6:  menuHapusPenawaran(LPj); break;
            case 7:  tampilPenjual(LPj); break;
            case 8:  printInfo(LM); break;
            case 9:  printInfo(LPj); break;
            case 10: printInfo(LPj); khusus1(LPj, T); break;
            case 11: inOrder(T); break;
            case 12: khusus3(LPj, T); break;
            case 13: khusus4(T); break;
            case 14: bonus1(LPj, LM, T); break;
            case 15: printInfo(LM); bonus2(LPj, LM, T); break;
            case 16: bonus3(LPj, LM, T); break;
            case 0:  cout << "Terima kasih." << endl; break;
        }
    } while (pilihan != 0);
}