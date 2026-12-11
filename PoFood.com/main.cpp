#include "dummy.h"
#include "interface.h"

int main()
{
    ListPenjual LPj;        // list parent (penjual) beserta relasinya
    ListMenu LM;            // list child (menu)
    BST T;                  // tree pesanan

    CreateList(LPj);
    CreateList(LM);
    CreateTree(T);

    isiDummy(LPj, LM, T);
    jalankanAplikasi(LPj, LM, T);

    return 0;
}