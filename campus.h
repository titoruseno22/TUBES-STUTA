#ifndef CAMPUS_H_INCLUDED
#define CAMPUS_H_INCLUDED

#include <iostream>
#include <string>
using namespace std;

/* ===== Info element (tipe bentukan) ===== */
// List Parent = Mata Kuliah
struct MataKuliah {
    string kodeMK;
    string namaMK;
    int sks;            // integer
};

// List Child = Mahasiswa
struct Mahasiswa {
    string nim;
    string nama;
    int angkatan;       // integer
};

// Info pada elemen relasi (hubungan M ke N)
struct InfoRelasi {
    float nilai;        // real
    int semester;       // integer
};

/* ===== Tipe pointer ===== */
typedef struct elmMK *adrMK;
typedef struct elmMhs *adrMhs;
typedef struct elmRelasi *adrRelasi;

/* ===== Elemen list ===== */
struct elmMK {
    MataKuliah info;
    adrMK next;
};

struct elmMhs {
    Mahasiswa info;
    adrMhs next;
};

// Elemen relasi: menghubungkan satu parent dengan satu child + info relasi
struct elmRelasi {
    InfoRelasi info;
    adrMK mk;           // pointer ke parent
    adrMhs mhs;         // pointer ke child
    adrRelasi next;
};

/* ===== List ===== */
struct ListMK     { adrMK first; };
struct ListMhs    { adrMhs first; };
struct ListRelasi { adrRelasi first; };

/* ===== createList & alokasi ===== */
void createList(ListMK &L);
void createList(ListMhs &L);
void createList(ListRelasi &L);
adrMK alokasiMK(string kodeMK, string namaMK, int sks);
adrMhs alokasiMhs(string nim, string nama, int angkatan);
adrRelasi alokasiRelasi(adrMK mk, adrMhs mhs, float nilai, int semester);

/* (a) (b) (c) insert */
void insertMK(ListMK &L, adrMK P);
void insertMhs(ListMhs &L, adrMhs P);
void insertRelasi(ListRelasi &L, adrMK mk, adrMhs mhs, float nilai, int semester);

/* (d) (e) (f) delete */
bool deleteMK(ListMK &L, ListRelasi &R, string kodeMK);     // relasi ikut dihapus
bool deleteMhs(ListMhs &L, ListRelasi &R, string nim);      // relasi ikut dihapus
bool deleteRelasi(ListRelasi &L, adrMK mk, adrMhs mhs);

/* (g) (h) (i) find */
adrMK findMK(ListMK L, string kodeMK);
adrMhs findMhs(ListMhs L, string nim);
adrRelasi findRelasi(ListRelasi L, adrMK mk, adrMhs mhs);

/* (j) (k) show all */
void showMK(ListMK L);
void showMhs(ListMhs L);

/* (l) (m) show relasi satu arah */
void showMhsByMK(ListRelasi L, adrMK mk);
void showMKByMhs(ListRelasi L, adrMhs mhs);

/* (n) (o) show semua data beserta relasinya */
void showMKBesertaMhs(ListMK LM, ListRelasi R);
void showMhsBesertaMK(ListMhs LH, ListRelasi R);

/* (p) (q) (r) (s) count */
int countMhsByMK(ListRelasi R, adrMK mk);
int countMKByMhs(ListRelasi R, adrMhs mhs);
int countMhsTanpaMK(ListMhs LH, ListRelasi R);
int countMKTanpaMhs(ListMK LM, ListRelasi R);

/* (t) edit relasi
   return: 0 = berhasil, 1 = relasi lama tidak ada, 2 = relasi baru sudah ada */
int gantiMhsDariMK(ListRelasi &R, adrMK mk, adrMhs mhsLama, adrMhs mhsBaru);
int gantiMKDariMhs(ListRelasi &R, adrMhs mhs, adrMK mkLama, adrMK mkBaru);

/* tambahan */
float avgNilaiMK(ListRelasi R, adrMK mk);
adrMhs maxNilaiMK(ListRelasi R, adrMK mk);

#endif // CAMPUS_H_INCLUDED
