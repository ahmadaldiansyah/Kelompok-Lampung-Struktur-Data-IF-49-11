# Sistem Manajemen Kelas Sekolah

Tugas Besar Mata Kuliah **Struktur Data** — Kelas **IF-49-REG11** (Semester Ganjil 2026/2027)  
Program Studi S1 Informatika, Fakultas Informatika, Telkom University  
**Kelompok Lampung**

---

## Deskripsi Aplikasi

**Sistem Manajemen Kelas Sekolah** adalah aplikasi berbasis *console* dalam bahasa C++ yang mengimplementasikan struktur data **Multi Linked List (MLL-00)** dan **Binary Search Tree (BST)** untuk mengelola data kelas, siswa, nilai akademik, pemeringkatan, serta rekap kehadiran di sebuah sekolah.

Setiap kelas dapat menampung banyak siswa dengan batas kapasitas tertentu, sedangkan setiap siswa hanya terdaftar di satu kelas (relasi **1-N**). Nilai rata-rata siswa digunakan sebagai *key* pada BST untuk memudahkan pengurutan dan pemeringkatan siswa di seluruh sekolah.

---

## Daftar Anggota Kelompok

> **Catatan:** Silakan lengkapi nama dan NIM anggota kelompok di bawah ini.

| No | Nama Lengkap | NIM |
|----|--------------|-----|
| 1 | `Kora Lalita` | `103012500006` |
| 2 | `Ahmad Aldiansyah` | `103012500116` |
| 3 | `Muhammad Rakan Arami` | `103012500393` |

---

## Struktur Data yang Digunakan

### 1. Multi Linked List — Model `MLL-00` (Relasi 1-N)
- **Parent (`ElmKelas` — Doubly Linked List):**  
  Menyimpan data kelas (`kodeKelas`, `tingkat`, `waliKelas`, `kapasitas`) serta pointer `firstSiswa` yang menunjuk ke daftar siswa di kelas tersebut.  
  Operasi penambahan kelas menggunakan **Insert First** (`insertFirstKelas`).
- **Child (`ElmSiswa` — Singly Linked List per Parent):**  
  Menyimpan data siswa (`nis`, `nama`, `nilaiTugas`, `nilaiUTS`, `nilaiUAS`, `nilaiRataRata`, serta data kehadiran `hadir`, `izin`, `alfa`).  
  Operasi penambahan siswa menggunakan **Insert Last** (`insertLastSiswa`).

### 2. Binary Search Tree (`BST`)
- **Node (`ElmBST`):**  
  Menyimpan `nis`, `nama`, `kodeKelas`, dan `nilaiRataRata`.
- **Key BST:**  
  `nilaiRataRata` siswa.
- **Penanganan Key Kembar:**  
  Jika terdapat siswa dengan `nilaiRataRata` yang sama (`>=`), node baru ditempatkan pada **subtree kanan**. Pada operasi penghapusan (`deleteBST`), pencarian node juga mencocokkan `nis` agar node yang dihapus tepat sasaran.

---

## Fitur Aplikasi

### Fungsionalitas Umum (MLL & BST)
- Tambah kelas baru (MLL — Insert First) dan tambah siswa ke kelas dengan pengecekan kapasitas & duplikasi NIS (MLL — Insert Last + Insert BST).
- Pencarian data kelas (`findKelas`), pencarian siswa (`findSiswaGlobal`), pengecekan relasi siswa-kelas (`isSiswaInKelas`), serta pencarian nilai rata-rata pada BST (`searchBST`).
- Tampilkan seluruh kelas beserta daftar siswanya, serta tampilkan seluruh siswa beserta informasi kelasnya.
- Hapus siswa dari kelas (MLL) dan dari BST.
- Hapus kelas beserta seluruh siswa di dalamnya dari MLL dan BST.
- Traversal BST (`In-Order`, `Pre-Order`, `Post-Order`) serta statistik pohon (jumlah node, tinggi pohon, nilai terendah, nilai tertinggi).

### Fungsionalitas Khusus (Topik 4 — Manajemen Kelas Sekolah)
1. **Input / Update Nilai Siswa:** Mengubah nilai Tugas, UTS, dan UAS siswa, menghitung ulang nilai rata-rata, serta memperbarui posisi node siswa pada BST.
2. **Peringkat 10 Besar Sekolah:** Menampilkan maksimal 10 siswa dengan nilai rata-rata tertinggi beserta kelas dan predikatnya menggunakan traversal *reverse in-order*.
3. **Pindah Kelas Siswa:** Memindahkan siswa ke kelas lain pada **tingkat yang sama** dengan pengecekan kapasitas kelas tujuan dan sinkronisasi `kodeKelas` pada BST.
4. **Laporan Kelas Terbaik & Siswa di Bawah KKM:** Menampilkan kelas dengan rata-rata nilai tertinggi serta daftar seluruh siswa yang nilainya di bawah batas KKM.

### Fungsionalitas Saran (Eksplorasi)
1. **Konversi Nilai ke Predikat (A–E):** Mengonversi nilai rata-rata menjadi huruf mutu (`A`, `B`, `C`, `D`, `E`).
2. **Kenaikan Kelas Massal:** Memindahkan seluruh siswa yang memenuhi batas KKM dari kelas asal ke kelas tujuan (1 tingkat di atasnya) selama kapasitas mencukupi.
3. **Rekap Kehadiran Siswa:** Mencatat tambahan jumlah `Hadir`, `Izin`, `Alfa` per siswa dan menampilkan rekap persentase kehadiran per kelas.

---

## Struktur Direktori

```text
.
├── Header/
│   ├── BST.h          # Deklarasi ADT Binary Search Tree & fitur terkait BST
│   └── MLL.h          # Deklarasi ADT Multi Linked List (MLL-00) & fitur terkait MLL
├── Source/
│   ├── BST.cpp        # Implementasi fungsi/prosedur BST
│   └── MLL.cpp        # Implementasi fungsi/prosedur MLL
├── main.cpp           # Program utama & menu interaksi console
└── README.md          # Dokumentasi proyek
```

---

## Cara Menjalankan Program

### Prasyarat
- Compiler C++ (seperti `g++` / MinGW-w64 pada Windows, atau GCC/Clang pada Linux/macOS).

### 1. Kompilasi Program
Buka terminal di direktori utama repository, lalu jalankan perintah berikut:

**Windows (PowerShell / CMD):**
```bash
g++ main.cpp Source/MLL.cpp Source/BST.cpp -o main.exe
```

**Linux / macOS:**
```bash
g++ main.cpp Source/MLL.cpp Source/BST.cpp -o main
```

### 2. Menjalankan Program
**Windows:**
```bash
./main.exe
```

**Linux / macOS:**
```bash
./main
```

### 3. Panduan Penggunaan Singkat
- Saat program dijalankan, data *dummy* awal (3 kelas dan 6 siswa) otomatis dimuat agar fitur dapat langsung diuji.
- Pilih nomor menu (`1`–`14`) sesuai operasi yang ingin dijalankan, atau pilih `0` untuk keluar dari program.
