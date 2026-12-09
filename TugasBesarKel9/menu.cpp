#include <iostream>
#include "menu.h"
#include "MLL.h"

void clear() {
    std::cout << "\033[2J\033[1;1H" << std::flush;
}

void next() {
    cout << endl << "Tekan Enter untuk melanjutkan.";
    cin.get();
    cin.get();
}

string inpString() {
    string x;
    cin >> x;
    return x;
}

int inpInt() {
    int x;
    string junk;

    while (true) {
        if (cin >> x) return x;

        cout << "Input harus angka >:(\n";
        cin.clear();
        cin >> junk;
        cout << endl;
        cout << "Silahkan ketik dalam angka: ";
    }
}

void mainmenu(listDokter L) {
    clear();
    cout << "==============================Hospital Hospitil==============================" << endl;
    cout << "1. Lihat data" << endl;
    cout << "2. Tambah data" << endl;
    cout << "3. Hapus data" << endl;
    cout << "4. Update data" << endl;
    cout << "=============================================================================" << endl;
    cout << endl;

    while (true){
        cout << "Silahkan ketik dalam angka: ";
        int pil = inpInt();

        if (pil == 1) menuview(L);
        else if (pil == 2) menuinsert(L);
        else if (pil == 3) menudelete(L);
        else if (pil == 4) menuupdate(L);
        else cout << "Input tidak valid\n\n";
    }
}

void menuview(listDokter L) {
    clear();
    cout << "==============================Menu View==============================" << endl;
    cout << "1. Semua data" << endl;
    cout << "2. Data dokter" << endl;
    cout << "3. Data pasien" << endl;
    cout << "0. Main menu" << endl;
    cout << "==============================Menu View==============================" << endl;

    cout << endl;

    while (true){
        cout << "Silahkan ketik dalam angka: ";
        int pil = inpInt();

        if (pil == 1)  {
                clear();
                printInfo(L);
                next();
                mainmenu(L);
        }
        else if (pil == 2) {

        }
        else if (pil == 3) {

        }
        else cout << "Pilihan tidak valid\n\n";
    }
}



void menuinsert(listDokter L) {
    clear();
    cout << "==============================Menu Insert==============================" << endl;
    cout << "1. Data dokter" << endl;
    cout << "2. Data pasien" << endl;
    cout << "0. Main menu" << endl;
    cout << "==============================Menu Insert==============================" << endl;

    cout << endl;

    while (true){
        cout << "Silahkan ketik dalam angka: ";
        int pil = inpInt();

        if (pil == 1) menuinsertDokter(L);
        else if (pil == 2) menuinsertPasien(L);
        else if (pil == 0) mainmenu(L);
        else cout << "Pilihan tidak valid\n\n";
    }
}

void menuinsertDokter(listDokter &L) {
    clear();
    cout << "============================Menu Insert Dokter============================" << endl;
    cout << "1. Tambah satu data" << endl;
    cout << "2. Tambah banyak data" << endl;
    cout << "0. Main menu" << endl;
     cout << "============================Menu Insert Dokter============================" << endl;

    cout << endl;

    almDokter p;
    string kode;
    string nama;
    string spesialis;
    int maxPasien;

    while (true) {
        cout << "Silahkan ketik dalam angka: ";
        int pil = inpInt();
        if (pil == 1) {
            clear();
            cout << "Masukkan kode dokter: "; kode = inpString();
            cout << "Masukkan nama dokter: "; nama = inpString();
            cout << "Masukkan spesialis dokter: "; spesialis = inpString();
            cout << "Masukkan Kuota Penanganan Pasien: "; maxPasien = inpInt();
            p = createElmDokter(kode, nama, spesialis, maxPasien);
            insertElmDokter(L, p);

            cout << "\nData berhasil ditambahkan\n";
            next();
            mainmenu(L);
        } else if (pil == 2) {
            int i;
            clear();
            cout << "Masukkan berapa data yang ingin ditambah: ";
            int n = inpInt();
            cout << endl << endl;

            for (i = 1; i <= n; i++) {
                cout << "Data ke-" << i << endl;
                cout << "Masukkan kode dokter: "; kode = inpString();
                cout << "Masukkan nama dokter: "; nama = inpString();
                cout << "Masukkan spesialis dokter: "; spesialis = inpString();
                cout << "Masukkan kuota penanganan pasien: "; maxPasien = inpInt();
                p = createElmDokter(kode, nama, spesialis, maxPasien);
                insertElmDokter(L, p);
                cout << endl;
            }

            cout << "Semua data berhasil ditambahkan\n";
            next();
            mainmenu(L);
        } else if (pil == 0) {
            mainmenu(L);
        } else cout << "Pilihan tidak valid\n\n";
    }
}

void menuinsertPasien(listDokter &L) {
    clear();
    cout << "============================Menu Insert Pasien============================" << endl;
    cout << "1. Tambah satu data" << endl;
    cout << "2. Tambah banyak data" << endl;
    cout << "0. Main menu" << endl;
     cout << "============================Menu Insert Pasien============================" << endl;

    cout << endl;

    almPasien p;
    int kode;
    string nama;
    int umur;
    string diagnosa;

    string dokter;

    while (true) {
        cout << "Silahkan ketik dalam angka: ";
        int pil = inpInt();

        if (pil == 1) {
            clear();
            cout << "Masukkan NIK pasien          : "; kode = inpInt();
            cout << "Masukkan nama pasien       : "; nama = inpString();
            cout << "Masukkan umur pasien       : "; umur = inpInt();
            cout << "Masukkan diagnosa pasien : "; diagnosa = inpString();
            p = createElmPasien(kode, nama, umur, diagnosa);

            cout << "\nMasukkan ID dokter yang menangani   : "; dokter = inpString();
            insertElmPasien(L, dokter, p);

            cout << "\nData berhasil ditambahkan\n";
            next();
            mainmenu(L);
        } else if (pil == 2) {
            int i;
            clear();
            cout << "Masukkan berapa data yang ingin ditambah: ";
            int n = inpInt();
            cout << endl << endl;

            for (i = 1; i <= n; i++) {
                cout << "Data ke-" << i << endl;
                cout << "Masukkan NIK pasien          : "; kode = inpInt();
                cout << "Masukkan nama pasien       : "; nama = inpString();
                cout << "Masukkan umur pasien       : "; umur = inpInt();
                cout << "Masukkan diagnosa pasien : "; diagnosa = inpString();
                p = createElmPasien(kode, nama, umur, diagnosa);

                cout << "\nMasukkan ID dokter yang menangani   : "; dokter = inpString();
                insertElmPasien(L, dokter, p);
                cout << endl;
            }

            cout << "Semua data berhasil ditambahkan\n";
            next();
            mainmenu(L);
        } else if (pil == 0) {
            mainmenu(L);
        } else cout << "Pilihan tidak valid\n\n";
    }
}

void menudelete(listDokter &L) {
    clear();
    cout << "==============================Menu Delete==============================" << endl;
    cout << "1. Hapus dokter" << endl;
    cout << "2. Hapus pasian" << endl;
    cout << "3. Hapus semua data" << endl;
    cout << "0. Main menu" << endl;
    cout << "==============================Menu Delete==============================" << endl;

    cout << endl;

    string x;
    int x2;
    almDokter p;
    almPasien q;
    string confirm;

    while(true) {
        cout << "Silahkan ketik dalam angka: ";
        int pil = inpInt();

        if (pil == 1) {
            clear();
            cout << "Masukkan ID dokter yang ingin dihapus: "; x = inpString();
            p = searchDokter(L, x);

            if (p != nullptr) {
                cout << "\nData dokter ditemukan!" << endl << endl;
                printDokter(p);
                cout << "\nApakah anda yakin ingin menghapus data ini? (Y/N) : "; confirm = inpString();
                if (confirm == "Y") {
                    deleteDokter(L, p);
                    cout << "Data berhasil dihapus!" << endl;
                    next();
                    menudelete(L);
                } else {
                    menudelete(L);
                }
            } else {
                cout << "Data dokter tidak ditemukan";
                next();
                menudelete(L);
            }
        }
        else if (pil == 2) {
            clear();
            cout << "Masukkan ID dokter: "; x = inpString();
            p = searchDokter(L, x);

            if (p != nullptr) {
                cout << "\nData dokter ditemukan!" << endl << endl;
                printDokter(p);
                cout << "\nMasukkan kode pasien yang ingin dihapus: "; x2 = inpInt();

                cout << "\nApakah anda yakin ingin menghapus data ini? (Y/N) : "; confirm = inpString();
                if (confirm == "Y") {
                    cout << endl;
                    deleteElmPasien(L, x, x2);
                    cout << "Data berhasil dihapus!" << endl;
                    next();
                    menudelete(L);
                } else {
                    menudelete(L);
                }
            } else {
                cout << "Data dokter tidak ditemukan";
                next();
                menudelete(L);
            }
        }
        else if (pil == 3) {
            printInfo(L);
            cout << "\nApakah anda yakin ingin menghapus semua data? (Y/N) : "; confirm = inpString();

            if (confirm == "Y") {
                p = L.first;

                while (p != nullptr) {
                    deleteDokter(L, p);
                    p = p->next;
                }

                cout << "Semua data berhasil dihapus!" << endl;
                next();
                menudelete(L);
            }
        }
        else if (pil == 0) {
            mainmenu(L);
        }
        else cout << "Pilihan tidak valid\n\n";
    }
    next();
    mainmenu(L);
}

void menuupdate(listDokter &L) {
    clear();
    cout << "==============================Menu Update==============================" << endl;
    cout << "1. Update dokter" << endl;
    cout << "2. Update pasian" << endl;
    cout << "0. Main menu" << endl;

    cout << endl;

    while(true) {
        cout << "Silahkan ketik dalam angka: ";
        int pil = inpInt();

        if (pil == 1) {

        }
        else if (pil == 2) {

        }
        else if (pil == 0) {
            mainmenu(L);
        }
    }
}
