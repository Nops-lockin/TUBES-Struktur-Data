#include <iostream>
#include <iomanip>
#include "MLL.h"


// === [1. PRE-REQUISITE] =====================================================================================================
void createNewList(listDokter &L) {
    L.first = nullptr;
    L.last = nullptr;
}

almDokter createElmDokter(string kode, string nama, string spesialis, int maxPasien) {
    almDokter p = new elmDokter;

    p->info.kode = kode;
    p->info.nama = nama;
    p->info.spesialis = spesialis;
    p->info.maxPasien = maxPasien;
    p->info.jumlahPasien = 0;

    p->next = nullptr;
    p->prev = nullptr;
    p->rootPasien = nullptr;

    return p;
}

almPasien createElmPasien(int kode, string nama, int umur, string diagnosa) {
    almPasien p = new elmPasien;

    p->info.kode = kode;
    p->info.nama = nama;
    p->info.umur = umur;
    p->info.diagnosa = diagnosa;

    p->left = nullptr;
    p->right = nullptr;

    return p;
}

bool isEmptyDokter(listDokter L) {
    return L.first == nullptr && L.last == nullptr;
}

bool isEmptyPasien(almDokter p) {
    return p->rootPasien == nullptr;
}

// === [2. DOKTER (DLL)] =====================================================================================================
void insertElmDokter(listDokter &L, almDokter p) {
    if (searchDokter(L, p->info.kode) != nullptr) {
        cout << "Kode Dokter Sudah Terdaftar!" << endl;
        delete p;
        return;
    }

    if (isEmptyDokter(L)) {
        L.first = p;
        L.last = p;
    } else {
        p->prev = L.last;
        L.last->next = p;
        L.last = p;
    }
}

almDokter searchDokter(listDokter L, string kodeDokter) {
    almDokter p, found;

    p = L.first;
    found = nullptr;
    while (p != nullptr && found == nullptr) {
        if (p->info.kode == kodeDokter) {
            found = p;
        }
        p = p->next;
    }

    return found;
}

void updateDokter(listDokter &L, string kodeDokter, string nama, string spesialis, int maxPasien) {
    almDokter p = searchDokter(L, kodeDokter);
    if (p == nullptr) {
        cout << "Data Dokter Tidak Ditemukan!" << endl;
        return;
    }

    if (maxPasien < 0 || maxPasien < p->info.jumlahPasien) {
        cout << "Kuota tidak valid! Jumlah pasien saat ini: " << p->info.jumlahPasien << endl;
        return;
    }

    p->info.nama = nama;
    p->info.spesialis = spesialis;
    p->info.maxPasien = maxPasien;
    cout << "Data Dokter Berhasil Diupdate!" << endl;
}

static void hapusSemuaBST(almPasien &root) {
    if (root != nullptr) {
        hapusSemuaBST(root->left);
        hapusSemuaBST(root->right);
        delete root;
        root = nullptr;
    }
}

void deleteElmDokter(listDokter &L, string kodeDokter) {
    almDokter p = searchDokter(L, kodeDokter);
    if (p == nullptr) {
        cout << "Data Dokter Tidak Ditemukan!" << endl;
        return;
    }

    hapusSemuaBST(p->rootPasien);

    if (p == L.first) {
        L.first = p->next;
    } else {
        p->prev->next = p->next;
    }

    if (p == L.last) {
        L.last = p->prev;
    } else {
        p->next->prev = p->prev;
    }

    delete p;
    cout << "Data Dokter Berhasil Dihapus!" << endl;
}

// === [3. PASIEN (BST)] =====================================================================================================
void insertBST(almPasien &root, almPasien q) {
    if (root == nullptr) {
        root = q;
    } else if (q->info.kode < root->info.kode) {
        insertBST(root->left, q);
    } else if (q->info.kode > root->info.kode) {
        insertBST(root->right, q);
    }
}

almPasien searchBST(int idDicari, almPasien root) {
    if (root == nullptr) {
        return nullptr;
    } else if (idDicari < root->info.kode) {
        return searchBST(idDicari, root->left);
    } else if (idDicari > root->info.kode) {
        return searchBST(idDicari, root->right);
    }

    return root;
}

static almPasien cariMinBST(almPasien root) {
    while (root->left != nullptr) {
        root = root->left;
    }
    return root;
}

bool deleteBST(almPasien &root, int idDicari) {
    if (root == nullptr) {
        return false;
    }

    if (idDicari < root->info.kode) {
        return deleteBST(root->left, idDicari);
    } else if (idDicari > root->info.kode) {
        return deleteBST(root->right, idDicari);
    }

    if (root->left == nullptr) {
        almPasien temp = root;
        root = root->right;
        delete temp;
    } else if (root->right == nullptr) {
        almPasien temp = root;
        root = root->left;
        delete temp;
    } else {
        almPasien succ = cariMinBST(root->right);
        root->info = succ->info;
        deleteBST(root->right, succ->info.kode);
    }
    return true;
}

void insertElmPasien(listDokter &L, string kodeDokter, almPasien q) {
    almDokter p = searchDokter(L, kodeDokter);

    if (p == nullptr) {
        cout << "Data Dokter Tidak Ditemukan!" << endl;
        delete q;
    } else if (searchBST(q->info.kode, p->rootPasien) != nullptr) {
        cout << "Pasien Sudah Terdaftar!" << endl;
        delete q;
    } else if (p->info.jumlahPasien >= p->info.maxPasien) {
        cout << "Kuota Dokter Penuh!" << endl;
        delete q;
    } else {
        insertBST(p->rootPasien, q);
        p->info.jumlahPasien++;
    }
}

almPasien searchPasien(listDokter L, string kodeDokter, int idDicari) {
    almDokter d = searchDokter(L, kodeDokter);
    if (d == nullptr) {
        return nullptr;
    }
    return searchBST(idDicari, d->rootPasien);
}

void updatePasien(listDokter &L, string kodeDokter, int idDicari, string nama, int umur, string diagnosa) {
    almDokter p = searchDokter(L, kodeDokter);
    if (p == nullptr) {
        cout << "Data Dokter Tidak Ditemukan!" << endl;
        return;
    }

    almPasien q = searchBST(idDicari, p->rootPasien);
    if (q == nullptr) {
        cout << "Data Pasien Tidak Ditemukan!" << endl;
        return;
    }

    if (umur < 0) {
        cout << "Umur tidak valid!" << endl;
        return;
    }

    q->info.nama = nama;
    q->info.umur = umur;
    q->info.diagnosa = diagnosa;
    cout << "Data Pasien Berhasil Diupdate!" << endl;
}

void deleteElmPasien(listDokter &L, string kodeDokter, int idDicari) {
    almDokter p = searchDokter(L, kodeDokter);

    if (p == nullptr) {
        cout << "Dokter tidak ditemukan" << endl;
    } else if (isEmptyPasien(p)) {
        cout << "Dokter " << kodeDokter << " belum punya pasien" << endl;
    } else if (deleteBST(p->rootPasien, idDicari)) {
        p->info.jumlahPasien--;
        cout << "Pasien " << idDicari << " berhasil dihapus" << endl;
    } else {
        cout << "Pasien " << idDicari << " tidak ditemukan" << endl;
    }
}

// === [4. PRINT] =====================================================================================================
static void printPasienInorder(almPasien root, int &no) {
    if (root != nullptr) {
        printPasienInorder(root->left, no);
        cout << "    " << left
             << setw(4)  << no++
             << setw(8)  << root->info.kode
             << setw(20) << root->info.nama
             << setw(7)  << root->info.umur
             << root->info.diagnosa << endl;
        printPasienInorder(root->right, no);
    }
}

void printInfo(listDokter L) {
    cout << "==============================================================" << endl;
    cout << "                  DAFTAR DOKTER DAN PASIEN                    " << endl;
    cout << "==============================================================" << endl;

    if (isEmptyDokter(L)) {
        cout << "  (Data dokter masih kosong)" << endl;
        cout << "==============================================================" << endl;
        return;
    }

    almDokter p = L.first;
    int noDokter = 1;

    while (p != nullptr) {
        cout << "[" << noDokter << "] Dokter    : " << p->info.nama
             << " (" << p->info.kode << ")" << endl;
        cout << "    Spesialis : " << p->info.spesialis << endl;
        cout << "    Pasien    : " << p->info.jumlahPasien << " / " << p->info.maxPasien << endl;

        if (isEmptyPasien(p)) {
            cout << "    (Belum ada pasien)" << endl;
        } else {
            cout << "    ----------------------------------------------------------" << endl;
            cout << "    " << left
                 << setw(4)  << "No"
                 << setw(8)  << "Kode"
                 << setw(20) << "Nama"
                 << setw(7)  << "Umur"
                 << "Diagnosa" << endl;
            cout << "    ----------------------------------------------------------" << endl;
            int noPasien = 1;
            printPasienInorder(p->rootPasien, noPasien);
            cout << "    ----------------------------------------------------------" << endl;
        }

        cout << endl;
        p = p->next;
        noDokter++;
    }

    cout << "==============================================================" << endl;
}
