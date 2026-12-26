#ifndef BST_H
#define BST_H

#include <iostream>
#include <string>
#include "MLL.h" 
using namespace std;

struct InfoBST {
    string nis;
    string nama;
    string kodeKelas;
    float nilaiRataRata;
};

// Pointer BST
typedef struct ElmBST *adrBST;

// Node BST
struct ElmBST {
    InfoBST info;
    adrBST left;
    adrBST right;
};

// ==========================================
// CODE DASAR BST
// ==========================================

void createTree(adrBST &root);
/* I.S. Sembarang
   F.S. Terbentuk pohon BST kosong (root = nullptr) */

adrBST alokasiBST(InfoBST data);
/* I.S. Data InfoBST terdefinisi
   F.S. Mengembalikan alamat elemen BST baru dengan left = nullptr dan right = nullptr */

// 1. Insert node berdasarkan key nilaiRataRata
void insertBST(adrBST &root, adrBST P);
/* I.S. root mungkin kosong, P terdefinisi
   F.S. Node P dimasukkan ke BST berdasarkan key nilaiRataRata (nilai kembar masuk subtree kanan) */

// 2. Mencari node berdasarkan key
adrBST searchBST(adrBST root, float nilaiRataRata);
/* I.S. root terdefinisi, nilaiRataRata terdefinisi
   F.S. Mengembalikan alamat node pertama yang memiliki nilaiRataRata tersebut, atau nullptr jika tidak ada */

void searchAllBST(adrBST root, float targetNilai, int &jumlahKetemu);
/* I.S. root dan targetNilai terdefinisi, jumlahKetemu bernilai 0
   F.S. Menampilkan seluruh node BST yang memiliki nilaiRataRata mendekati targetNilai
        (toleransi 0.01 untuk pembulatan float & menangani key kembar) */

// 3. Menghapus node (kasus daun, satu anak, dan dua anak)
void deleteBST(adrBST &root, float nilaiRataRata, string nis);
/* I.S. root terdefinisi, nilaiRataRata dan nis terdefinisi
   F.S. Node dengan nilaiRataRata dan nis yang cocok dihapus dari BST (menangani kasus daun, 1 anak, dan 2 anak) */

// 4. Traversal in-order, pre-order, dan post-order
void inOrder(adrBST root);
/* I.S. root terdefinisi
   F.S. Menampilkan seluruh node BST secara in-order (ascending) */

void preOrder(adrBST root);
/* I.S. root terdefinisi
   F.S. Menampilkan seluruh node BST secara pre-order */

void postOrder(adrBST root);
/* I.S. root terdefinisi
   F.S. Menampilkan seluruh node BST secara post-order */

// 5. Menampilkan nilai minimum, maksimum, tinggi pohon, dan jumlah node
float minNilai(adrBST root);
/* I.S. root tidak kosong
   F.S. Mengembalikan nilai rata-rata terkecil pada BST */

float maxNilai(adrBST root);
/* I.S. root tidak kosong
   F.S. Mengembalikan nilai rata-rata terbesar pada BST */

int heightTree(adrBST root);
/* I.S. root terdefinisi
   F.S. Mengembalikan tinggi pohon BST (0 jika kosong) */

int countNode(adrBST root);
/* I.S. root terdefinisi
   F.S. Mengembalikan total jumlah node yang ada di dalam BST */

// ==========================================
// HELPER SINKRONISASI MLL - BST
// ==========================================

void updateKelasDiBST(adrBST root, string nis, string kodeKelasBaru);
/* I.S. root, nis, dan kodeKelasBaru terdefinisi
   F.S. Mengubah kodeKelas pada node BST milik siswa ber-nis tersebut menjadi kodeKelasBaru */

// ==========================================
// FUNGSIONALITAS KHUSUS BST (NO. 1 & 2)
// ==========================================

// Fungsionalitas Khusus 1: Menginput nilai siswa, menghitung rata-rata, dan memperbarui posisinya di BST
void inputNilaiSiswa(ListKelas &L, adrBST &root, string nis, float tugas, float uts, float uas);
/* I.S. List L, root BST, nis siswa, serta nilai tugas, UTS, dan UAS terdefinisi
   F.S. Jika siswa ditemukan di MLL, nilai dan rata-ratanya diperbarui di MLL lalu posisi nodenya di BST diperbarui */

// Fungsionalitas Khusus 2: Menampilkan peringkat 10 besar seluruh sekolah (reverse in-order) beserta kelasnya
void tampilPeringkat10Besar(adrBST root);
/* I.S. root BST terdefinisi
   F.S. Menampilkan maksimal 10 siswa dengan nilai rata-rata tertinggi secara reverse in-order beserta kode kelasnya */

void reverseInOrder10(adrBST root, int &counter);
/* I.S. root terdefinisi, counter bernilai 0
   F.S. Helper rekursif traversal kanan-akar-kiri untuk mencetak maksimal 10 peringkat teratas */

// ==========================================
// FUNGSIONALITAS SARAN
// ==========================================

// Fungsionalitas Saran 1: Berguna untuk melihat hasil konversi nilai jadi A-E
char konversiPredikat(float nilaiRataRata);
/* I.S. nilaiRataRata terdefinisi (0 - 100)
   F.S. Mengembalikan predikat huruf ('A', 'B', 'C', 'D', atau 'E') */

// Fungsionalitas Saran 2: Kenaikan kelas massal untuk siswa yang lulus KKM
void kenaikanKelasMassal(ListKelas &L, adrBST &root, string kodeAsal, string kodeTujuan, float kkm);
/* I.S. List L, root BST, kodeAsal, kodeTujuan, dan kkm terdefinisi
   F.S. Siswa di kelas asal dengan nilaiRataRata >= kkm dipindah ke kelas tujuan (tingkat + 1)
        selama kapasitas tujuan mencukupi, dan kodeKelas di BST ikut diperbarui */
#endif