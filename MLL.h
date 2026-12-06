#ifndef MLL_H
#define MLL_H

#include <iostream>
#include <string>
using namespace std;

// Tipe data siswa
struct infotypeSiswa
{
    string NIS;
    string nama;
    float nilaiTugas;
    float nilaiUTS;
    float nilaiUAS;
    float nilaiRataRata;
};

// Pointer siswa
typedef struct ElmSiswa *adrSiswa;

// Node siswa (Child)
struct ElmSiswa
{
    infotypeSiswa info;
    adrSiswa next;
};

// Tipe data kelas
struct infotypeKelas
{
    string kodeKelas;
    int tingkat;
    string waliKelas;
    int kapasitas;
};

// Pointer kelas
typedef struct ElmKelas *adrKelas;

// Node kelas (Parent)
struct ElmKelas
{
    infotypeKelas info;
    adrKelas next;
    adrSiswa firstSiswa;
};

// List kelas
struct ListKelas
{
    adrKelas first;
};

#endif
