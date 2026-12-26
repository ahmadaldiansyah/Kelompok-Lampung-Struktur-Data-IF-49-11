#include "../Header/BST.h"

// ==================== PRIMITIF DASAR BST ====================

void createTree(adrBST &root) {
    root = nullptr;
}

adrBST alokasiBST(InfoBST data) {
    adrBST P = new ElmBST;
    P->info = data;
    P->left = nullptr;
    P->right = nullptr;
    return P;
}

void insertBST(adrBST &root, adrBST P) {
    if (P != nullptr) {
        if (root == nullptr) {
            root = P;
        } else if (P->info.nilaiRataRata < root->info.nilaiRataRata) {
            insertBST(root->left, P);
        } else {
            // Aturan key kembar: nilaiRataRata >= node saat ini masuk subtree kanan
            insertBST(root->right, P);
        }
    }
}

adrBST searchBST(adrBST root, float nilaiRataRata) {
    if (root == nullptr) {
        return nullptr;
    } else if (nilaiRataRata == root->info.nilaiRataRata) {
        return root;
    } else if (nilaiRataRata < root->info.nilaiRataRata) {
        return searchBST(root->left, nilaiRataRata);
    } else {
        return searchBST(root->right, nilaiRataRata);
    }
}

void searchAllBST(adrBST root, float targetNilai, int &jumlahKetemu) {
    if (root != nullptr) {
        float toleransi = 0.01f;

        if (targetNilai - toleransi < root->info.nilaiRataRata) {
            searchAllBST(root->left, targetNilai, jumlahKetemu);
        }

        float selisih = root->info.nilaiRataRata - targetNilai;
        if (selisih < 0.0f) {
            selisih = -selisih;
        }
        if (selisih <= toleransi) {
            jumlahKetemu++;
            cout << jumlahKetemu << ". " << root->info.nama
                 << " (NIS: " << root->info.nis << ")"
                 << " | Kelas: " << root->info.kodeKelas
                 << " | Rata-rata: " << root->info.nilaiRataRata
                 << " [" << konversiPredikat(root->info.nilaiRataRata) << "]" << endl;
        }

        if (targetNilai + toleransi >= root->info.nilaiRataRata) {
            searchAllBST(root->right, targetNilai, jumlahKetemu);
        }
    }
}

void deleteBST(adrBST &root, float nilaiRataRata, string nis) {
    if (root == nullptr) {
        return;
    }

    if (nilaiRataRata < root->info.nilaiRataRata) {
        deleteBST(root->left, nilaiRataRata, nis);
    } else if (nilaiRataRata > root->info.nilaiRataRata) {
        deleteBST(root->right, nilaiRataRata, nis);
    } else {
        // Key nilaiRataRata sama, cek apakah NIS juga cocok (untuk menangani key kembar)
        if (root->info.nis != nis) {
            deleteBST(root->right, nilaiRataRata, nis);
        } else {
            // Node ditemukan
            if (root->left == nullptr && root->right == nullptr) {
                // Kasus 1: Daun (tidak punya anak)
                adrBST hapus = root;
                root = nullptr;
                delete hapus;
            } else if (root->left == nullptr) {
                // Kasus 2a: Hanya punya anak kanan
                adrBST hapus = root;
                root = root->right;
                delete hapus;
            } else if (root->right == nullptr) {
                // Kasus 2b: Hanya punya anak kiri
                adrBST hapus = root;
                root = root->left;
                delete hapus;
            } else {
                // Kasus 3: Punya dua anak (ambil nilai terkecil dari subtree kanan)
                adrBST successor = root->right;
                while (successor->left != nullptr) {
                    successor = successor->left;
                }
                root->info = successor->info;
                deleteBST(root->right, successor->info.nilaiRataRata, successor->info.nis);
            }
        }
    }
}

void inOrder(adrBST root) {
    if (root != nullptr) {
        inOrder(root->left);
        cout << "- " << root->info.nama << " (NIS: " << root->info.nis
             << " | Kelas: " << root->info.kodeKelas
             << ") -> Rata-rata: " << root->info.nilaiRataRata
             << " [" << konversiPredikat(root->info.nilaiRataRata) << "]" << endl;
        inOrder(root->right);
    }
}

void preOrder(adrBST root) {
    if (root != nullptr) {
        cout << "- " << root->info.nama << " (NIS: " << root->info.nis
             << " | Kelas: " << root->info.kodeKelas
             << ") -> Rata-rata: " << root->info.nilaiRataRata << endl;
        preOrder(root->left);
        preOrder(root->right);
    }
}

void postOrder(adrBST root) {
    if (root != nullptr) {
        postOrder(root->left);
        postOrder(root->right);
        cout << "- " << root->info.nama << " (NIS: " << root->info.nis
             << " | Kelas: " << root->info.kodeKelas
             << ") -> Rata-rata: " << root->info.nilaiRataRata << endl;
    }
}

float minNilai(adrBST root) {
    if (root == nullptr) {
        return 0.0f;
    }
    adrBST curr = root;
    while (curr->left != nullptr) {
        curr = curr->left;
    }
    return curr->info.nilaiRataRata;
}

float maxNilai(adrBST root) {
    if (root == nullptr) {
        return 0.0f;
    }
    adrBST curr = root;
    while (curr->right != nullptr) {
        curr = curr->right;
    }
    return curr->info.nilaiRataRata;
}

int heightTree(adrBST root) {
    if (root == nullptr) {
        return 0;
    }
    int tinggiKiri = heightTree(root->left);
    int tinggiKanan = heightTree(root->right);
    if (tinggiKiri > tinggiKanan) {
        return tinggiKiri + 1;
    } else {
        return tinggiKanan + 1;
    }
}

int countNode(adrBST root) {
    if (root == nullptr) {
        return 0;
    }
    return 1 + countNode(root->left) + countNode(root->right);
}

// ==================== HELPER SINKRONISASI MLL - BST ====================

void updateKelasDiBST(adrBST root, string nis, string kodeKelasBaru) {
    if (root != nullptr) {
        if (root->info.nis == nis) {
            root->info.kodeKelas = kodeKelasBaru;
        }
        updateKelasDiBST(root->left, nis, kodeKelasBaru);
        updateKelasDiBST(root->right, nis, kodeKelasBaru);
    }
}

// ==================== FUNGSIONALITAS KHUSUS BST (NO. 1 & 2) ====================

void inputNilaiSiswa(ListKelas &L, adrBST &root, string nis, float tugas, float uts, float uas) {
    adrKelas kelasAsal = nullptr;
    adrSiswa S = findSiswaGlobal(L, nis, kelasAsal);

    if (S != nullptr && kelasAsal != nullptr) {
        // 1. Simpan rata-rata lama untuk menghapus node lama di BST
        float rataLama = S->info.nilaiRataRata;

        // 2. Perbarui nilai dan hitung rata-rata baru pada node siswa di MLL
        S->info.nilaiTugas = tugas;
        S->info.nilaiUTS = uts;
        S->info.nilaiUAS = uas;
        S->info.nilaiRataRata = (tugas + uts + uas) / 3.0f;

        // 3. Hapus node lama di BST (jika sudah ada) dan masukkan kembali dengan key baru
        deleteBST(root, rataLama, nis);

        InfoBST dataBaru;
        dataBaru.nis = S->info.nis;
        dataBaru.nama = S->info.nama;
        dataBaru.kodeKelas = kelasAsal->info.kodeKelas;
        dataBaru.nilaiRataRata = S->info.nilaiRataRata;

        adrBST nodeBaru = alokasiBST(dataBaru);
        insertBST(root, nodeBaru);

        cout << "Nilai " << S->info.nama << " berhasil diperbarui (Rata-rata: "
             << S->info.nilaiRataRata << ", Predikat: "
             << konversiPredikat(S->info.nilaiRataRata) << ")." << endl;
    } else {
        cout << "Siswa dengan NIS " << nis << " tidak ditemukan di kelas mana pun." << endl;
    }
}

void reverseInOrder10(adrBST root, int &counter) {
    if (root != nullptr && counter < 10) {
        // Kunjungi subtree kanan dulu (nilai paling tinggi)
        reverseInOrder10(root->right, counter);

        if (counter < 10) {
            counter++;
            cout << counter << ". " << root->info.nama
                 << " (NIS: " << root->info.nis << ")"
                 << " | Kelas: " << root->info.kodeKelas
                 << " | Rata-rata: " << root->info.nilaiRataRata
                 << " [" << konversiPredikat(root->info.nilaiRataRata) << "]" << endl;
        }

        // Lanjutkan ke subtree kiri
        reverseInOrder10(root->left, counter);
    }
}

void tampilPeringkat10Besar(adrBST root) {
    cout << "=== Peringkat 10 Besar Seluruh Sekolah ===" << endl;
    if (root == nullptr) {
        cout << "Belum ada data peringkat siswa di BST." << endl;
    } else {
        int counter = 0;
        reverseInOrder10(root, counter);
    }
}

// ==================== FUNGSIONALITAS SARAN ====================

char konversiPredikat(float nilaiRataRata) {
    if (nilaiRataRata >= 85.0f) {
        return 'A';
    } else if (nilaiRataRata >= 75.0f) {
        return 'B';
    } else if (nilaiRataRata >= 65.0f) {
        return 'C';
    } else if (nilaiRataRata >= 50.0f) {
        return 'D';
    } else {
        return 'E';
    }
}

void kenaikanKelasMassal(ListKelas &L, adrBST &root, string kodeAsal, string kodeTujuan, float kkm) {
    adrKelas asal = findKelas(L, kodeAsal);
    adrKelas tujuan = findKelas(L, kodeTujuan);

    if (asal == nullptr || tujuan == nullptr) {
        cout << "Gagal: Kelas asal atau kelas tujuan tidak ditemukan." << endl;
    } else if (tujuan->info.tingkat != asal->info.tingkat + 1) {
        cout << "Gagal: Tingkat kelas tujuan harus 1 tingkat di atas kelas asal." << endl;
    } else {
        int jumlahNaik = 0;
        int jumlahTertahan = 0;
        adrSiswa curr = asal->firstSiswa;

        while (curr != nullptr) {
            adrSiswa nextSiswa = curr->next;
            if (curr->info.nilaiRataRata >= kkm && countSiswaInKelas(tujuan) < tujuan->info.kapasitas) {
                adrSiswa lepas = nullptr;
                string nisSiswa = curr->info.nis;
                deleteSiswa(asal, nisSiswa, lepas);
                if (lepas != nullptr) {
                    insertLastSiswa(tujuan, lepas);
                    updateKelasDiBST(root, nisSiswa, kodeTujuan);
                    jumlahNaik++;
                }
            } else {
                jumlahTertahan++;
            }
            curr = nextSiswa;
        }

        cout << "Kenaikan kelas selesai: " << jumlahNaik << " siswa naik ke "
             << kodeTujuan << ", " << jumlahTertahan << " siswa bertahan di "
             << kodeAsal << "." << endl;
    }
}