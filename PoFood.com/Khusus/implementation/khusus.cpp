#include "../header/khusus.h"
#include "../../interface.h"

void khusus1(ListPenjual &LPj, BST &T)
/* I.S. Multi Linked List penawaran dan BST pesanan terdefinisi.
   F.S. Melakukan pemesanan pre-order dengan memilih penjual dan menu yang
        ditawarkan, serta memperbarui stok menu setelah transaksi berhasil.
*/
{
    infotypePesanan x;
    x.namaPelanggan = inputTeks("Nama pelanggan : ");
    x.idPenjual = inputTeks("ID penjual     : ");
    x.idMenu = inputTeks("ID menu        : ");

    addressPenjual J = findElm(LPj, x.idPenjual);
    addressPenawaran r = NULL;
    if (J != NULL)
    {
        r = findElm(J->LP, x.idMenu);
    }
    if (r == NULL)
    {
        cout << "Penawaran tidak ditemukan." << endl;
        return;
    }
    if (r->info.status == "habis" || r->info.stok == 0)
    {
        cout << "Menu sedang habis." << endl;
        return;
    }

    cout << "Harga          : Rp" << r->info.harga << endl;
    cout << "Stok           : " << r->info.stok << endl;
    x.jumlahPesanan = inputAngka("Jumlah pesanan : ", 1, r->info.stok);

    int bayar = inputAngka("Pembayaran (1. lunas, 2. belum bayar) : ", 1, 2);
    x.statusPembayaran = (bayar == 1) ? "lunas" : "belum bayar";

    int ambil = inputAngka("Pengambilan (1. menunggu, 2. diambil, 3. dikirim) : ", 1, 3);
    x.statusPengambilan = (ambil == 1) ? "menunggu" : (ambil == 2) ? "diambil" : "dikirim";

    x.totalHarga = x.jumlahPesanan * r->info.harga;
    khusus2(T, x);

    r->info.stok -= x.jumlahPesanan;
    if (r->info.stok == 0)
    {
        r->info.status = "habis";
    }

    cout << "Pesanan berhasil. Total harga : Rp" << x.totalHarga << endl;
    cout << "Sisa stok : " << r->info.stok << endl;
}

void khusus2(BST &T, infotypePesanan x)
{
    insertNode(T, createNode(x));
}

void khusus3(const ListPenjual &LPj, const BST &T)
{
    int maks = 0;
    for (addressPenjual p = LPj.first; p != NULL; p = p->next)
    {
        int total = pendapatanPenjual(T, p->info.idPenjual);
        if (total > maks)
        {
            maks = total;
        }
    }

    if (maks == 0)
    {
        cout << "Belum ada pendapatan." << endl;
        return;
    }

    for (addressPenjual p = LPj.first; p != NULL; p = p->next)
    {
        if (pendapatanPenjual(T, p->info.idPenjual) == maks)
        {
            cout << "ID penjual : " << p->info.idPenjual << endl;
            cout << "Nama       : " << p->info.nama << endl;
            cout << "Kontak     : " << p->info.kontak << endl;
            cout << "Pendapatan : Rp" << maks << endl;
        }
    }
}

void khusus4(const BST &T)
/* I.S. BST pesanan terdefinisi, mungkin kosong.
   F.S. Menampilkan total transaksi aplikasi.
*/
{
    cout << "Jumlah transaksi      : " << jumlahNode(T) << endl;
    cout << "Total nilai transaksi : Rp" << totalTransaksi(T) << endl;
}