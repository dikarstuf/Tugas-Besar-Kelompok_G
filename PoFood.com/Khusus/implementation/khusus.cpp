#include "../header/khusus.h"

void khusus1(Pofood &P)
/* I.S. Multi Linked List penawaran dan BST pesanan terdefinisi.
   F.S. Melakukan pemesanan pre-order dengan memilih penjual dan menu yang
        ditawarkan, serta memperbarui stok menu setelah transaksi berhasil.
*/
{
    Pesanan x;
    cout << "Nama pelanggan : ";
    getline(cin >> ws, x.namaPelanggan);
    cout << "ID penjual     : ";
    cin >> x.idPenjual;
    cout << "ID menu        : ";
    cin >> x.idMenu;

    adrRelasi r = findRelasi(P, x.idPenjual, x.idMenu);
    if (r == NULL) {
        cout << "Penawaran tidak ditemukan.\n";
        return;
    }
    if (r->info.status == "habis" || r->info.stok == 0) {
        cout << "Menu sedang habis.\n";
        return;
    }

    cout << "Harga          : Rp" << r->info.harga << endl;
    cout << "Stok           : " << r->info.stok << endl;
    cout << "Jumlah pesanan : ";
    if (!(cin >> x.jumlah) || x.jumlah <= 0 || x.jumlah > r->info.stok) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Jumlah pesanan tidak valid.\n";
        return;
    }

    cout << "Status pembayaran (lunas/belum) : ";
    getline(cin >> ws, x.statusBayar);
    cout << "Status (diproses/diambil/dikirim) : ";
    getline(cin >> ws, x.statusKirim);

    x.totalHarga = x.jumlah * r->info.harga;
    khusus2(P, x);

    r->info.stok -= x.jumlah;
    if (r->info.stok == 0) {
        r->info.status = "habis";
    }

    cout << "Pesanan berhasil. Total harga : Rp" << x.totalHarga << endl;
    cout << "Sisa stok : " << r->info.stok << endl;
}

void khusus2(Pofood &P, Pesanan x)

{
    insertPesanan(P.root, x);
}

static int hitungPendapatan(adrPesanan root, string idPenjual)
{
    if (root == NULL) {
        return 0;
    }
    int nilai = 0;
    if (root->info.idPenjual == idPenjual) {
        nilai = root->info.totalHarga;
    }
    return nilai + hitungPendapatan(root->left, idPenjual)
                 + hitungPendapatan(root->right, idPenjual);
}

void khusus3(Pofood P)

*/
{
    int maks = 0;
    for (adrPenjual p = P.LP.first; p != NULL; p = p->next) {
        int total = hitungPendapatan(P.root, p->info.idPenjual);
        if (total > maks) {
            maks = total;
        }
    }

    if (maks == 0) {
        cout << "Belum ada pendapatan.\n";
        return;
    }

    for (adrPenjual p = P.LP.first; p != NULL; p = p->next) {
        if (hitungPendapatan(P.root, p->info.idPenjual) == maks) {
            cout << "ID penjual : " << p->info.idPenjual << endl;
            cout << "Nama       : " << p->info.nama << endl;
            cout << "Kontak     : " << p->info.kontak << endl;
            cout << "Pendapatan : Rp" << maks << endl;
        }
    }
}

static int hitungTransaksi(adrPesanan root)
{
    if (root == NULL) {
        return 0;
    }
    return 1 + hitungTransaksi(root->left) + hitungTransaksi(root->right);
}

void khusus4(Pofood P)
/* I.S. BST pesanan terdefinisi, mungkin kosong.
   F.S. Menampilkan total transaksi aplikasi.
*/
{
    cout << "Total transaksi aplikasi : " << hitungTransaksi(P.root) << endl;
}
