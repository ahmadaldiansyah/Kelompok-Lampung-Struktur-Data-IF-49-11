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

// Membuat list kosong
void createList(ListKelas &L);
// Membuat elemen kelas
adrKelas createKelas(infotypeKelas x);
// Membuat elemen siswa
adrSiswa createSiswa(infotypeSiswa x);
// Insert kelas
void insertKelas(ListKelas &L, adrKelas P);
// Insert siswa
void insertSiswa(adrKelas K, adrSiswa P);
// Search kelas berdasarkan kode kelas
adrKelas searchKelas(ListKelas L, string kode);
// Search siswa berdasarkan NIS
adrSiswa searchSiswa(adrKelas K, string NIS);
// Menghitung jumlah siswa dalam kelas
int countSiswa(adrKelas K);
// Delete siswa berdasarkan NIS
void deleteSiswa(adrKelas K, string NIS);
// Delete kelas berdasarkan kode kelas
void deleteKelas(ListKelas &L, string kode);
// Menampilkan seluruh kelas dan siswa
void showAll(ListKelas L);
// Menampilkan seluruh siswa dalam kelas
void showSiswa(adrKelas K);

#endif
