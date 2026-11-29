#include "../header/pesananBST.h"

/* ====================================================
   SUBPROGRAM BANTU INTERNAL (rekursif, mengikuti pola
   traversal di materi Tree: base case root == NULL)
   ==================================================== */

static void preOrderNode(addressNode root)
{
    if (root != NULL)
    {
        printNode(root);
        preOrderNode(root->left);
        preOrderNode(root->right);
    }
}

static void inOrderNode(addressNode root)
{
    if (root != NULL)
    {
        inOrderNode(root->left);
        printNode(root);
        inOrderNode(root->right);
    }
}

static void postOrderNode(addressNode root)
{
    if (root != NULL)
    {
        postOrderNode(root->left);
        postOrderNode(root->right);
        printNode(root);
    }
}

static void dealokasiNode(addressNode &root)
{
    if (root != NULL)
    {
        dealokasiNode(root->left);
        dealokasiNode(root->right);
        dealokasi(root);
    }
}

static int tinggiNode(addressNode root)
{
    int hasil;
    if (root == NULL)
    {
        hasil = -1;
    }
    else
    {
        int kiri = tinggiNode(root->left);
        int kanan = tinggiNode(root->right);
        hasil = 1 + (kiri > kanan ? kiri : kanan);
    }
    return hasil;
}

static int jumlahNodeNode(addressNode root)
{
    int hasil;
    if (root == NULL)
    {
        hasil = 0;
    }
    else
    {
        hasil = 1 + jumlahNodeNode(root->left) + jumlahNodeNode(root->right);
    }
    return hasil;
}

static int pendapatanNode(addressNode root, const string &idPenjual)
{
    int hasil;
    if (root == NULL)
    {
        hasil = 0;
    }
    else
    {
        hasil = pendapatanNode(root->left, idPenjual) + pendapatanNode(root->right, idPenjual);
        if (root->info.idPenjual == idPenjual)
        {
            hasil = hasil + root->info.totalHarga;
        }
    }
    return hasil;
}

static int totalNode(addressNode root)
{
    int hasil;
    if (root == NULL)
    {
        hasil = 0;
    }
    else
    {
        hasil = root->info.totalHarga + totalNode(root->left) + totalNode(root->right);
    }
    return hasil;
}

static int jumlahMenuNode(addressNode root, const string &idMenu)
{
    int hasil;
    if (root == NULL)
    {
        hasil = 0;
    }
    else
    {
        hasil = jumlahMenuNode(root->left, idMenu) + jumlahMenuNode(root->right, idMenu);
        if (root->info.idMenu == idMenu)
        {
            hasil = hasil + root->info.jumlahPesanan;
        }
    }
    return hasil;
}

/* menampilkan pesanan milik pelanggan (urut in-order), mengembalikan banyaknya yang ditampilkan */
static int riwayatNode(addressNode root, const string &namaPelanggan)
{
    int hasil;
    if (root == NULL)
    {
        hasil = 0;
    }
    else
    {
        hasil = riwayatNode(root->left, namaPelanggan);
        if (root->info.namaPelanggan == namaPelanggan)
        {
            printNode(root);
            hasil = hasil + 1;
        }
        hasil = hasil + riwayatNode(root->right, namaPelanggan);
    }
    return hasil;
}

/* ====================================================
                   PRIMITIF DASAR
   ==================================================== */

bool isEmpty(const BST &T)
{
    return T.root == NULL;
}

void CreateTree(BST &T)
{
    T.root = NULL;
}

addressNode createNode(infotypePesanan x)
{
    addressNode P = new elemenNode;
    P->info = x;
    P->left = NULL;
    P->right = NULL;
    return P;
}

void dealokasi(addressNode &P)
{
    delete P;
    P = NULL;
}

void dealokasiTree(BST &T)
{
    dealokasiNode(T.root);
}

/* ====================================================
                      PENYISIPAN
   ==================================================== */

void insertNode(BST &T, addressNode P)
{
    if (isEmpty(T))
    {
        T.root = P;
    }
    else
    {
        addressNode Q = T.root;
        bool selesai = false;
        while (!selesai)
        {
            if (P->info.jumlahPesanan < Q->info.jumlahPesanan)
            {
                if (Q->left == NULL)
                {
                    Q->left = P;
                    selesai = true;
                }
                else
                {
                    Q = Q->left;
                }
            }
            else
            {
                // key sama atau lebih besar -> subtree kanan
                if (Q->right == NULL)
                {
                    Q->right = P;
                    selesai = true;
                }
                else
                {
                    Q = Q->right;
                }
            }
        }
    }
}

/* ====================================================
                      PENCARIAN
   ==================================================== */

addressNode findNode(const BST &T, int key)
{
    addressNode Q = T.root;
    while (Q != NULL && Q->info.jumlahPesanan != key)
    {
        if (key < Q->info.jumlahPesanan)
        {
            Q = Q->left;
        }
        else
        {
            Q = Q->right;
        }
    }
    return Q;
}

/* ====================================================
                      PENGHAPUSAN
   ==================================================== */

void deleteNode(BST &T, int key, addressNode &P)
{
    // cari node dengan key tsb beserta parent-nya
    addressNode parent = NULL;
    addressNode Q = T.root;
    while (Q != NULL && Q->info.jumlahPesanan != key)
    {
        parent = Q;
        if (key < Q->info.jumlahPesanan)
        {
            Q = Q->left;
        }
        else
        {
            Q = Q->right;
        }
    }

    if (Q == NULL)
    {
        P = NULL;                       
    }
    else
    {
        addressNode pengganti;          
        if (Q->left == NULL)
        {
            pengganti = Q->right;       // 0 anak atau hanya anak kanan
        }
        else if (Q->right == NULL)
        {
            pengganti = Q->left;        // hanya anak kiri
        }
        else
        {
            // 2 anak: ambil successor (node terkecil di subtree kanan)
            addressNode S = Q->right;
            addressNode parentS = Q;
            while (S->left != NULL)
            {
                parentS = S;
                S = S->left;
            }
            if (parentS != Q)
            {
                parentS->left = S->right;
                S->right = Q->right;
            }
            S->left = Q->left;
            pengganti = S;
        }

        // sambungkan pengganti ke parent
        if (parent == NULL)
        {
            T.root = pengganti;
        }
        else if (parent->left == Q)
        {
            parent->left = pengganti;
        }
        else
        {
            parent->right = pengganti;
        }

        Q->left = NULL;
        Q->right = NULL;
        P = Q;
    }
}

/* ====================================================
                      TRAVERSAL
   ==================================================== */

void inOrder(const BST &T)
{
    if (isEmpty(T))
    {
        cout << "(Tree kosong)" << endl;
    }
    else
    {
        inOrderNode(T.root);
    }
}

void preOrder(const BST &T)
{
    if (isEmpty(T))
    {
        cout << "(Tree kosong)" << endl;
    }
    else
    {
        preOrderNode(T.root);
    }
}

void postOrder(const BST &T)
{
    if (isEmpty(T))
    {
        cout << "(Tree kosong)" << endl;
    }
    else
    {
        postOrderNode(T.root);
    }
}

/* ====================================================
                    INFORMASI TREE
   ==================================================== */

addressNode minNode(const BST &T)
{
    addressNode Q = T.root;
    if (Q != NULL)
    {
        while (Q->left != NULL)
        {
            Q = Q->left;
        }
    }
    return Q;
}

addressNode maxNode(const BST &T)
{
    addressNode Q = T.root;
    if (Q != NULL)
    {
        while (Q->right != NULL)
        {
            Q = Q->right;
        }
    }
    return Q;
}

int tinggi(const BST &T)
{
    return tinggiNode(T.root);
}

int jumlahNode(const BST &T)
{
    return jumlahNodeNode(T.root);
}

void printNode(addressNode P)
{
    cout << "Jumlah: " << P->info.jumlahPesanan
         << " | Pelanggan: " << P->info.namaPelanggan
         << " | Penjual: " << P->info.idPenjual
         << " | Menu: " << P->info.idMenu
         << " | Total: Rp" << P->info.totalHarga
         << " | Bayar: " << P->info.statusPembayaran
         << " | Ambil/Kirim: " << P->info.statusPengambilan << endl;
}

/* ====================================================
         OPERASI TAMBAHAN (FUNGSIONAL KHUSUS / BONUS)
   ==================================================== */

int pendapatanPenjual(const BST &T, const string &idPenjual)
{
    return pendapatanNode(T.root, idPenjual);
}

int totalTransaksi(const BST &T)
{
    return totalNode(T.root);
}

int jumlahPesananMenu(const BST &T, const string &idMenu)
{
    return jumlahMenuNode(T.root, idMenu);
}

void printRiwayatPelanggan(const BST &T, const string &namaPelanggan)
{
    int n = riwayatNode(T.root, namaPelanggan);
    if (n == 0)
    {
        cout << "Tidak ada pesanan atas nama " << namaPelanggan << endl;
    }
}

/* ====================================================
                  DATA DUMMY DAN INPUT
   ==================================================== */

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

infotypePesanan inputPesanan()
{
    infotypePesanan x;
    cout << "Nama pelanggan  : ";
    getline(cin >> ws, x.namaPelanggan);
    cout << "ID penjual      : ";
    getline(cin, x.idPenjual);
    cout << "ID menu         : ";
    getline(cin, x.idMenu);
    cout << "Jumlah pesanan  : ";
    cin >> x.jumlahPesanan;
    x.totalHarga = 0;               // dihitung di luar fungsi ini (harga penawaran x jumlah)
    do
    {
        cout << "Status pembayaran (lunas / belum bayar)        : ";
        getline(cin >> ws, x.statusPembayaran);
    } while (x.statusPembayaran != "lunas" && x.statusPembayaran != "belum bayar");
    do
    {
        cout << "Status pengambilan (menunggu / diambil / dikirim): ";
        getline(cin >> ws, x.statusPengambilan);
    } while (x.statusPengambilan != "menunggu" && x.statusPengambilan != "diambil" && x.statusPengambilan != "dikirim");
    return x;
}


