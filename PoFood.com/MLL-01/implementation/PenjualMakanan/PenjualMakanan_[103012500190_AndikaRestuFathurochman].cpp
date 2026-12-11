#include "../../header/PenjualMakanan.h"

bool isEmpty(const ListPenjual &LPj)
{
    return LPj.first == NULL;
}

void CreateList(ListPenjual &LPj)
{
    LPj.first = NULL;
}

addressPenjual createElemen(infotypePenjual x)
{
    addressPenjual P = new elmPenjual;
    P->info = x;
    P->next = NULL;
    CreateList(P->LP);
    return P;
}

void dealokasi(addressPenjual &P)
{
    addressPenawaran K;
    while (!isEmpty(P->LP))
    {
        deleteFirst(P->LP, K);
        dealokasi(K);
    }
    delete P;
    P = NULL;
}

addressPenjual findElm(const ListPenjual &LPj, const string &idPenjual)
{
    addressPenjual P = LPj.first;
    while (P != NULL && P->info.idPenjual != idPenjual)
    {
        P = P->next;
    }
    return P;
}

void insertFirst(ListPenjual &LPj, addressPenjual P)
{
    P->next = LPj.first;
    LPj.first = P;
}

void insertAfter(ListPenjual &LPj, addressPenjual Prec, addressPenjual P)
{
    if (Prec == NULL)
    {
        insertFirst(LPj, P);
    }
    else
    {
        P->next = Prec->next;
        Prec->next = P;
    }
}

void insertLast(ListPenjual &LPj, addressPenjual P)
{
    if (isEmpty(LPj))
    {
        insertFirst(LPj, P);
    }
    else
    {
        addressPenjual Q = LPj.first;
        while (Q->next != NULL)
        {
            Q = Q->next;
        }
        Q->next = P;
    }
}

void deleteFirst(ListPenjual &LPj, addressPenjual &P)
{
    if (isEmpty(LPj))
    {
        P = NULL;
    }
    else
    {
        P = LPj.first;
        LPj.first = P->next;
        P->next = NULL;
    }
}

void deleteLast(ListPenjual &LPj, addressPenjual &P)
{
    if (isEmpty(LPj))
    {
        P = NULL;
    }
    else if (LPj.first->next == NULL)
    {
        deleteFirst(LPj, P);
    }
    else
    {
        addressPenjual Q = LPj.first;
        while (Q->next->next != NULL)
        {
            Q = Q->next;
        }
        P = Q->next;
        Q->next = NULL;
    }
}

void deleteAfter(ListPenjual &LPj, addressPenjual Prec, addressPenjual &P)
{
    if (Prec == NULL)
    {
        deleteFirst(LPj, P);
    }
    else if (Prec->next == NULL)
    {
        P = NULL;
    }
    else
    {
        P = Prec->next;
        Prec->next = P->next;
        P->next = NULL;
    }
}

void printInfo(const ListPenjual &LPj)
{
    if (isEmpty(LPj))
    {
        cout << "(List penjual kosong)" << endl;
    }
    else
    {
        addressPenjual P = LPj.first;
        int i = 1;
        while (P != NULL)
        {
            cout << i << ". [" << P->info.idPenjual << "] " << P->info.nama
                 << " | Kontak: " << P->info.kontak << endl;
            printInfo(P->LP);
            i++;
            P = P->next;
        }
    }
}

bool isMenuDitawarkan(const ListPenjual &LPj, addressMenu PM)
{
    bool ditawarkan = false;
    addressPenjual P = LPj.first;
    while (P != NULL && !ditawarkan)
    {
        addressPenawaran K = P->LP.first;
        while (K != NULL && !ditawarkan)
        {
            if (K->pMenu == PM)
            {
                ditawarkan = true;
            }
            K = K->next;
        }
        P = P->next;
    }
    return ditawarkan;
}


infotypePenjual inputPenjual()
{
    infotypePenjual x;
    cout << "ID penjual : ";
    getline(cin >> ws, x.idPenjual);
    cout << "Nama       : ";
    getline(cin, x.nama);
    cout << "Kontak     : ";
    getline(cin, x.kontak);
    return x;
}