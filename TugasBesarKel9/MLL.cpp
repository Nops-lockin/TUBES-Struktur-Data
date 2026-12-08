#include <iostream>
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

// === [3. PASIEN (BST)] =====================================================================================================
void insertElmPasien(listDokter &L, string kodeDokter, almPasien q) {
    almDokter p = searchDokter(L, kodeDokter);

    if (p == nullptr) {
        cout << "Dokter tidak ditemukan" << endl;
    } else if ( p != nullptr && p->info.jumlahPasien < p->info.maxPasien) {
        insertBST(p->rootPasien, q);
    }
}

void searchPasien(listDokter L, string kodeDokter, int idDicari) {
    almDokter d = searchDokter(L, kodeDokter);
    if (d != nullptr) {
        almPasien p = searchBST(idDicari, d->rootPasien);
    }
}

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

void deleteElmPasien(listDokter &L, string kodeDokter, int idDicari) {
    almDokter p = searchDokter(L, kodeDokter);

    if (p == nullptr) {
        cout << "Dokter tidak ditemukan" << endl;
    } else if (isEmptyPasien(p)) {
        cout << "Dokter " << kodeDokter << " belum punya pasien" << endl;
    } else if (searchBST(idDicari, p->rootPasien) == nullptr) {
        cout << "Pasien " << idDicari << " tidak ditemukan" << endl;
    } else {
        deleteBST(p->rootPasien, idDicari);
        p->info.jumlahPasien--;
        cout << "Pasien " << idDicari << " berhasil dihapus" << endl;
    }
}

void deleteBST(almPasien &root, int idDicari) {
    if (root == nullptr) {
        return;
    }

    if (idDicari < root->info.kode) {
        deleteBST(root->left, idDicari);
    } else if (idDicari > root->info.kode) {
        deleteBST(root->right, idDicari);
    }

    if (root->left == nullptr && root->right == nullptr) {
        delete root;
        root = nullptr;
    } else if (root->left == nullptr) {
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
}




// === [4. PRINT] =====================================================================================================

void printInfo(listDokter L) {

/*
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

    while (p != NULL) {
        // hitung jumlah pasien
        int jumlah = 0;
        almPasien q = p->rootPasien;
        while (q != NULL) {
            jumlah++;
            q = q->next;
        }

        cout << "[" << noDokter << "] Dokter    : " << p->info.nama
             << " (" << p->info.kode << ")" << endl;
        cout << "    Spesialis : " << p->info.spesialis << endl;
        cout << "    Pasien    : " << jumlah << " / " << p->info.maxPasien << endl;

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

            q = p->rootPasien;
            int noPasien = 1;
            while (q != NULL) {
                cout << "    " << left
                     << setw(4)  << noPasien
                     << setw(8)  << q->info.kode
                     << setw(20) << q->info.nama
                     << setw(7)  << q->info.umur
                     << q->info.diagnosa << endl;
                q = q->next;
                noPasien++;
            }
            cout << "    ----------------------------------------------------------" << endl;
        }

        cout << endl;
        p = p->next;
        noDokter++;
    }

    cout << "==============================================================" << endl;
    */
}

void printDokter(listDokter L) {
    cout << "[" << noDokter << "] Dokter    : " << p->info.nama<< " (" << p->info.kode << ")" << endl;
    cout << "    Spesialis : " << p->info.spesialis << endl;
    cout << "    Pasien    : " << jumlah << " / " << p->info.maxPasien << endl;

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

            q = p->rootPasien;
            int noPasien = 1;
            while (q != NULL) {
                cout << "    " << left
                     << setw(4)  << noPasien
                     << setw(8)  << q->info.kode
                     << setw(20) << q->info.nama
                     << setw(7)  << q->info.umur
                     << q->info.diagnosa << endl;
                q = q->next;
                noPasien++;
            }
}
