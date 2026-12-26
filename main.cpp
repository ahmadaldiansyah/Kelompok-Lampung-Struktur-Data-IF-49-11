#include <iostream>
#include <string>
#include "Header/MLL.h"
#include "Header/BST.h"

using namespace std;

// I.S. Sembarang
// F.S. Menampilkan daftar menu utama aplikasi Manajemen Kelas Sekolah
void tampilMenu() {
    cout << "\n=============================================" << endl;
    cout << "     SISTEM MANAJEMEN KELAS SEKOLAH" << endl;
    cout << "=============================================" << endl;
    cout << "1.  Tambah Kelas Baru (MLL)" << endl;
    cout << "2.  Tambah Siswa ke Kelas (MLL + BST)" << endl;
    cout << "3.  Tampilkan Semua Kelas & Siswa (MLL)" << endl;
    cout << "4.  Tampilkan Semua Siswa & Kelasnya (MLL)" << endl;
    cout << "5.  Hapus Siswa (MLL + BST)" << endl;
    cout << "6.  Hapus Kelas Beserta Siswanya (MLL + BST)" << endl;
    cout << "7.  [Wajib #1] Input / Update Nilai Siswa (BST)" << endl;
    cout << "8.  [Wajib #2] Peringkat 10 Besar Sekolah (BST)" << endl;
    cout << "9.  [Wajib #3] Pindah Kelas Siswa (MLL + Sync BST)" << endl;
    cout << "10. [Wajib #4] Kelas Rata-Rata Tertinggi & Di Bawah KKM (MLL)" << endl;
    cout << "11. Traversal & Statistik BST (In/Pre/Post, Min/Max/Tinggi)" << endl;
    cout << "12. [Saran #2] Kenaikan Kelas Massal (Lulus KKM)" << endl;
    cout << "13. [Saran #3] Catat & Rekap Kehadiran Siswa" << endl;
    cout << "14. Pencarian Data & Cek Relasi (MLL + BST)" << endl;
    cout << "0.  Keluar" << endl;
    cout << "=============================================" << endl;
    cout << "Pilihan Anda: ";
}

// I.S. ListKelas L dan root BST kosong
// F.S. Mengisi data dummy awal (3 kelas dan 6 siswa) ke dalam MLL dan BST untuk keperluan demo
void initDummyData(ListKelas &L, adrBST &root) {
    // Tambah 3 kelas
    InfoKelas k1 = {"10-A", 10, "Pak Budi", 30};
    InfoKelas k2 = {"10-B", 10, "Bu Sari", 2};
    InfoKelas k3 = {"11-A", 11, "Pak Andi", 30};
    insertFirstKelas(L, alokasiKelas(k3));
    insertFirstKelas(L, alokasiKelas(k2));
    insertFirstKelas(L, alokasiKelas(k1));

    // Helper data siswa awal
    InfoSiswa dataAwal[6] = {
        {"1001", "Aldi", 85, 88, 90, (85 + 88 + 90) / 3.0f},
        {"1002", "Bima", 70, 68, 72, (70 + 68 + 72) / 3.0f},
        {"1003", "Citra", 92, 95, 94, (92 + 95 + 94) / 3.0f},
        {"1004", "Dina", 60, 65, 62, (60 + 65 + 62) / 3.0f},
        {"1005", "Eko", 80, 82, 84, (80 + 82 + 84) / 3.0f},
        {"1006", "Fani", 88, 86, 87, (88 + 86 + 87) / 3.0f}
    };
    string kelasAwal[6] = {"10-A", "10-A", "10-B", "10-B", "11-A", "11-A"};

    int i = 0;
    while (i < 6) {
        adrKelas K = findKelas(L, kelasAwal[i]);
        if (K != nullptr) {
            insertLastSiswa(K, alokasiSiswa(dataAwal[i]));
            InfoBST nodeData = {
                dataAwal[i].nis,
                dataAwal[i].nama,
                kelasAwal[i],
                dataAwal[i].nilaiRataRata
            };
            insertBST(root, alokasiBST(nodeData));
        }
        i++;
    }
}

// I.S. label terdefinisi
// F.S. Mengembalikan nilai float yang valid dalam rentang 0 sampai 100
float inputNilaiValid(string label) {
    float nilai;
    cout << label;
    cin >> nilai;
    while (nilai < 0.0f || nilai > 100.0f) {
        cout << "Nilai harus di antara 0 - 100. " << label;
        cin >> nilai;
    }
    return nilai;
}

int main() {
    ListKelas L;
    adrBST root;
    createListKelas(L);
    createTree(root);

    // Muat data dummy awal agar program langsung siap diuji
    initDummyData(L, root);

    int pilihan = -1;
    while (pilihan != 0) {
        tampilMenu();
        cin >> pilihan;

        if (pilihan == 1) {
            InfoKelas data;
            cout << "Kode Kelas (contoh 10-C): ";
            cin >> data.kodeKelas;
            cout << "Tingkat (10/11/12): ";
            cin >> data.tingkat;
            cin.ignore();
            cout << "Nama Wali Kelas: ";
            getline(cin, data.waliKelas);
            cout << "Kapasitas Kelas: ";
            cin >> data.kapasitas;
            while (data.kapasitas <= 0) {
                cout << "Kapasitas harus lebih dari 0. Kapasitas Kelas: ";
                cin >> data.kapasitas;
            }

            if (findKelas(L, data.kodeKelas) != nullptr) {
                cout << "Gagal: Kode kelas sudah terdaftar." << endl;
            } else {
                insertFirstKelas(L, alokasiKelas(data));
                cout << "Kelas " << data.kodeKelas << " berhasil ditambahkan." << endl;
            }

        } else if (pilihan == 2) {
            string kodeKelas;
            InfoSiswa s;
            cout << "Masukkan Kode Kelas Tujuan: ";
            cin >> kodeKelas;

            adrKelas K = findKelas(L, kodeKelas);
            if (K == nullptr) {
                cout << "Gagal: Kelas tidak ditemukan." << endl;
            } else if (countSiswaInKelas(K) >= K->info.kapasitas) {
                cout << "Gagal: Kapasitas kelas " << kodeKelas << " sudah penuh." << endl;
            } else {
                cout << "NIS Siswa: ";
                cin >> s.nis;
                adrKelas cekAsal = nullptr;
                if (findSiswaGlobal(L, s.nis, cekAsal) != nullptr) {
                    cout << "Gagal: Siswa dengan NIS tersebut sudah terdaftar." << endl;
                } else {
                    cin.ignore();
                    cout << "Nama Siswa: ";
                    getline(cin, s.nama);
                    s.nilaiTugas = inputNilaiValid("Nilai Tugas: ");
                    s.nilaiUTS = inputNilaiValid("Nilai UTS: ");
                    s.nilaiUAS = inputNilaiValid("Nilai UAS: ");
                    s.nilaiRataRata = (s.nilaiTugas + s.nilaiUTS + s.nilaiUAS) / 3.0f;

                    insertLastSiswa(K, alokasiSiswa(s));
                    InfoBST b = {s.nis, s.nama, kodeKelas, s.nilaiRataRata};
                    insertBST(root, alokasiBST(b));

                    cout << "Siswa " << s.nama << " berhasil masuk ke kelas " << kodeKelas << "." << endl;
                }
            }

        } else if (pilihan == 3) {
            showAllKelasAndSiswa(L);

        } else if (pilihan == 4) {
            showAllSiswaWithKelas(L);

        } else if (pilihan == 5) {
            string nis;
            cout << "Masukkan NIS siswa yang akan dihapus: ";
            cin >> nis;

            adrKelas kelasAsal = nullptr;
            adrSiswa S = findSiswaGlobal(L, nis, kelasAsal);
            if (S != nullptr && kelasAsal != nullptr) {
                float rataLama = S->info.nilaiRataRata;
                adrSiswa hapus = nullptr;
                deleteSiswa(kelasAsal, nis, hapus);
                if (hapus != nullptr) {
                    delete hapus;
                }
                deleteBST(root, rataLama, nis);
                cout << "Siswa dengan NIS " << nis << " berhasil dihapus dari MLL dan BST." << endl;
            } else {
                cout << "Siswa tidak ditemukan." << endl;
            }

        } else if (pilihan == 6) {
            string kodeKelas;
            cout << "Masukkan Kode Kelas yang akan dihapus: ";
            cin >> kodeKelas;

            adrKelas K = findKelas(L, kodeKelas);
            if (K != nullptr) {
                // Hapus seluruh siswa kelas tersebut dari BST terlebih dahulu
                adrSiswa curr = K->firstSiswa;
                while (curr != nullptr) {
                    deleteBST(root, curr->info.nilaiRataRata, curr->info.nis);
                    curr = curr->next;
                }
                adrKelas hapusK = nullptr;
                deleteKelas(L, kodeKelas, hapusK);
                if (hapusK != nullptr) {
                    delete hapusK;
                }
                cout << "Kelas " << kodeKelas << " beserta seluruh siswanya berhasil dihapus." << endl;
            } else {
                cout << "Kelas tidak ditemukan." << endl;
            }

        } else if (pilihan == 7) {
            string nis;
            float tugas, uts, uas;
            cout << "Masukkan NIS Siswa: ";
            cin >> nis;
            tugas = inputNilaiValid("Nilai Tugas Baru: ");
            uts = inputNilaiValid("Nilai UTS Baru: ");
            uas = inputNilaiValid("Nilai UAS Baru: ");
            inputNilaiSiswa(L, root, nis, tugas, uts, uas);

        } else if (pilihan == 8) {
            tampilPeringkat10Besar(root);

        } else if (pilihan == 9) {
            string nis, kodeTujuan;
            cout << "Masukkan NIS Siswa yang akan pindah: ";
            cin >> nis;
            cout << "Masukkan Kode Kelas Tujuan: ";
            cin >> kodeTujuan;

            pindahKelasSiswa(L, nis, kodeTujuan);

            // Sinkronkan kodeKelas di BST berdasarkan kelas aktual siswa di MLL
            adrKelas kelasBaru = nullptr;
            if (findSiswaGlobal(L, nis, kelasBaru) != nullptr && kelasBaru != nullptr) {
                updateKelasDiBST(root, nis, kelasBaru->info.kodeKelas);
            }

        } else if (pilihan == 10) {
            float kkm = inputNilaiValid("Masukkan batas nilai KKM: ");
            laporanKelasTertinggiDanKKM(L, kkm);

        } else if (pilihan == 11) {
            cout << "\n--- Traversal In-Order (Terurut Naik) ---" << endl;
            inOrder(root);
            cout << "\n--- Traversal Pre-Order ---" << endl;
            preOrder(root);
            cout << "\n--- Traversal Post-Order ---" << endl;
            postOrder(root);
            cout << "\n--- Statistik Pohon BST ---" << endl;
            cout << "Jumlah Node     : " << countNode(root) << endl;
            cout << "Tinggi Pohon    : " << heightTree(root) << endl;
            if (root != nullptr) {
                cout << "Nilai Terendah  : " << minNilai(root) << endl;
                cout << "Nilai Tertinggi : " << maxNilai(root) << endl;
            }
        
        } else if (pilihan == 12) {
            string asal, tujuan;
            float kkm;
            cout << "Kode Kelas Asal (mis. 10-A): ";
            cin >> asal;
            cout << "Kode Kelas Tujuan (mis. 11-A): ";
            cin >> tujuan;
            kkm = inputNilaiValid("Batas Nilai KKM: ");
            kenaikanKelasMassal(L, root, asal, tujuan, kkm);

        } else if (pilihan == 13) {
            int sub;
            cout << "1. Input Kehadiran Siswa | 2. Tampilkan Rekap Kehadiran: ";
            cin >> sub;
            if (sub == 1) {
                string nis;
                int h, i, a;
                cout << "NIS Siswa: ";
                cin >> nis;
                cout << "Tambah Hadir: ";
                cin >> h;
                cout << "Tambah Izin: ";
                cin >> i;
                cout << "Tambah Alfa: ";
                cin >> a;
                catatKehadiranSiswa(L, nis, h, i, a);
            } else {
                tampilRekapKehadiran(L);
            }

        } else if (pilihan == 14) {
            int subCari;
            cout << "\n--- Menu Pencarian & Cek Relasi ---" << endl;
            cout << "1. Cari Kelas berdasarkan Kode Kelas (MLL)" << endl;
            cout << "2. Cari Siswa berdasarkan NIS (MLL)" << endl;
            cout << "3. Cek Relasi Siswa dalam Kelas (MLL)" << endl;
            cout << "4. Cari Node berdasarkan Nilai Rata-Rata (BST)" << endl;
            cout << "Pilihan pencarian: ";
            cin >> subCari;

            if (subCari == 1) {
                string kodeKelas;
                cout << "Masukkan Kode Kelas: ";
                cin >> kodeKelas;
                adrKelas K = findKelas(L, kodeKelas);
                if (K != nullptr) {
                    cout << "Kelas ditemukan:" << endl;
                    cout << "  Kode Kelas : " << K->info.kodeKelas << endl;
                    cout << "  Tingkat    : " << K->info.tingkat << endl;
                    cout << "  Wali Kelas : " << K->info.waliKelas << endl;
                    cout << "  Kapasitas  : " << countSiswaInKelas(K)
                         << " / " << K->info.kapasitas << " siswa" << endl;
                } else {
                    cout << "Kelas dengan kode " << kodeKelas << " tidak ditemukan." << endl;
                }
            } else if (subCari == 2) {
                string nis;
                cout << "Masukkan NIS Siswa: ";
                cin >> nis;
                adrKelas kelasAsal = nullptr;
                adrSiswa S = findSiswaGlobal(L, nis, kelasAsal);
                if (S != nullptr && kelasAsal != nullptr) {
                    cout << "Siswa ditemukan:" << endl;
                    cout << "  NIS        : " << S->info.nis << endl;
                    cout << "  Nama       : " << S->info.nama << endl;
                    cout << "  Kelas      : " << kelasAsal->info.kodeKelas
                         << " (Tingkat " << kelasAsal->info.tingkat << ")" << endl;
                    cout << "  Nilai      : Tugas=" << S->info.nilaiTugas
                         << ", UTS=" << S->info.nilaiUTS
                         << ", UAS=" << S->info.nilaiUAS << endl;
                    cout << "  Rata-rata  : " << S->info.nilaiRataRata
                         << " [" << konversiPredikat(S->info.nilaiRataRata) << "]" << endl;
                } else {
                    cout << "Siswa dengan NIS " << nis << " tidak ditemukan." << endl;
                }
            } else if (subCari == 3) {
                string kodeKelas, nis;
                cout << "Masukkan Kode Kelas: ";
                cin >> kodeKelas;
                cout << "Masukkan NIS Siswa : ";
                cin >> nis;
                adrKelas K = findKelas(L, kodeKelas);
                if (K == nullptr) {
                    cout << "Kelas " << kodeKelas << " tidak ditemukan." << endl;
                } else if (isSiswaInKelas(K, nis)) {
                    cout << "Hasil: Siswa dengan NIS " << nis
                         << " TERDAFTAR di kelas " << kodeKelas << "." << endl;
                } else {
                    cout << "Hasil: Siswa dengan NIS " << nis
                         << " TIDAK terdaftar di kelas " << kodeKelas << "." << endl;
                }
            } else if (subCari == 4) {
                float targetNilai;
                cout << "Masukkan Nilai Rata-Rata yang dicari: ";
                cin >> targetNilai;
                int jumlahKetemu = 0;
                searchAllBST(root, targetNilai, jumlahKetemu);
                if (jumlahKetemu == 0) {
                    cout << "Tidak ditemukan siswa di BST dengan nilai rata-rata mendekati "
                         << targetNilai << "." << endl;
                }
            } else {
                cout << "Pilihan pencarian tidak valid." << endl;
            }

        } else if (pilihan == 0) {
            cout << "Terima kasih telah menggunakan sistem manajemen kelas sekolah." << endl;

        } else {
            cout << "Pilihan tidak valid, silakan coba lagi." << endl;
        }
    }

    return 0;
}