#include "../header/bonus.h"


static int totalPelanggan(addressNode root, const string &nama)
{
    int hasil = 0;
    if (root != NULL)
    {
        hasil = totalPelanggan(root->left, nama) + totalPelanggan(root->right, nama);
        if (root->info.namaPelanggan == nama)
        {
            hasil = hasil + root->info.totalHarga;
        }
    }
    return hasil;
}

void bonus1(ListPenjual &LPj, ListMenu &LM, BST &T)

{
    // pass 1: cari jumlah porsi terbanyak
    int maks = 0;
    addressMenu M = LM.first;
    while (M != NULL)
    {
        int jml = jumlahPesananMenu(T, M->info.idMenu);
        if (jml > maks)
        {
            maks = jml;
        }
        M = M->next;
    }

    if (maks == 0)
    {
        cout << "Belum ada pemesanan." << endl;
    }
    else
    {
        // pass 2: tampilkan semua menu dengan jumlah = maks (antisipasi seri)
        cout << "Menu dengan pemesanan terbanyak (" << maks << " porsi):" << endl;
        M = LM.first;
        while (M != NULL)
        {
            if (jumlahPesananMenu(T, M->info.idMenu) == maks)
            {
                cout << "ID Menu  : " << M->info.idMenu << endl;
                cout << "Nama     : " << M->info.namaMakanan << endl;
                cout << "Kategori : " << M->info.kategori << endl;
                cout << "Dipesan  : " << maks << " porsi" << endl;
                cout << endl;
            }
            M = M->next;
        }
    }
}

void bonus2(ListPenjual &LPj, ListMenu &LM, BST &T)

{
    string idMenu;
    cout << "ID menu : ";
    getline(cin >> ws, idMenu);

    addressMenu M = findElm(LM, idMenu);
    if (M == NULL)
    {
        cout << "Menu dengan ID " << idMenu << " tidak ditemukan." << endl;
    }
    else
    {
        // pass 1: cari harga termurah di antara penawaran yang belum habis
        bool ada = false;
        int termurah = 0;
        addressPenjual J = LPj.first;
        while (J != NULL)
        {
            addressPenawaran W = findElm(J->LP, idMenu);
            if (W != NULL && W->info.status != "habis")
            {
                if (!ada || W->info.harga < termurah)
                {
                    termurah = W->info.harga;
                    ada = true;
                }
            }
            J = J->next;
        }

        if (!ada)
        {
            cout << "Belum ada penjual yang menawarkan " << M->info.namaMakanan << "." << endl;
        }
        else
        {
            // pass 2: tampilkan semua penjual dengan harga = termurah
            cout << "Penawaran termurah untuk " << M->info.namaMakanan
                 << " (Rp" << termurah << "):" << endl;
            J = LPj.first;
            while (J != NULL)
            {
                addressPenawaran W = findElm(J->LP, idMenu);
                if (W != NULL && W->info.status != "habis" && W->info.harga == termurah)
                {
                    cout << "ID Penjual : " << J->info.idPenjual << endl;
                    cout << "Nama       : " << J->info.nama << endl;
                    cout << "Kontak     : " << J->info.kontak << endl;
                    cout << "Harga      : Rp" << W->info.harga << endl;
                    cout << "Stok       : " << W->info.stok << endl;
                    cout << "Status     : " << W->info.status << endl;
                    cout << endl;
                }
                J = J->next;
            }
        }
    }
}

void bonus3(ListPenjual &LPj, ListMenu &LM, BST &T)

{
    string nama;
    cout << "Nama pelanggan : ";
    getline(cin >> ws, nama);

    cout << "Riwayat transaksi " << nama << ":" << endl;
    printRiwayatPelanggan(T, nama);

    int total = totalPelanggan(T.root, nama);
    if (total > 0)
    {
        cout << "Total pengeluaran : Rp" << total << endl;
    }
}