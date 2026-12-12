#include <iostream>
#include <string>
#include "MLL.h"
#include "BST.h"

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
                    cout << "Nilai Tugas: ";
                    cin >> s.nilaiTugas;
                    cout << "Nilai UTS: ";
                    cin >> s.nilaiUTS;
                    cout << "Nilai UAS: ";
                    cin >> s.nilaiUAS;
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
            cout << "Nilai Tugas Baru: ";
            cin >> tugas;
            cout << "Nilai UTS Baru: ";
            cin >> uts;
            cout << "Nilai UAS Baru: ";
            cin >> uas;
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
            float kkm;
            cout << "Masukkan batas nilai KKM: ";
            cin >> kkm;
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
                cout << "Batas Nilai KKM: ";
                cin >> kkm;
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

        } else if (pilihan == 0) {
            cout << "Terima kasih telah menggunakan sistem manajemen kelas sekolah." << endl;

        } else {
            cout << "Pilihan tidak valid, silakan coba lagi." << endl;
        }
    }

    return 0;
}