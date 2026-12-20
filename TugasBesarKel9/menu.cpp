#include <iostream>
#include <iomanip>
#include <string>
#include "menu.h"
#include "MLL.h"

// === [1. KONSTANTA UI] =======================================================================================================
const int BOX_WIDTH = 72;

// === [2. HELPER TAMPILAN] ====================================================================================================
static string repeatStr(string s, int count) {
    string out = "";
    for (int i = 0; i < count; i++) {
        out = out + s;
    }
    return out;
}

static string fitText(string text, int width) {
    if (width <= 0) {
        return "";
    }
    if ((int)text.size() <= width) {
        return text;
    }
    if (width <= 3) {
        return text.substr(0, width);
    }
    return text.substr(0, width - 3) + "...";
}

static string centerText(string text, int width) {
    int len = (int)text.size();
    if (len >= width) {
        return fitText(text, width);
    }
    int leftPad = (width - len) / 2;
    int rightPad = width - len - leftPad;
    return string(leftPad, ' ') + text + string(rightPad, ' ');
}

static void printLine(string leftCh, string fillCh, string rightCh, int width) {
    cout << leftCh << repeatStr(fillCh, width) << rightCh << endl;
}

static void printMenuBorder(int w1, int w2, int w3, char fill) {
    cout << "+"
         << string(w1 + 2, fill) << "+"
         << string(w2 + 2, fill) << "+"
         << string(w3 + 2, fill) << "+"
         << endl;
}

static void printMenuHeader(int w1, int w2, int w3) {
    printMenuBorder(w1, w2, w3, '=');
    cout << "|"
         << " " << left << setw(w1) << "No" << " "
         << "|"
         << " " << left << setw(w2) << "Menu" << " "
         << "|"
         << " " << left << setw(w3) << "Keterangan" << " "
         << "|" << endl;
    printMenuBorder(w1, w2, w3, '-');
}

static void printMenuRow(string no, string menu, string ket, int w1, int w2, int w3) {
    cout << "|"
         << " " << left << setw(w1) << fitText(no, w1) << " "
         << "|"
         << " " << left << setw(w2) << fitText(menu, w2) << " "
         << "|"
         << " " << left << setw(w3) << fitText(ket, w3) << " "
         << "|" << endl;
}

static void printBanner() {
    cout << " _  _  ___  ___ ___ ___ _____ _   _     _  _  ___  ___ ___ ___ _____ ___ _" << endl;
    cout << "| || |/ _ \\/ __| _ \\_ _|_   _/_\\ | |   | || |/ _ \\/ __| _ \\_ _|_   _|_ _| |" << endl;
    cout << "| __ | (_) \\__ \\  _/| |  | |/ _ \\| |__ | __ | (_) \\__ \\  _/| |  | |  | || |__" << endl;
    cout << "|_||_|\\___/|___/_| |___| |_/_/ \\_\\____||_||_|\\___/|___/_| |___| |_| |___|____|" << endl;
    cout << "+" << string(76, '=') << "+" << endl;
    cout << "|" << centerText("SISTEM MANAJEMEN DATA DOKTER & PASIEN", 76) << "|" << endl;
    cout << "|" << centerText("Multi Linked List (Dokter)  *  Binary Search Tree (Pasien)", 76) << "|" << endl;
    cout << "+" << string(76, '=') << "+" << endl;
}

static void printHeader(string title, string subtitle) {
    clear();
    cout << "+" << string(BOX_WIDTH, '=') << "+" << endl;
    cout << "|  " << left << setw(BOX_WIDTH - 2) << ("HOSPITAL HOSPITIL  //  " + title) << "|" << endl;
    if (subtitle != "") {
        cout << "|  " << left << setw(BOX_WIDTH - 2) << fitText(subtitle, BOX_WIDTH - 2) << "|" << endl;
    }
    cout << "+" << string(BOX_WIDTH, '=') << "+" << endl;
    cout << endl;
}

static void printStatusOK(string msg) {
    cout << "[OK] " << msg << endl;
}

static void printStatusWarn(string msg) {
    cout << "[!] " << msg << endl;
}

static void printStatusErr(string msg) {
    cout << "[X] " << msg << endl;
}

static void printPrompt(string label) {
    cout << "  > " << label << ": ";
}

static int countDokter(listDokter L) {
    int n = 0;
    almDokter p = L.first;
    while (p != nullptr) {
        n++;
        p = p->next;
    }
    return n;
}

static int countPasienTotal(listDokter L) {
    int total = 0;
    almDokter p = L.first;
    while (p != nullptr) {
        total += p->info.jumlahPasien;
        p = p->next;
    }
    return total;
}

static string formatKuota(int current, int maxVal) {
    return to_string(current) + " / " + to_string(maxVal);
}

static void printPasienBorder(char fill) {
    cout << "+"
         << string(6, fill) << "+"
         << string(10, fill) << "+"
         << string(24, fill) << "+"
         << string(10, fill) << "+"
         << string(24, fill) << "+"
         << endl;
}

static void printPasienInorder(almPasien root, int &no) {
    if (root == nullptr) {
        return;
    }
    printPasienInorder(root->left, no);
    cout << "|"
         << " " << left << setw(4) << no++ << " "
         << "|"
         << " " << left << setw(8) << root->info.kode << " "
         << "|"
         << " " << left << setw(22) << fitText(root->info.nama, 22) << " "
         << "|"
         << " " << left << setw(8) << fitText(to_string(root->info.umur) + " thn", 8) << " "
         << "|"
         << " " << left << setw(22) << fitText(root->info.diagnosa, 22) << " "
         << "|" << endl;
    printPasienInorder(root->right, no);
}

static void printDokterBorder(char fill) {
    cout << "+"
         << string(6, fill) << "+"
         << string(12, fill) << "+"
         << string(24, fill) << "+"
         << string(20, fill) << "+"
         << string(11, fill) << "+"
         << string(12, fill) << "+"
         << endl;
}

static void printDokterCard(almDokter p, int index) {
    string title = (index > 0)
        ? ("[" + to_string(index) + "] " + p->info.nama + " (" + p->info.kode + ")")
        : (p->info.nama + " (" + p->info.kode + ")");
    string status = (p->info.jumlahPasien >= p->info.maxPasien) ? "PENUH" : "TERSEDIA";

    int inner = 78;
    cout << "+" << string(inner, '=') << "+" << endl;
    cout << "| "
         << left << setw(48) << fitText(title, 48)
         << " Kuota: " << left << setw(9) << formatKuota(p->info.jumlahPasien, p->info.maxPasien)
         << " " << right << setw(10) << ("[" + status + "]")
         << " |" << endl;
    cout << "| Spesialis : "
         << left << setw(inner - 13) << fitText(p->info.spesialis, inner - 13)
         << "|" << endl;
    cout << "+" << string(inner, '-') << "+" << endl;
}

void tampilPasien(almPasien root) {
    printPasienBorder('-');
    cout << "|"
         << " " << left << setw(4) << "No" << " "
         << "|"
         << " " << left << setw(8) << "Kode" << " "
         << "|"
         << " " << left << setw(22) << "Nama Pasien" << " "
         << "|"
         << " " << left << setw(8) << "Umur" << " "
         << "|"
         << " " << left << setw(22) << "Diagnosa" << " "
         << "|" << endl;
    printPasienBorder('-');

    if (root == nullptr) {
        cout << "|" << centerText("(Belum ada pasien yang terdaftar)", 78) << "|" << endl;
    } else {
        int no = 1;
        printPasienInorder(root, no);
    }
    printPasienBorder('-');
}

// === [3. UTILITAS DASAR] =====================================================================================================
void clear() {
    std::cout << "\033[2J\033[1;1H" << std::flush;
}

void next() {
    cout << endl << "Tekan Enter untuk melanjutkan...";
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

        printStatusErr("Input harus berupa angka!");
        cin.clear();
        cin.ignore(1000, '\n');
        cout << endl;
        printPrompt("Silahkan ketik dalam angka");
    }
}

// === [4. MENU UTAMA] =========================================================================================================
void mainmenu(listDokter &L) {
    while (true) {
        clear();
        printBanner();

        string stats = "Total Dokter: " + to_string(countDokter(L))
                     + "    |    Total Pasien: " + to_string(countPasienTotal(L));
        cout << "|" << centerText(stats, 76) << "|" << endl;
        cout << "+" << string(76, '-') << "+" << endl;
        cout << endl;

        printMenuHeader(4, 18, 43);
        printMenuRow("1", "Lihat Data",  "Lihat semua data, dokter, atau pasien", 4, 18, 43);
        printMenuRow("2", "Tambah Data", "Registrasi dokter baru atau pasien baru", 4, 18, 43);
        printMenuRow("3", "Hapus Data",  "Hapus dokter, pasien, atau semua data", 4, 18, 43);
        printMenuRow("4", "Update Data", "Perbarui informasi dokter atau data pasien", 4, 18, 43);
        printMenuRow("0", "Keluar",      "Tutup aplikasi Hospital Hospitil", 4, 18, 43);
        printMenuBorder(4, 18, 43, '=');
        cout << endl;

        printPrompt("Pilih menu [0-4]");
        int pil = inpInt();

        if (pil == 0) {
            cout << endl;
            printStatusOK("Terima kasih telah menggunakan Hospital Hospitil!");
            return;
        } else if (pil == 1) {
            menuview(L);
        } else if (pil == 2) {
            menuinsert(L);
        } else if (pil == 3) {
            menudelete(L);
        } else if (pil == 4) {
            menuupdate(L);
        } else {
            printStatusErr("Input tidak valid! Pilih angka 0 sampai 4.");
            next();
        }
    }
}

// === [5. MENU VIEW] ==========================================================================================================
void menuview(listDokter &L) {
    printHeader("MENU VIEW", "Menu Utama > Lihat Data");

    printMenuHeader(4, 22, 38);
    printMenuRow("1", "Semua Data",  "Relasi dokter beserta daftar pasien", 4, 22, 38);
    printMenuRow("2", "Data Dokter", "Tabel daftar seluruh dokter dan kuota", 4, 22, 38);
    printMenuRow("3", "Data Pasien", "Tabel pasien berdasarkan kode dokter", 4, 22, 38);
    printMenuRow("0", "Kembali",     "Kembali ke menu utama", 4, 22, 38);
    printMenuBorder(4, 22, 38, '=');
    cout << endl;

    while (true) {
        printPrompt("Pilih menu [0-3]");
        int pil = inpInt();

        if (pil == 0) {
            return;
        } else if (pil == 1) {
            viewall(L);
        } else if (pil == 2) {
            viewdokter(L);
        } else if (pil == 3) {
            viewpasien(L);
        } else {
            printStatusErr("Pilihan tidak valid!");
            cout << endl;
            continue;
        }
        next();
        return;
    }
}

void viewall(listDokter L) {
    printHeader("SEMUA DATA", "Menu Utama > Lihat Data > Dokter & Pasien");

    if (isEmptyDokter(L)) {
        printStatusWarn("Data dokter masih kosong.");
        return;
    }

    int noDokter = 1;
    almDokter p = L.first;
    while (p != nullptr) {
        printDokterCard(p, noDokter);
        tampilPasien(p->rootPasien);
        cout << endl;
        p = p->next;
        noDokter++;
    }

    cout << "  Ringkasan: " << countDokter(L) << " dokter terdaftar, "
         << countPasienTotal(L) << " pasien aktif." << endl;
}

void viewdokter(listDokter L) {
    printHeader("DATA DOKTER", "Menu Utama > Lihat Data > Daftar Dokter");

    if (isEmptyDokter(L)) {
        printStatusWarn("Data dokter masih kosong.");
        return;
    }

    printDokterBorder('=');
    cout << "|"
         << " " << left << setw(4) << "No" << " "
         << "|"
         << " " << left << setw(10) << "Kode" << " "
         << "|"
         << " " << left << setw(22) << "Nama Dokter" << " "
         << "|"
         << " " << left << setw(18) << "Spesialis" << " "
         << "|"
         << " " << left << setw(9) << "Kuota" << " "
         << "|"
         << " " << left << setw(10) << "Status" << " "
         << "|" << endl;
    printDokterBorder('-');

    int no = 1;
    almDokter p = L.first;
    while (p != nullptr) {
        bool penuh = (p->info.jumlahPasien >= p->info.maxPasien);
        string status = penuh ? "PENUH" : "TERSEDIA";

        cout << "|"
             << " " << left << setw(4) << no << " "
             << "|"
             << " " << left << setw(10) << fitText(p->info.kode, 10) << " "
             << "|"
             << " " << left << setw(22) << fitText(p->info.nama, 22) << " "
             << "|"
             << " " << left << setw(18) << fitText(p->info.spesialis, 18) << " "
             << "|"
             << " " << left << setw(9) << formatKuota(p->info.jumlahPasien, p->info.maxPasien) << " "
             << "|"
             << " " << left << setw(10) << status << " "
             << "|" << endl;

        p = p->next;
        no++;
    }

    printDokterBorder('=');
    cout << "  Total dokter: " << (no - 1) << endl;
}

void viewpasien(listDokter L) {
    printHeader("DATA PASIEN", "Menu Utama > Lihat Data > Pasien per Dokter");

    printPrompt("Masukkan kode dokter");
    almDokter p = searchDokter(L, inpString());
    cout << endl;

    if (p == nullptr) {
        printStatusErr("Data Dokter Tidak Ditemukan!");
    } else {
        printDokterCard(p, -1);
        tampilPasien(p->rootPasien);
    }
}

// === [6. MENU INSERT] ========================================================================================================
void menuinsert(listDokter &L) {
    printHeader("MENU INSERT", "Menu Utama > Tambah Data");

    printMenuHeader(4, 22, 38);
    printMenuRow("1", "Data Dokter", "Tambahkan satu atau banyak dokter baru", 4, 22, 38);
    printMenuRow("2", "Data Pasien", "Daftarkan pasien baru ke dokter", 4, 22, 38);
    printMenuRow("0", "Kembali",     "Kembali ke menu utama", 4, 22, 38);
    printMenuBorder(4, 22, 38, '=');
    cout << endl;

    while (true) {
        printPrompt("Pilih menu [0-2]");
        int pil = inpInt();

        if (pil == 0) {
            return;
        } else if (pil == 1) {
            menuinsertDokter(L);
            return;
        } else if (pil == 2) {
            menuinsertPasien(L);
            return;
        } else {
            printStatusErr("Pilihan tidak valid!");
            cout << endl;
        }
    }
}

void menuinsertDokter(listDokter &L) {
    printHeader("INSERT DOKTER", "Menu Utama > Tambah Data > Dokter");

    printMenuHeader(4, 22, 38);
    printMenuRow("1", "Tambah Satu Data",   "Input satu data dokter baru", 4, 22, 38);
    printMenuRow("2", "Tambah Banyak Data", "Input beberapa dokter sekaligus", 4, 22, 38);
    printMenuRow("0", "Kembali",            "Kembali ke menu utama", 4, 22, 38);
    printMenuBorder(4, 22, 38, '=');
    cout << endl;

    almDokter p;
    string kode;
    string nama;
    string spesialis;
    int maxPasien;

    while (true) {
        printPrompt("Pilih menu [0-2]");
        int pil = inpInt();

        if (pil == 0) {
            return;
        } else if (pil == 1) {
            cout << endl;
            printLine("+", "-", "+", 50);
            cout << "|" << centerText("FORM REGISTRASI DOKTER", 50) << "|" << endl;
            printLine("+", "-", "+", 50);

            printPrompt("Kode dokter");
            kode = inpString();
            printPrompt("Nama dokter");
            nama = inpString();
            printPrompt("Spesialis dokter");
            spesialis = inpString();
            printPrompt("Kuota penanganan pasien");
            maxPasien = inpInt();
            cout << endl;

            if (searchDokter(L, kode) != nullptr) {
                printStatusErr("Kode Dokter Sudah Terdaftar!");
            } else {
                p = createElmDokter(kode, nama, spesialis, maxPasien);
                insertElmDokter(L, p);
                printStatusOK("Data dokter berhasil ditambahkan.");
            }
            next();
            return;
        } else if (pil == 2) {
            int i;
            int berhasil = 0;

            cout << endl;
            printPrompt("Jumlah data yang ingin ditambah");
            int n = inpInt();
            cout << endl;

            for (i = 1; i <= n; i++) {
                printLine("+", "-", "+", 40);
                cout << "|" << centerText("DATA DOKTER KE-" + to_string(i) + " / " + to_string(n), 40) << "|" << endl;
                printLine("+", "-", "+", 40);

                printPrompt("Kode dokter");
                kode = inpString();
                printPrompt("Nama dokter");
                nama = inpString();
                printPrompt("Spesialis dokter");
                spesialis = inpString();
                printPrompt("Kuota penanganan pasien");
                maxPasien = inpInt();

                if (searchDokter(L, kode) != nullptr) {
                    printStatusErr("Kode Dokter Sudah Terdaftar! Dilewati.");
                } else {
                    p = createElmDokter(kode, nama, spesialis, maxPasien);
                    insertElmDokter(L, p);
                    printStatusOK("Tersimpan.");
                    berhasil++;
                }
                cout << endl;
            }

            printStatusOK(to_string(berhasil) + " dari " + to_string(n) + " data berhasil ditambahkan.");
            next();
            return;
        } else {
            printStatusErr("Pilihan tidak valid!");
            cout << endl;
        }
    }
}

void menuinsertPasien(listDokter &L) {
    printHeader("INSERT PASIEN", "Menu Utama > Tambah Data > Pasien");

    printPrompt("Masukkan kode dokter");
    string kodeDokter = inpString();
    almDokter d = searchDokter(L, kodeDokter);
    cout << endl;

    if (d == nullptr) {
        printStatusErr("Data Dokter Tidak Ditemukan!");
    } else if (d->info.jumlahPasien >= d->info.maxPasien) {
        printStatusWarn("Kuota Dokter Penuh! (" + formatKuota(d->info.jumlahPasien, d->info.maxPasien) + ")");
    } else {
        printDokterCard(d, -1);
        cout << endl;

        printPrompt("Kode pasien (angka)");
        int kode = inpInt();
        if (searchBST(kode, d->rootPasien) != nullptr) {
            printStatusErr("Pasien Sudah Terdaftar!");
        } else {
            string nama, diagnosa;
            int umur;
            printPrompt("Nama pasien");
            nama = inpString();
            printPrompt("Umur pasien");
            umur = inpInt();
            printPrompt("Diagnosa");
            diagnosa = inpString();
            cout << endl;

            if (umur < 0) {
                printStatusErr("Umur tidak valid!");
            } else {
                insertElmPasien(L, kodeDokter, createElmPasien(kode, nama, umur, diagnosa));
                printStatusOK("Data pasien berhasil ditambahkan.");
            }
        }
    }
    next();
}

// === [7. MENU DELETE] ========================================================================================================
void menudelete(listDokter &L) {
    printHeader("MENU DELETE", "Menu Utama > Hapus Data");

    printMenuHeader(4, 22, 38);
    printMenuRow("1", "Hapus Dokter",     "Hapus dokter beserta seluruh pasiennya", 4, 22, 38);
    printMenuRow("2", "Hapus Pasien",     "Hapus satu pasien dari dokter tertentu", 4, 22, 38);
    printMenuRow("3", "Hapus Semua Data", "Kosongkan seluruh data dokter & pasien", 4, 22, 38);
    printMenuRow("0", "Kembali",          "Kembali ke menu utama", 4, 22, 38);
    printMenuBorder(4, 22, 38, '=');
    cout << endl;

    while (true) {
        printPrompt("Pilih menu [0-3]");
        int pil = inpInt();

        if (pil == 0) {
            return;
        } else if (pil == 1) {
            cout << endl;
            printPrompt("Masukkan kode dokter");
            string kode = inpString();
            cout << endl;
            deleteElmDokter(L, kode);
        } else if (pil == 2) {
            cout << endl;
            printPrompt("Masukkan kode dokter");
            string kodeDokter = inpString();
            almDokter d = searchDokter(L, kodeDokter);
            cout << endl;

            if (d == nullptr) {
                printStatusErr("Data Dokter Tidak Ditemukan!");
            } else if (isEmptyPasien(d)) {
                printStatusWarn("Dokter ini belum memiliki pasien.");
            } else {
                printDokterCard(d, -1);
                tampilPasien(d->rootPasien);
                cout << endl;
                printPrompt("Masukkan kode pasien (angka)");
                int kodePasien = inpInt();
                cout << endl;
                deleteElmPasien(L, kodeDokter, kodePasien);
            }
        } else if (pil == 3) {
            cout << endl;
            printStatusWarn("Tindakan ini akan menghapus SEMUA data dokter dan pasien!");
            printPrompt("Yakin hapus semua data? (y/n)");
            string jawab = inpString();
            cout << endl;

            if (jawab == "y" || jawab == "Y") {
                while (!isEmptyDokter(L)) {
                    deleteElmDokter(L, L.first->info.kode);
                }
                printStatusOK("Semua data sudah dikosongkan.");
            } else {
                printStatusWarn("Penghapusan dibatalkan.");
            }
        } else {
            printStatusErr("Pilihan tidak valid!");
            cout << endl;
            continue;
        }
        next();
        return;
    }
}

// === [8. MENU UPDATE] ========================================================================================================
void menuupdate(listDokter &L) {
    printHeader("MENU UPDATE", "Menu Utama > Perbarui Data");

    printMenuHeader(4, 22, 38);
    printMenuRow("1", "Update Dokter", "Ubah nama, spesialis, atau kuota dokter", 4, 22, 38);
    printMenuRow("2", "Update Pasien", "Ubah nama, umur, atau diagnosa pasien", 4, 22, 38);
    printMenuRow("0", "Kembali",       "Kembali ke menu utama", 4, 22, 38);
    printMenuBorder(4, 22, 38, '=');
    cout << endl;

    while (true) {
        printPrompt("Pilih menu [0-2]");
        int pil = inpInt();

        if (pil == 0) {
            return;
        } else if (pil == 1) {
            cout << endl;
            printPrompt("Masukkan kode dokter");
            string kodeDokter = inpString();
            almDokter d = searchDokter(L, kodeDokter);
            cout << endl;

            if (d == nullptr) {
                printStatusErr("Data Dokter Tidak Ditemukan!");
            } else {
                printDokterCard(d, -1);
                cout << endl;
                string nama, spesialis;
                printPrompt("Nama baru");
                nama = inpString();
                printPrompt("Spesialis baru");
                spesialis = inpString();
                printPrompt("Kuota baru");
                int kuota = inpInt();
                cout << endl;
                updateDokter(L, kodeDokter, nama, spesialis, kuota);
            }
        } else if (pil == 2) {
            cout << endl;
            printPrompt("Masukkan kode dokter");
            string kodeDokter = inpString();
            almDokter d = searchDokter(L, kodeDokter);
            cout << endl;

            if (d == nullptr) {
                printStatusErr("Data Dokter Tidak Ditemukan!");
            } else {
                printDokterCard(d, -1);
                cout << endl;
                printPrompt("Kode pasien (angka)");
                int kode = inpInt();
                if (searchBST(kode, d->rootPasien) == nullptr) {
                    cout << endl;
                    printStatusErr("Data Pasien Tidak Ditemukan!");
                } else {
                    string nama, diagnosa;
                    int umur;
                    printPrompt("Nama baru");
                    nama = inpString();
                    printPrompt("Umur baru");
                    umur = inpInt();
                    printPrompt("Diagnosa baru");
                    diagnosa = inpString();
                    cout << endl;
                    updatePasien(L, kodeDokter, kode, nama, umur, diagnosa);
                }
            }
        } else {
            printStatusErr("Pilihan tidak valid!");
            cout << endl;
            continue;
        }
        next();
        return;
    }
}
