#include "campus.h"

/* ===== createList ===== */
void createList(ListMK &L)     { L.first = NULL; }
void createList(ListMhs &L)    { L.first = NULL; }
void createList(ListRelasi &L) { L.first = NULL; }

/* ===== Alokasi ===== */
adrMK alokasiMK(string kodeMK, string namaMK, int sks) {
    adrMK P = new elmMK;
    P->info.kodeMK = kodeMK;
    P->info.namaMK = namaMK;
    P->info.sks = sks;
    P->next = NULL;
    return P;
}

adrMhs alokasiMhs(string nim, string nama, int angkatan) {
    adrMhs P = new elmMhs;
    P->info.nim = nim;
    P->info.nama = nama;
    P->info.angkatan = angkatan;
    P->next = NULL;
    return P;
}

adrRelasi alokasiRelasi(adrMK mk, adrMhs mhs, float nilai, int semester) {
    adrRelasi P = new elmRelasi;
    P->info.nilai = nilai;
    P->info.semester = semester;
    P->mk = mk;
    P->mhs = mhs;
    P->next = NULL;
    return P;
}

/* ===== (a) insertMK : insert last ===== */
void insertMK(ListMK &L, adrMK P) {
    if (L.first == NULL) {
        L.first = P;
    } else {
        adrMK Q = L.first;
        while (Q->next != NULL) {
            Q = Q->next;
        }
        Q->next = P;
    }
}

/* ===== (b) insertMhs : insert last ===== */
void insertMhs(ListMhs &L, adrMhs P) {
    if (L.first == NULL) {
        L.first = P;
    } else {
        adrMhs Q = L.first;
        while (Q->next != NULL) {
            Q = Q->next;
        }
        Q->next = P;
    }
}

/* ===== (c) insertRelasi : insert last ===== */
void insertRelasi(ListRelasi &L, adrMK mk, adrMhs mhs, float nilai, int semester) {
    adrRelasi P = alokasiRelasi(mk, mhs, nilai, semester);
    if (L.first == NULL) {
        L.first = P;
    } else {
        adrRelasi Q = L.first;
        while (Q->next != NULL) {
            Q = Q->next;
        }
        Q->next = P;
    }
}

/* ===== (f) deleteRelasi ===== */
bool deleteRelasi(ListRelasi &L, adrMK mk, adrMhs mhs) {
    adrRelasi P = L.first;
    adrRelasi prev = NULL;
    while (P != NULL) {
        if (P->mk == mk && P->mhs == mhs) {
            if (prev == NULL) {
                L.first = P->next;
            } else {
                prev->next = P->next;
            }
            delete P;
            return true;
        }
        prev = P;
        P = P->next;
    }
    return false;
}

/* Hapus semua relasi yang menunjuk ke mk (dipakai deleteMK) */
static void hapusRelasiByMK(ListRelasi &R, adrMK mk) {
    adrRelasi P = R.first;
    adrRelasi prev = NULL;
    while (P != NULL) {
        adrRelasi next = P->next;
        if (P->mk == mk) {
            if (prev == NULL) {
                R.first = next;
            } else {
                prev->next = next;
            }
            delete P;
        } else {
            prev = P;
        }
        P = next;
    }
}

/* Hapus semua relasi yang menunjuk ke mhs (dipakai deleteMhs) */
static void hapusRelasiByMhs(ListRelasi &R, adrMhs mhs) {
    adrRelasi P = R.first;
    adrRelasi prev = NULL;
    while (P != NULL) {
        adrRelasi next = P->next;
        if (P->mhs == mhs) {
            if (prev == NULL) {
                R.first = next;
            } else {
                prev->next = next;
            }
            delete P;
        } else {
            prev = P;
        }
        P = next;
    }
}

/* ===== (d) deleteMK ===== */
bool deleteMK(ListMK &L, ListRelasi &R, string kodeMK) {
    adrMK P = L.first;
    adrMK prev = NULL;
    while (P != NULL && P->info.kodeMK != kodeMK) {
        prev = P;
        P = P->next;
    }
    if (P == NULL) {
        return false;
    }
    hapusRelasiByMK(R, P);   // relasi dihapus dulu agar tidak ada pointer menggantung
    if (prev == NULL) {
        L.first = P->next;
    } else {
        prev->next = P->next;
    }
    delete P;
    return true;
}

/* ===== (e) deleteMhs ===== */
bool deleteMhs(ListMhs &L, ListRelasi &R, string nim) {
    adrMhs P = L.first;
    adrMhs prev = NULL;
    while (P != NULL && P->info.nim != nim) {
        prev = P;
        P = P->next;
    }
    if (P == NULL) {
        return false;
    }
    hapusRelasiByMhs(R, P);
    if (prev == NULL) {
        L.first = P->next;
    } else {
        prev->next = P->next;
    }
    delete P;
    return true;
}

/* ===== (g) findMK ===== */
adrMK findMK(ListMK L, string kodeMK) {
    adrMK P = L.first;
    while (P != NULL) {
        if (P->info.kodeMK == kodeMK) {
            return P;
        }
        P = P->next;
    }
    return NULL;
}

/* ===== (h) findMhs ===== */
adrMhs findMhs(ListMhs L, string nim) {
    adrMhs P = L.first;
    while (P != NULL) {
        if (P->info.nim == nim) {
            return P;
        }
        P = P->next;
    }
    return NULL;
}

/* ===== (i) findRelasi ===== */
adrRelasi findRelasi(ListRelasi L, adrMK mk, adrMhs mhs) {
    adrRelasi P = L.first;
    while (P != NULL) {
        if (P->mk == mk && P->mhs == mhs) {
            return P;
        }
        P = P->next;
    }
    return NULL;
}

/* ===== (j) showMK ===== */
void showMK(ListMK L) {
    if (L.first == NULL) {
        cout << "Data mata kuliah masih kosong." << endl;
        return;
    }
    adrMK P = L.first;
    int no = 1;
    while (P != NULL) {
        cout << no << ". " << P->info.kodeMK << " | "
             << P->info.namaMK << " | "
             << P->info.sks << " SKS" << endl;
        P = P->next;
        no++;
    }
}

/* ===== (k) showMhs ===== */
void showMhs(ListMhs L) {
    if (L.first == NULL) {
        cout << "Data mahasiswa masih kosong." << endl;
        return;
    }
    adrMhs P = L.first;
    int no = 1;
    while (P != NULL) {
        cout << no << ". " << P->info.nim << " | "
             << P->info.nama << " | angkatan "
             << P->info.angkatan << endl;
        P = P->next;
        no++;
    }
}

/* ===== (l) showMhsByMK ===== */
void showMhsByMK(ListRelasi L, adrMK mk) {
    adrRelasi P = L.first;
    int no = 0;
    while (P != NULL) {
        if (P->mk == mk) {
            no++;
            cout << no << ". " << P->mhs->info.nim << " | "
                 << P->mhs->info.nama << " | nilai "
                 << P->info.nilai << " | semester "
                 << P->info.semester << endl;
        }
        P = P->next;
    }
    if (no == 0) {
        cout << "Belum ada mahasiswa di mata kuliah ini." << endl;
    }
}

/* ===== (m) showMKByMhs ===== */
void showMKByMhs(ListRelasi L, adrMhs mhs) {
    adrRelasi P = L.first;
    int no = 0;
    while (P != NULL) {
        if (P->mhs == mhs) {
            no++;
            cout << no << ". " << P->mk->info.kodeMK << " | "
                 << P->mk->info.namaMK << " | "
                 << P->mk->info.sks << " SKS | nilai "
                 << P->info.nilai << " | semester "
                 << P->info.semester << endl;
        }
        P = P->next;
    }
    if (no == 0) {
        cout << "Mahasiswa ini belum mengambil mata kuliah." << endl;
    }
}

/* ===== (n) showMKBesertaMhs ===== */
void showMKBesertaMhs(ListMK LM, ListRelasi R) {
    if (LM.first == NULL) {
        cout << "Data mata kuliah masih kosong." << endl;
        return;
    }
    adrMK P = LM.first;
    while (P != NULL) {
        cout << "[" << P->info.kodeMK << "] " << P->info.namaMK
             << " (" << P->info.sks << " SKS)" << endl;
        int jumlah = 0;
        adrRelasi Q = R.first;
        while (Q != NULL) {
            if (Q->mk == P) {
                jumlah++;
                cout << "    - " << Q->mhs->info.nim << " | "
                     << Q->mhs->info.nama << " | nilai "
                     << Q->info.nilai << " | semester "
                     << Q->info.semester << endl;
            }
            Q = Q->next;
        }
        if (jumlah == 0) {
            cout << "    (belum ada mahasiswa)" << endl;
        }
        P = P->next;
    }
}

/* ===== (o) showMhsBesertaMK ===== */
void showMhsBesertaMK(ListMhs LH, ListRelasi R) {
    if (LH.first == NULL) {
        cout << "Data mahasiswa masih kosong." << endl;
        return;
    }
    adrMhs P = LH.first;
    while (P != NULL) {
        cout << "[" << P->info.nim << "] " << P->info.nama
             << " (angkatan " << P->info.angkatan << ")" << endl;
        int jumlah = 0;
        adrRelasi Q = R.first;
        while (Q != NULL) {
            if (Q->mhs == P) {
                jumlah++;
                cout << "    - " << Q->mk->info.kodeMK << " | "
                     << Q->mk->info.namaMK << " | nilai "
                     << Q->info.nilai << " | semester "
                     << Q->info.semester << endl;
            }
            Q = Q->next;
        }
        if (jumlah == 0) {
            cout << "    (belum mengambil mata kuliah)" << endl;
        }
        P = P->next;
    }
}

/* ===== (p) countMhsByMK ===== */
int countMhsByMK(ListRelasi R, adrMK mk) {
    int jumlah = 0;
    adrRelasi P = R.first;
    while (P != NULL) {
        if (P->mk == mk) {
            jumlah++;
        }
        P = P->next;
    }
    return jumlah;
}

/* ===== (q) countMKByMhs ===== */
int countMKByMhs(ListRelasi R, adrMhs mhs) {
    int jumlah = 0;
    adrRelasi P = R.first;
    while (P != NULL) {
        if (P->mhs == mhs) {
            jumlah++;
        }
        P = P->next;
    }
    return jumlah;
}

/* ===== (r) countMhsTanpaMK ===== */
int countMhsTanpaMK(ListMhs LH, ListRelasi R) {
    int jumlah = 0;
    adrMhs P = LH.first;
    while (P != NULL) {
        if (countMKByMhs(R, P) == 0) {
            jumlah++;
        }
        P = P->next;
    }
    return jumlah;
}

/* ===== (s) countMKTanpaMhs ===== */
int countMKTanpaMhs(ListMK LM, ListRelasi R) {
    int jumlah = 0;
    adrMK P = LM.first;
    while (P != NULL) {
        if (countMhsByMK(R, P) == 0) {
            jumlah++;
        }
        P = P->next;
    }
    return jumlah;
}

/* ===== (t) edit relasi ===== */
// Mengganti child (mahasiswa) dari parent (mata kuliah) tertentu
int gantiMhsDariMK(ListRelasi &R, adrMK mk, adrMhs mhsLama, adrMhs mhsBaru) {
    adrRelasi P = findRelasi(R, mk, mhsLama);
    if (P == NULL) {
        return 1;
    }
    if (findRelasi(R, mk, mhsBaru) != NULL) {
        return 2;
    }
    P->mhs = mhsBaru;
    return 0;
}

// Mengganti parent (mata kuliah) dari child (mahasiswa) tertentu
int gantiMKDariMhs(ListRelasi &R, adrMhs mhs, adrMK mkLama, adrMK mkBaru) {
    adrRelasi P = findRelasi(R, mkLama, mhs);
    if (P == NULL) {
        return 1;
    }
    if (findRelasi(R, mkBaru, mhs) != NULL) {
        return 2;
    }
    P->mk = mkBaru;
    return 0;
}

/* ===== tambahan: rata-rata dan nilai tertinggi ===== */
float avgNilaiMK(ListRelasi R, adrMK mk) {
    float total = 0;
    int jumlah = 0;
    adrRelasi P = R.first;
    while (P != NULL) {
        if (P->mk == mk) {
            total = total + P->info.nilai;
            jumlah++;
        }
        P = P->next;
    }
    if (jumlah == 0) {
        return 0;
    }
    return total / jumlah;
}

adrMhs maxNilaiMK(ListRelasi R, adrMK mk) {
    adrRelasi P = R.first;
    adrRelasi best = NULL;
    while (P != NULL) {
        if (P->mk == mk) {
            if (best == NULL || P->info.nilai > best->info.nilai) {
                best = P;
            }
        }
        P = P->next;
    }
    if (best == NULL) {
        return NULL;
    }
    return best->mhs;
}
