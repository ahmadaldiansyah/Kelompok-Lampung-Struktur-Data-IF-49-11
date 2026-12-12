#include "../Header/MLL.h"

void createListKelas(ListKelas &L) {
    L.first = nullptr;
    L.last = nullptr;
}

adrKelas alokasiKelas(InfoKelas data) {
    adrKelas P = new ElmKelas;
    P->info = data;
    P->next = nullptr;
    P->prev = nullptr;
    P->firstSiswa = nullptr;
    return P;
}

adrSiswa alokasiSiswa(InfoSiswa data) {
    adrSiswa C = new ElmSiswa;
    C->info = data;
    C->next = nullptr;
    return C;
}

void insertFirstKelas(ListKelas &L, adrKelas P) {
    if (L.first == nullptr) {
        L.first = P;
        L.last = P;
    } else {
        P->next = L.first;
        L.first->prev = P;
        L.first = P;
    }
}

void insertLastSiswa(adrKelas P, adrSiswa C) {
    if (P != nullptr && C != nullptr) {
        C->next = nullptr;
        if (P->firstSiswa == nullptr) {
            P->firstSiswa = C;
        } else {
            adrSiswa Q = P->firstSiswa;
            while (Q->next != nullptr) {
                Q = Q->next;
            }
            Q->next = C;
        }
    }
}

void deleteSiswa(adrKelas P, string nis, adrSiswa &C) {
    C = nullptr;
    if (P != nullptr && P->firstSiswa != nullptr) {
        adrSiswa curr = P->firstSiswa;
        adrSiswa prev = nullptr;
        bool found = false;

        while (curr != nullptr && !found) {
            if (curr->info.nis == nis) {
                found = true;
            } else {
                prev = curr;
                curr = curr->next;
            }
        }

        if (found) {
            C = curr;
            if (prev == nullptr) {
                P->firstSiswa = curr->next;
            } else {
                prev->next = curr->next;
            }
            C->next = nullptr;
        }
    }
}

void deleteKelas(ListKelas &L, string kodeKelas, adrKelas &P) {
    P = findKelas(L, kodeKelas);
    if (P != nullptr) {
        // Hapus seluruh child (siswa) di dalam kelas P terlebih dahulu
        adrSiswa curr = P->firstSiswa;
        while (curr != nullptr) {
            adrSiswa temp = curr;
            curr = curr->next;
            delete temp;
        }
        P->firstSiswa = nullptr;

        // Lepas node parent P dari ListKelas
        if (P == L.first && P == L.last) {
            L.first = nullptr;
            L.last = nullptr;
        } else if (P == L.first) {
            L.first = P->next;
            L.first->prev = nullptr;
        } else if (P == L.last) {
            L.last = P->prev;
            L.last->next = nullptr;
        } else {
            P->prev->next = P->next;
            P->next->prev = P->prev;
        }
        P->next = nullptr;
        P->prev = nullptr;
    }
}

adrKelas findKelas(ListKelas L, string kodeKelas) {
    adrKelas P = L.first;
    adrKelas foundKelas = nullptr;
    while (P != nullptr && foundKelas == nullptr) {
        if (P->info.kodeKelas == kodeKelas) {
            foundKelas = P;
        }
        P = P->next;
    }
    return foundKelas;
}

adrSiswa findSiswaInKelas(adrKelas P, string nis) {
    adrSiswa foundSiswa = nullptr;
    if (P != nullptr) {
        adrSiswa C = P->firstSiswa;
        while (C != nullptr && foundSiswa == nullptr) {
            if (C->info.nis == nis) {
                foundSiswa = C;
            }
            C = C->next;
        }
    }
    return foundSiswa;
}

adrSiswa findSiswaGlobal(ListKelas L, string nis, adrKelas &kelasAsal) {
    adrKelas P = L.first;
    adrSiswa foundSiswa = nullptr;
    kelasAsal = nullptr;

    while (P != nullptr && foundSiswa == nullptr) {
        adrSiswa C = findSiswaInKelas(P, nis);
        if (C != nullptr) {
            foundSiswa = C;
            kelasAsal = P;
        }
        P = P->next;
    }
    return foundSiswa;
}

bool isSiswaInKelas(adrKelas P, string nis) {
    return (findSiswaInKelas(P, nis) != nullptr);
}

int countSiswaInKelas(adrKelas P) {
    int count = 0;
    if (P != nullptr) {
        adrSiswa C = P->firstSiswa;
        while (C != nullptr) {
            count++;
            C = C->next;
        }
    }
    return count;
}

void showAllKelasAndSiswa(ListKelas L) {
    if (L.first == nullptr) {
        cout << "Data kelas masih kosong." << endl;
    } else {
        adrKelas P = L.first;
        while (P != nullptr) {
            int jml = countSiswaInKelas(P);
            cout << "==========================================" << endl;
            cout << "Kode Kelas : " << P->info.kodeKelas
                 << " (Tingkat " << P->info.tingkat << ")" << endl;
            cout << "Wali Kelas : " << P->info.waliKelas << endl;
            cout << "Kapasitas  : " << jml << " / " << P->info.kapasitas << " siswa" << endl;
            cout << "Daftar Siswa:" << endl;

            adrSiswa C = P->firstSiswa;
            if (C == nullptr) {
                cout << "  - Belum ada siswa terdaftar." << endl;
            } else {
                int no = 1;
                while (C != nullptr) {
                    cout << "  " << no << ". [" << C->info.nis << "] " << C->info.nama
                         << " | Tugas: " << C->info.nilaiTugas
                         << " | UTS: " << C->info.nilaiUTS
                         << " | UAS: " << C->info.nilaiUAS
                         << " | Rata-rata: " << C->info.nilaiRataRata << endl;
                    no++;
                    C = C->next;
                }
            }
            P = P->next;
        }
    }
}

void showAllSiswaWithKelas(ListKelas L) {
    adrKelas P = L.first;
    bool adaSiswa = false;
    cout << "=== DAFTAR SELURUH SISWA & KELASNYA ===" << endl;
    while (P != nullptr) {
        adrSiswa C = P->firstSiswa;
        while (C != nullptr) {
            adaSiswa = true;
            cout << "- NIS: " << C->info.nis
                 << " | Nama: " << C->info.nama
                 << " | Kelas: " << P->info.kodeKelas
                 << " (Tingkat " << P->info.tingkat << ")"
                 << " | Rata-rata: " << C->info.nilaiRataRata << endl;
            C = C->next;
        }
        P = P->next;
    }
    if (!adaSiswa) {
        cout << "Belum ada data siswa di seluruh kelas." << endl;
    }
}

// FUNGSIONALITAS KHUSUS 3: Memindahkan siswa ke kelas lain pada tingkat yang sama
void pindahKelasSiswa(ListKelas &L, string nis, string kodeKelasTujuan) {
    adrKelas kelasAsal = nullptr;
    adrSiswa siswa = findSiswaGlobal(L, nis, kelasAsal);
    adrKelas kelasTujuan = findKelas(L, kodeKelasTujuan);

    if (siswa == nullptr) {
        cout << "[Gagal] Siswa dengan NIS " << nis << " tidak ditemukan." << endl;
    } else if (kelasTujuan == nullptr) {
        cout << "[Gagal] Kelas tujuan " << kodeKelasTujuan << " tidak ditemukan." << endl;
    } else if (kelasAsal == kelasTujuan) {
        cout << "[Gagal] Siswa sudah terdaftar di kelas " << kodeKelasTujuan << "." << endl;
    } else if (kelasAsal->info.tingkat != kelasTujuan->info.tingkat) {
        cout << "[Gagal] Tingkat kelas berbeda! Asal tingkat " << kelasAsal->info.tingkat
             << ", sedangkan tujuan tingkat " << kelasTujuan->info.tingkat << "." << endl;
    } else if (countSiswaInKelas(kelasTujuan) >= kelasTujuan->info.kapasitas) {
        cout << "[Gagal] Kapasitas kelas tujuan (" << kelasTujuan->info.kodeKelas << ") sudah penuh." << endl;
    } else {
        adrSiswa dipindah = nullptr;
        deleteSiswa(kelasAsal, nis, dipindah);
        if (dipindah != nullptr) {
            insertLastSiswa(kelasTujuan, dipindah);
            cout << "[Berhasil] Siswa " << dipindah->info.nama << " (" << nis
                 << ") dipindahkan dari " << kelasAsal->info.kodeKelas
                 << " ke " << kelasTujuan->info.kodeKelas << "." << endl;
        }
    }
}

// FUNGSIONALITAS KHUSUS 4: Kelas dengan rata-rata nilai tertinggi & siswa di bawah KKM
void laporanKelasTertinggiDanKKM(ListKelas L, float kkm) {
    if (L.first == nullptr) {
        cout << "Data kelas kosong." << endl;
    } else {
        adrKelas P = L.first;
        adrKelas kelasTerbaik = nullptr;
        float maxRataKelas = -1.0f;

        cout << "=== SISWA DENGAN NILAI DI BAWAH KKM (" << kkm << ") ===" << endl;
        bool adaDibawahKKM = false;

        while (P != nullptr) {
            adrSiswa C = P->firstSiswa;
            float totalNilaiKelas = 0.0f;
            int jumlahSiswa = 0;

            while (C != nullptr) {
                totalNilaiKelas += C->info.nilaiRataRata;
                jumlahSiswa++;

                if (C->info.nilaiRataRata < kkm) {
                    adaDibawahKKM = true;
                    cout << "- [" << C->info.nis << "] " << C->info.nama
                         << " (Kelas " << P->info.kodeKelas << ") -> Nilai: "
                         << C->info.nilaiRataRata << endl;
                }
                C = C->next;
            }

            if (jumlahSiswa > 0) {
                float rataKelas = totalNilaiKelas / jumlahSiswa;
                if (rataKelas > maxRataKelas) {
                    maxRataKelas = rataKelas;
                    kelasTerbaik = P;
                }
            }
            P = P->next;
        }

        if (!adaDibawahKKM) {
            cout << "Tidak ada siswa yang nilainya di bawah KKM." << endl;
        }

        cout << "\n=== KELAS DENGAN RATA-RATA NILAI TERTINGGI ===" << endl;
        if (kelasTerbaik != nullptr) {
            cout << "Kode Kelas     : " << kelasTerbaik->info.kodeKelas << endl;
            cout << "Tingkat        : " << kelasTerbaik->info.tingkat << endl;
            cout << "Wali Kelas     : " << kelasTerbaik->info.waliKelas << endl;
            cout << "Rata-rata Kelas: " << maxRataKelas << endl;
        } else {
            cout << "Belum ada kelas yang memiliki siswa untuk dihitung rata-ratanya." << endl;
        }
    }
}

// Fungsionalitas Saran 3: Mencatat dan menampilkan rekap kehadiran per siswa
void catatKehadiranSiswa(ListKelas &L, string nis, int hadir, int izin, int alfa) {
    adrKelas kelasAsal = nullptr;
    adrSiswa S = findSiswaGlobal(L, nis, kelasAsal);
    if (S != nullptr) {
        S->info.hadir += hadir;
        S->info.izin += izin;
        S->info.alfa += alfa;
        cout << "Kehadiran " << S->info.nama << " berhasil diperbarui." << endl;
    } else {
        cout << "Siswa dengan NIS " << nis << " tidak ditemukan." << endl;
    }
}

void tampilRekapKehadiran(ListKelas L) {
    cout << "=== Rekap Kehadiran Siswa ===" << endl;
    adrKelas K = L.first;
    while (K != nullptr) {
        cout << "\nKelas: " << K->info.kodeKelas << " (Tingkat " << K->info.tingkat << ")" << endl;
        adrSiswa S = K->firstSiswa;
        if (S == nullptr) {
            cout << "  (Belum ada siswa)" << endl;
        }
        while (S != nullptr) {
            int total = S->info.hadir + S->info.izin + S->info.alfa;
            float persen = 0.0f;
            if (total > 0) {
                persen = (S->info.hadir * 100.0f) / total;
            }
            cout << "  - " << S->info.nama << " (" << S->info.nis << ")"
                 << " | Hadir: " << S->info.hadir
                 << ", Izin: " << S->info.izin
                 << ", Alfa: " << S->info.alfa
                 << " (" << persen << "%)" << endl;
            S = S->next;
        }
        K = K->next;
    }
}