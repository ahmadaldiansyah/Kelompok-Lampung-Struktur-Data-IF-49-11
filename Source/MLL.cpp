include <iostream>
include "MLL.h"

using namespace std;

void createList(ListKelas &L){
    L.first = nullptr;
};

adrKelas createKelas(infotypeKelas x){
    
    adrKelas P = new ElmKelas;
    P->info = x;
    P->next = nullptr;
    P->firstSiswa = nullptr;

    return P;
};