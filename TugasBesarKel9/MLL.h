#ifndef MLL_H_INCLUDED
#define MLL_H_INCLUDED

#include <iostream>
#include <iomanip>

using namespace std;

struct dokter {
    string kode;
    string nama;
    string spesialis;
    int maxPasien;
    int jumlahPasien;
};

struct pasien {
    int kode;
    string nama;
    int umur;
    string diagnosa;

};

typedef struct elmDokter *almDokter;
typedef struct elmPasien *almPasien;

struct elmDokter {
    dokter info;
    almDokter next;
    almDokter prev;
    almPasien rootPasien;
};

struct elmPasien {  // TREE
    pasien info;
    almPasien left;
    almPasien right;
};

struct listDokter {
    almDokter first;
    almDokter last;
};


// PRE-REQUISITE
void createNewList(listDokter &L);
almDokter createElmDokter(string kode, string nama, string spesialis, int maxPasien);
almPasien createElmPasien(int kode, string nama, int umur, string diagnosa);
bool isEmptyDokter(listDokter L);
bool isEmptyPasien(almDokter p);

// DOKTER (MLL)
void insertElmDokter(listDokter &L, almDokter p); // Insert Last
almDokter searchDokter(listDokter L, string kodeDokter);
void updateDokter(listDokter &L, string kodeDokter, string nama, string spesialis, int maxPasien);
void deleteElmDokter(listDokter &L, string kodeDokter);
void printInfo(listDokter L);

// PASIEN (BST)
void insertElmPasien(listDokter &L, string kodeDokter, almPasien q);
almPasien searchPasien(listDokter L, string kodeDokter, int idDicari);
void updatePasien(listDokter &L, string kodeDokter, int idDicari, string nama, int umur, string diagnosa);
void deleteElmPasien(listDokter &L, string kodeDokter, int idDicari);
void insertBST(almPasien &root, almPasien q);
almPasien searchBST(int idDicari, almPasien root);
bool deleteBST(almPasien &root, int idDicari);

#endif // MLL_H_INCLUDED
