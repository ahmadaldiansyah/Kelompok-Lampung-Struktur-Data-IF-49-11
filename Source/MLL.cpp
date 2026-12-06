#include <iostream>
#include "MLL.h"

using namespace std;

// Membuat list kosong
void createList(ListKelas &L){
    L.first = nullptr;
};

// Membuat elemen kelas
adrKelas createKelas(infotypeKelas x){

    adrKelas P = new ElmKelas;
    P->info = x;
    P->next = nullptr;
    P->firstSiswa = nullptr;

    return P;
};

// Membuat elemen siswa
adrSiswa createSiswa(infotypeSiswa x){
    adrSiswa P = new ElmSiswa;
    P->info = x;
    P->next = nullptr;

    return P;
};

// Insert kelas
void insertKelas(ListKelas &L, adrKelas P){
    if (L.first == nullptr) {
        L.first = P;
    }else{
        adrKelas Q = L.first;
        while (Q->next != nullptr) {
            Q = Q->next;
        }
        Q->next = P;
    }
};

// Insert siswa
void insertSiswa(adrKelas K, adrSiswa P){
    if (K != nullptr){
        if (K->firstSiswa == nullptr){
            K->firstSiswa = P;
        } else {
            adrSiswa Q = K->firstSiswa;
            while (Q->next != nullptr){
                Q = Q->next;
            }
            Q->next = P;
        }
    }
};