#include <iostream>
#include "menu.h"
#include "MLL.h"

void clear() {
    std::cout << "\033[2J\033[1;1H" << std::flush;
}

void next() {
    cout << endl << "Tekan Enter untuk melanjutkan.";
    cin.get();
}

string inpString() {
    string x;
    getline(cin >> ws, x);
    return x;
}

int inpInt() {
    int x;

    while (true) {
        if (cin >> x) {
            cin.ignore(1000, '\n');
            return x;
        }

        cout << "Input harus angka >:(\n";
        cin.clear();
        cin.ignore(1000, '\n');
        cout << endl;
        cout << "Silahkan ketik dalam angka: ";
    }
}

void mainmenu(listDokter &L) {
    while (true){
        clear();
        cout << "==============================Hospital Hospitil==============================" << endl;
        cout << "1. Lihat data" << endl;
        cout << "2. Tambah data" << endl;
        cout << "3. Hapus data" << endl;
        cout << "4. Update data" << endl;
        cout << "0. Keluar" << endl;

        cout << endl;

        cout << "Silahkan ketik dalam angka: ";
        int pil = inpInt();

        if (pil == 0) return;
        else if (pil == 1) menuview(L);
        else if (pil == 2) menuinsert(L);
        else if (pil == 3) menudelete(L);
        else if (pil == 4) menuupdate(L);
        else {
            cout << "Input tidak valid\n";
            next();
        }
    }
}

void menuview(listDokter &L) {
    clear();
    cout << "==============================Menu View==============================" << endl;
    cout << "1. Semua data" << endl;
    cout << "2. Data dokter" << endl;
    cout << "3. Data pasien" << endl;
    cout << "0. Kembali" << endl;

    cout << endl;

    while (true){
        cout << "Silahkan ketik dalam angka: ";
        int pil = inpInt();

        if (pil == 0) return;
        else if (pil == 1) viewall(L);
        else if (pil == 2) viewdokter(L);
        else if (pil == 3) viewpasien(L);
        else {
            cout << "Pilihan tidak valid\n\n";
            continue;
        }
        next();
        return;
    }
}


void viewall(listDokter L) {
    clear();
    printInfo(L);
}

void viewdokter(listDokter L) {
    clear();
    if (isEmptyDokter(L)) cout << "(Data dokter masih kosong)" << endl;
    for (almDokter p = L.first; p != NULL; p = p->next) {
        cout << p->info.kode << " | " << p->info.nama << " | " << p->info.spesialis
             << " | " << p->info.jumlahPasien << " / " << p->info.maxPasien << endl;
    }
}

void tampilPasien(almPasien root) {
    if (root == NULL) return;
    tampilPasien(root->left);
    cout << root->info.kode << " | " << root->info.nama << " | " << root->info.umur
         << " | " << root->info.diagnosa << endl;
    tampilPasien(root->right);
}

void viewpasien(listDokter L) {
    clear();
    cout << "Masukkan kode dokter: ";
    almDokter p = searchDokter(L, inpString());
    if (p == NULL) cout << "Data Dokter Tidak Ditemukan!" << endl;
    else if (isEmptyPasien(p)) cout << "(Belum ada pasien)" << endl;
    else tampilPasien(p->rootPasien);
}


void menuinsert(listDokter &L) {
    clear();
    cout << "==============================Menu Insert==============================" << endl;
    cout << "1. Data dokter" << endl;
    cout << "2. Data pasien" << endl;
    cout << "0. Kembali" << endl;

    cout << endl;

    while (true){
        cout << "Silahkan ketik dalam angka: ";
        int pil = inpInt();

        if (pil == 0) return;
        else if (pil == 1) { menuinsertDokter(L); return; }
        else if (pil == 2) { menuinsertPasien(L); return; }
        else cout << "Pilihan tidak valid\n\n";
    }
}

void menuinsertDokter(listDokter &L) {
    clear();
    cout << "==============================Menu Insert Dokter==============================" << endl;
    cout << "1. Tambah satu data" << endl;
    cout << "2. Tambah banyak data" << endl;
    cout << "0. Kembali" << endl;

    cout << endl;

    almDokter p;
    string kode;
    string nama;
    string spesialis;
    int maxPasien;

    while (true) {
        cout << "Silahkan ketik dalam angka: ";
        int pil = inpInt();
        if (pil == 0) return;
        else if (pil == 1) {
            cout << endl;
            cout << "Masukkan kode dokter: "; kode = inpString();
            cout << "Masukkan nama dokter: "; nama = inpString();
            cout << "Masukkan spesialis dokter: "; spesialis = inpString();
            cout << "Masukkan Kuota Penanganan Pasien: "; maxPasien = inpInt();
            if (searchDokter(L, kode) != NULL) {
                cout << "Kode Dokter Sudah Terdaftar!\n";
            } else {
                p = createElmDokter(kode, nama, spesialis, maxPasien);
                insertElmDokter(L, p);
                cout << "Data berhasil ditambahkan\n";
            }
            next();
            return;
        }
        else if (pil == 2) {
            int i;
            int berhasil = 0;

            cout << "Masukkan berapa data yang ingin ditambah: ";
            int n = inpInt();
            cout << endl << endl;

            for (i = 1; i <= n; i++) {
                cout << "Data ke-" << i << endl;
                cout << "Masukkan kode dokter: "; kode = inpString();
                cout << "Masukkan nama dokter: "; nama = inpString();
                cout << "Masukkan spesialis dokter: "; spesialis = inpString();
                cout << "Masukkan Kuota Penanganan Pasien: "; maxPasien = inpInt();
                if (searchDokter(L, kode) != NULL) {
                    cout << "Kode Dokter Sudah Terdaftar!\n";
                } else {
                    p = createElmDokter(kode, nama, spesialis, maxPasien);
                    insertElmDokter(L, p);
                    berhasil++;
                }
                cout << endl;
            }

            cout << berhasil << " dari " << n << " data berhasil ditambahkan\n";
            next();
            return;
        }
        else cout << "Pilihan tidak valid\n\n";
    }
}

void menuinsertPasien(listDokter &L) {
    clear();
    cout << "Masukkan kode dokter: ";
    string kodeDokter = inpString();
    almDokter d = searchDokter(L, kodeDokter);

    if (d == NULL) {
        cout << "Data Dokter Tidak Ditemukan!\n";
    } else if (d->info.jumlahPasien >= d->info.maxPasien) {
        cout << "Kuota Dokter Penuh!\n";
    } else {
        cout << "Masukkan kode pasien (angka): ";
        int kode = inpInt();
        if (searchBST(kode, d->rootPasien) != NULL) {
            cout << "Pasien Sudah Terdaftar!\n";
        } else {
            string nama, diagnosa;
            int umur;
            cout << "Masukkan nama pasien: "; nama = inpString();
            cout << "Masukkan umur pasien: "; umur = inpInt();
            cout << "Masukkan diagnosa: "; diagnosa = inpString();
            if (umur < 0) {
                cout << "Umur tidak valid!\n";
            } else {
                insertElmPasien(L, kodeDokter, createElmPasien(kode, nama, umur, diagnosa));
                cout << "Data berhasil ditambahkan\n";
            }
        }
    }
    next();
}

void menudelete(listDokter &L) {
    clear();
    cout << "==============================Menu Delete==============================" << endl;
    cout << "1. Hapus dokter" << endl;
    cout << "2. Hapus pasien" << endl;
    cout << "3. Hapus semua data" << endl;
    cout << "0. Kembali" << endl;

    cout << endl;

    while (true) {
        cout << "Silahkan ketik dalam angka: ";
        int pil = inpInt();

        if (pil == 0) return;
        else if (pil == 1) {
            cout << "Masukkan kode dokter: ";
            deleteElmDokter(L, inpString());
        }
        else if (pil == 2) {
            cout << "Masukkan kode dokter: ";
            string kodeDokter = inpString();
            almDokter d = searchDokter(L, kodeDokter);
            if (d == NULL) cout << "Data Dokter Tidak Ditemukan!\n";
            else if (isEmptyPasien(d)) cout << "(Belum ada pasien)\n";
            else {
                cout << "Masukkan kode pasien (angka): ";
                deleteElmPasien(L, kodeDokter, inpInt());
            }
        }
        else if (pil == 3) {
            cout << "Yakin hapus semua data? (y/n): ";
            string jawab = inpString();
            if (jawab == "y" || jawab == "Y") {
                while (!isEmptyDokter(L)) deleteElmDokter(L, L.first->info.kode);
                cout << "Semua data sudah kosong\n";
            } else {
                cout << "Dibatalkan\n";
            }
        }
        else {
            cout << "Pilihan tidak valid\n\n";
            continue;
        }
        next();
        return;
    }
}

void menuupdate(listDokter &L) {
    clear();
    cout << "==============================Menu Update==============================" << endl;
    cout << "1. Update dokter" << endl;
    cout << "2. Update pasien" << endl;
    cout << "0. Kembali" << endl;

    cout << endl;

    while (true) {
        cout << "Silahkan ketik dalam angka: ";
        int pil = inpInt();

        if (pil == 0) return;
        else if (pil == 1) {
            cout << "Masukkan kode dokter: ";
            string kodeDokter = inpString();
            if (searchDokter(L, kodeDokter) == NULL) cout << "Data Dokter Tidak Ditemukan!\n";
            else {
                string nama, spesialis;
                cout << "Masukkan nama baru: "; nama = inpString();
                cout << "Masukkan spesialis baru: "; spesialis = inpString();
                cout << "Masukkan kuota baru: ";
                updateDokter(L, kodeDokter, nama, spesialis, inpInt());
            }
        }
        else if (pil == 2) {
            cout << "Masukkan kode dokter: ";
            string kodeDokter = inpString();
            almDokter d = searchDokter(L, kodeDokter);
            if (d == NULL) cout << "Data Dokter Tidak Ditemukan!\n";
            else {
                cout << "Masukkan kode pasien (angka): ";
                int kode = inpInt();
                if (searchBST(kode, d->rootPasien) == NULL) cout << "Data Pasien Tidak Ditemukan!\n";
                else {
                    string nama, diagnosa;
                    int umur;
                    cout << "Masukkan nama baru: "; nama = inpString();
                    cout << "Masukkan umur baru: "; umur = inpInt();
                    cout << "Masukkan diagnosa baru: "; diagnosa = inpString();
                    updatePasien(L, kodeDokter, kode, nama, umur, diagnosa);
                }
            }
        }
        else {
            cout << "Pilihan tidak valid\n\n";
            continue;
        }
        next();
        return;
    }
}
