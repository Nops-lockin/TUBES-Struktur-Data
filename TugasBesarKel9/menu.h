#ifndef MENU_H_INCLUDED
#define MENU_H_INCLUDED
#include <iostream>
#include "MLL.h"

using namespace std;

void clear();
void next();
string inpString();
int inpInt();

void mainmenu(listDokter &L);

void menuview(listDokter &L);
void viewall(listDokter L);
void viewdokter(listDokter L);
void viewpasien(listDokter L);

void menuinsert(listDokter &L);
void menuinsertDokter(listDokter &L);
void menuinsertPasien(listDokter &L);

void menudelete(listDokter &L);
void menuupdate(listDokter &L);

#endif // MENU_H_INCLUDED
