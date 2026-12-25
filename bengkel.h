#ifndef BENGKEL_H
#define BENGKEL_H

#include <iostream>
#include <string>
using namespace std;

struct Montir {
    string idMontir, nama, spesialisasi;
    int pengalaman;
};

struct Kendaraan {
    string plat, merk, pemilik;
    int tahun;
};

struct Servis {
    string jenisPerbaikan;
    int biaya;
};

typedef struct ElmMontir *adrMontir;
typedef struct ElmKendaraan *adrKendaraan;
typedef struct ElmRelasi *adrRelasi;

struct ElmMontir {
    Montir info;
    adrMontir next;
};

struct ElmKendaraan {
    Kendaraan info;
    adrKendaraan next;
};

struct ElmRelasi {
    Servis info;
    adrMontir montir;
    adrKendaraan kendaraan;
    adrRelasi next;
};

struct ListMontir { adrMontir first; };
struct ListKendaraan { adrKendaraan first; };
struct ListRelasi { adrRelasi first; };

void createList(ListMontir &LM, ListKendaraan &LK, ListRelasi &LR);

// PIC 1: Montir
adrMontir createElmMontir(Montir x);
bool insertMontir(ListMontir &L, Montir x);              // a
adrMontir findMontir(ListMontir L, string id);           // g
void showAllMontir(ListMontir L);                        // j
void deleteMontir(ListMontir &LM, ListRelasi &LR, adrMontir m);          // d
void showKendaraanDariMontir(ListRelasi L, adrMontir m);                 // l
int countKendaraanMontir(ListRelasi L, adrMontir m);                     // p
void showMontirBesertaKendaraan(ListMontir LM, ListRelasi LR);           // n
int countMontirTanpaKendaraan(ListMontir LM, ListRelasi LR);             // s

// PIC 2: Kendaraan
adrKendaraan createElmKendaraan(Kendaraan x);
bool insertKendaraan(ListKendaraan &L, Kendaraan x);     // b
adrKendaraan findKendaraan(ListKendaraan L, string plat);// h
void showAllKendaraan(ListKendaraan L);                  // k
void deleteKendaraan(ListKendaraan &LK, ListRelasi &LR, adrKendaraan k); // e
void showMontirDariKendaraan(ListRelasi L, adrKendaraan k);              // m
int countMontirKendaraan(ListRelasi L, adrKendaraan k);                  // q
int countKendaraanTanpaMontir(ListKendaraan LK, ListRelasi LR);          // r
void showKendaraanBesertaMontir(ListKendaraan LK, ListRelasi LR);        // o

// Relasi (bersama): c, f = PIC 1, i, t = PIC 2
adrRelasi createElmRelasi(adrMontir m, adrKendaraan k, Servis x);
adrRelasi findRelasi(ListRelasi L, adrMontir m, adrKendaraan k);        // i
bool insertRelasi(ListRelasi &L, adrMontir m, adrKendaraan k, Servis x);// c
void deleteRelasi(ListRelasi &L, adrRelasi r);                          // f
bool gantiKendaraanRelasi(ListRelasi LR, adrRelasi r, adrKendaraan kBaru); // t
bool gantiMontirRelasi(ListRelasi LR, adrRelasi r, adrMontir mBaru);       // t

#endif
