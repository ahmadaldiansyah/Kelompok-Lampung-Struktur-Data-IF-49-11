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

// Search kelas berdasarkan kode kelas
adrKelas searchKelas(ListKelas L, string kode) {
    adrKelas P;

    P = L.first;

    while (P != NULL && P->info.kodeKelas != kode) {
        P = P->next;
    }

    return P;
}

// Search siswa berdasarkan NIS
adrSiswa searchSiswa(adrKelas K, string NIS) {
    adrSiswa P;

    if (K != NULL) {
        P = K->firstSiswa;

        while (P != NULL && P->info.NIS != NIS) {
            P = P->next;
        }

        return P;
    }

    return NULL;
}

// Menghitung jumlah siswa dalam kelas
int countSiswa(adrKelas K) {
    adrSiswa P;
    int jumlah;

    jumlah = 0;

    if (K != NULL) {
        P = K->firstSiswa;

        while (P != NULL) {
            jumlah = jumlah + 1;
            P = P->next;
        }
    }

    return jumlah;
}

// Delete siswa berdasarkan NIS
void deleteSiswa(adrKelas K, string NIS) {
    adrSiswa P;
    adrSiswa Q;

    if (K == NULL || K->firstSiswa == NULL) {
        cout << "Data siswa tidak ditemukan!" << endl;
    } else {
        P = K->firstSiswa;

        if (P->info.NIS == NIS) {
            K->firstSiswa = P->next;
            delete P;

            cout << "Siswa berhasil dihapus!" << endl;
        } else {
            Q = P;

            while (P != NULL && P->info.NIS != NIS) {
                Q = P;
                P = P->next;
            }

            if (P == NULL) {
                cout << "Data siswa tidak ditemukan!" << endl;
            } else {
                Q->next = P->next;
                delete P;

                cout << "Siswa berhasil dihapus!" << endl;
            }
        }
    }
}

// Delete kelas berdasarkan kode kelas
void deleteKelas(ListKelas &L, string kode) {
    adrKelas P;
    adrKelas Q;
    adrSiswa S;

    P = L.first;

    if (P == NULL) {
        cout << "Data kelas kosong!" << endl;
    } else {
        if (P->info.kodeKelas == kode) {
            L.first = P->next;
        } else {
            Q = P;

            while (P != NULL && P->info.kodeKelas != kode) {
                Q = P;
                P = P->next;
            }

            if (P == NULL) {
                cout << "Kelas tidak ditemukan!" << endl;
                return;
            }

            Q->next = P->next;
        }

        // Menghapus seluruh siswa dalam kelas
        S = P->firstSiswa;

        while (S != NULL) {
            adrSiswa R;

            R = S;
            S = S->next;
            delete R;
        }

        delete P;

        cout << "Kelas dan seluruh siswanya berhasil dihapus!" << endl;
    }
}

// Menampilkan seluruh kelas dan siswa
void showSiswa(adrKelas K) {
    adrSiswa P;

    if (K == NULL || K->firstSiswa == NULL) {
        cout << "Belum ada siswa dalam kelas!" << endl;
    } else {
        P = K->firstSiswa;

        while (P != NULL) {
            cout << "NIS           : " << P->info.NIS << endl;
            cout << "Nama          : " << P->info.nama << endl;
            cout << "Nilai Tugas   : " << P->info.nilaiTugas << endl;
            cout << "Nilai UTS     : " << P->info.nilaiUTS << endl;
            cout << "Nilai UAS     : " << P->info.nilaiUAS << endl;
            cout << "Nilai Rata-rata: " << P->info.nilaiRataRata << endl;
            cout << "-----------------------------" << endl;

            P = P->next;
        }
    }
}

// Menampilkan seluruh siswa dalam kelas
void showAll(ListKelas L) {
    adrKelas P;

    P = L.first;

    if (P == NULL) {
        cout << "Belum ada data kelas!" << endl;
    } else {
        while (P != NULL) {
            cout << "\n================================" << endl;
            cout << "KODE KELAS : " << P->info.kodeKelas << endl;
            cout << "TINGKAT    : " << P->info.tingkat << endl;
            cout << "WALI KELAS : " << P->info.waliKelas << endl;
            cout << "KAPASITAS  : " << P->info.kapasitas << endl;
            cout << "JUMLAH SISWA: " << countSiswa(P) << endl;
            cout << "================================" << endl;

            showSiswa(P);

            P = P->next;
        }
    }
}