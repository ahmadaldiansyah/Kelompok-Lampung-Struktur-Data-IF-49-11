#ifndef MLL_H
#define MLL_H

#include <iostream>
#include <string>
using namespace std;

// Pointer untuk elemen kelas dan siswa
typedef struct ElmSiswa *adrSiswa;
typedef struct ElmKelas *adrKelas;

// Data Parent: Kelas
struct InfoKelas {
    string kodeKelas;
    int tingkat;       // Contoh: 10, 11, 12
    string waliKelas;
    int kapasitas;
};

// Data Child: Siswa
struct InfoSiswa {
    string nis;
    string nama;
    float nilaiTugas;
    float nilaiUTS;
    float nilaiUAS;
    float nilaiRataRata;
    int hadir = 0;
    int izin = 0;
    int alfa = 0;
};

// Node Child (Singly Linked List di dalam masing-masing Parent)
struct ElmSiswa {
    InfoSiswa info;
    adrSiswa next;
};

// Node Parent (Doubly Linked List untuk Kelas)
struct ElmKelas {
    InfoKelas info;
    adrKelas next;
    adrKelas prev;
    adrSiswa firstSiswa; // Pointer ke list child milik kelas ini (Model MLL-00)
};

// List Utama MLL
struct ListKelas {
    adrKelas first;
    adrKelas last;
};

// ==========================================
// PRIMITIF DASAR MLL (MODEL MLL-00: 1-N)
// ==========================================

void createListKelas(ListKelas &L);
/* I.S. Sembarang
   F.S. Terbentuk list kelas kosong (first = nullptr, last = nullptr) */

adrKelas alokasiKelas(InfoKelas data);
/* I.S. Data kelas terdefinisi
   F.S. Mengembalikan alamat elemen kelas baru dengan firstSiswa = nullptr */

adrSiswa alokasiSiswa(InfoSiswa data);
/* I.S. Data siswa terdefinisi
   F.S. Mengembalikan alamat elemen siswa baru dengan next = nullptr */

// 1. Menambah elemen parent & child (Cara insert berbeda: Parent Insert First, Child Insert Last)
void insertFirstKelas(ListKelas &L, adrKelas P);
/* I.S. List L mungkin kosong, P terdefinisi
   F.S. Elemen P ditambahkan sebagai elemen pertama pada list kelas L */

void insertLastSiswa(adrKelas P, adrSiswa C);
/* I.S. Elemen kelas P terdefinisi, C terdefinisi
   F.S. Elemen C ditambahkan sebagai siswa terakhir di kelas P */

// 2. Menghapus elemen parent beserta child-nya, dan menghapus child tertentu
void deleteSiswa(adrKelas P, string nis, adrSiswa &C);
/* I.S. Kelas P terdefinisi, nis terdefinisi
   F.S. Siswa dengan NIS tersebut dilepas dari kelas P dan alamatnya disimpan di C (nullptr jika tidak ditemukan) */

void deleteKelas(ListKelas &L, string kodeKelas, adrKelas &P);
/* I.S. List L terdefinisi, kodeKelas terdefinisi
   F.S. Kelas beserta seluruh siswa di dalamnya dihapus dari list L */

// 3. Mencari elemen parent, child, dan mengecek relasi
adrKelas findKelas(ListKelas L, string kodeKelas);
/* I.S. List L terdefinisi, kodeKelas terdefinisi
   F.S. Mengembalikan alamat kelas jika ditemukan, atau nullptr jika tidak ada */

adrSiswa findSiswaInKelas(adrKelas P, string nis);
/* I.S. Kelas P terdefinisi, nis terdefinisi
   F.S. Mengembalikan alamat siswa pada kelas P jika ada, atau nullptr jika tidak ada */

adrSiswa findSiswaGlobal(ListKelas L, string nis, adrKelas &kelasAsal);
/* I.S. List L terdefinisi, nis terdefinisi
   F.S. Mengembalikan alamat siswa di seluruh sekolah serta mengisi kelasAsal tempat siswa terdaftar */

bool isSiswaInKelas(adrKelas P, string nis);
/* I.S. Kelas P terdefinisi, nis terdefinisi
   F.S. Mengembalikan true jika siswa terdaftar di kelas P, false jika tidak */

// 4 & 5. Menampilkan data dan menghitung jumlah child
int countSiswaInKelas(adrKelas P);
/* I.S. Kelas P terdefinisi
   F.S. Mengembalikan jumlah siswa yang saat ini terdaftar di kelas P */

void showAllKelasAndSiswa(ListKelas L);
/* I.S. List L terdefinisi
   F.S. Menampilkan seluruh data kelas beserta daftar siswa di dalamnya */

void showAllSiswaWithKelas(ListKelas L);
/* I.S. List L terdefinisi
   F.S. Menampilkan seluruh siswa beserta informasi kelas tempatnya terdaftar */

// ==========================================
// FUNGSIONALITAS KHUSUS MLL (NO. 3 & 4)
// ==========================================

// Fungsionalitas Khusus 3: Memindahkan siswa ke kelas lain pada tingkat yang sama dengan pengecekan kapasitas
void pindahKelasSiswa(ListKelas &L, string nis, string kodeKelasTujuan);
/* I.S. List L, nis siswa, dan kodeKelasTujuan terdefinisi
   F.S. Jika kelas asal & tujuan valid, berada pada tingkat yang sama, dan kapasitas tujuan mencukupi,
        siswa dipindahkan ke kelas tujuan. Jika gagal, ditampilkan pesan alasan kegagalan */

// Fungsionalitas Khusus 4: Menampilkan kelas dengan rata-rata nilai tertinggi dan siswa yang nilainya di bawah KKM
void laporanKelasTertinggiDanKKM(ListKelas L, float kkm);
/* I.S. List L terdefinisi, nilai batas KKM terdefinisi
   F.S. Menampilkan kelas dengan rata-rata nilai siswa tertinggi di sekolah, serta daftar seluruh
        siswa yang memiliki nilai rata-rata di bawah KKM */

// ==========================================
// FUNGSIONALITAS SARAN (OPSIONAL)
// ==========================================

// Fungsionalitas Saran 3: Mencatat dan menampilkan rekap kehadiran per siswa
void catatKehadiranSiswa(ListKelas &L, string nis, int hadir, int izin, int alfa);
/* I.S. List L, nis, serta tambahan jumlah hadir, izin, dan alfa terdefinisi
   F.S. Data kehadiran siswa ber-nis bertambah sesuai input jika siswa ditemukan */

void tampilRekapKehadiran(ListKelas L);
/* I.S. List L terdefinisi
   F.S. Menampilkan rekap kehadiran (Hadir, Izin, Alfa, dan persentase hadir) seluruh siswa per kelas */
#endif