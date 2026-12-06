#include "campus.h"

void tampilMenu() {
    cout << "\n===== CampusCourse Hub =====" << endl;
    cout << " 1. Insert mata kuliah (parent)" << endl;
    cout << " 2. Insert mahasiswa (child)" << endl;
    cout << " 3. Insert relasi (daftarkan mahasiswa ke mata kuliah)" << endl;
    cout << " 4. Delete mata kuliah" << endl;
    cout << " 5. Delete mahasiswa" << endl;
    cout << " 6. Delete relasi" << endl;
    cout << " 7. Find mata kuliah" << endl;
    cout << " 8. Find mahasiswa" << endl;
    cout << " 9. Cek apakah mata kuliah dan mahasiswa memiliki relasi" << endl;
    cout << "10. Show semua mata kuliah" << endl;
    cout << "11. Show semua mahasiswa" << endl;
    cout << "12. Show mahasiswa dari mata kuliah tertentu" << endl;
    cout << "13. Show mata kuliah dari mahasiswa tertentu" << endl;
    cout << "14. Show semua mata kuliah beserta mahasiswanya" << endl;
    cout << "15. Show semua mahasiswa beserta mata kuliahnya" << endl;
    cout << "16. Count mahasiswa pada mata kuliah tertentu" << endl;
    cout << "17. Count mata kuliah milik mahasiswa tertentu" << endl;
    cout << "18. Count mahasiswa tanpa mata kuliah" << endl;
    cout << "19. Count mata kuliah tanpa mahasiswa" << endl;
    cout << "20. Edit relasi (ganti mahasiswa / ganti mata kuliah)" << endl;
    cout << "21. Rata-rata nilai satu mata kuliah (tambahan)" << endl;
    cout << "22. Nilai tertinggi satu mata kuliah (tambahan)" << endl;
    cout << " 0. Keluar" << endl;
    cout << "Pilihan: ";
}

int main() {
    ListMK LMK;
    ListMhs LMhs;
    ListRelasi LRel;
    createList(LMK);
    createList(LMhs);
    createList(LRel);

    int pilihan = -1;
    while (pilihan != 0) {
        tampilMenu();
        if (!(cin >> pilihan)) {
            break;
        }
        string kode, kode2, nim, nim2, nama;
        int sks, angkatan, semester;
        float nilai;
        adrMK mk, mk2;
        adrMhs mhs, mhs2;

        switch (pilihan) {
        case 1:
            cout << "Kode MK : "; cin >> kode;
            if (findMK(LMK, kode) != NULL) {
                cout << "Kode MK sudah ada." << endl;
            } else {
                cout << "Nama MK : "; cin.ignore(); getline(cin, nama);
                cout << "SKS     : "; cin >> sks;
                insertMK(LMK, alokasiMK(kode, nama, sks));
                cout << "Mata kuliah ditambahkan." << endl;
            }
            break;
        case 2:
            cout << "NIM      : "; cin >> nim;
            if (findMhs(LMhs, nim) != NULL) {
                cout << "NIM sudah ada." << endl;
            } else {
                cout << "Nama     : "; cin.ignore(); getline(cin, nama);
                cout << "Angkatan : "; cin >> angkatan;
                insertMhs(LMhs, alokasiMhs(nim, nama, angkatan));
                cout << "Mahasiswa ditambahkan." << endl;
            }
            break;
        case 3:
            cout << "Kode MK: "; cin >> kode;
            cout << "NIM    : "; cin >> nim;
            mk = findMK(LMK, kode);
            mhs = findMhs(LMhs, nim);
            if (mk == NULL || mhs == NULL) {
                cout << "Mata kuliah atau mahasiswa tidak ditemukan." << endl;
            } else if (findRelasi(LRel, mk, mhs) != NULL) {
                cout << "Relasi sudah ada." << endl;
            } else {
                cout << "Nilai   : "; cin >> nilai;
                cout << "Semester: "; cin >> semester;
                insertRelasi(LRel, mk, mhs, nilai, semester);
                cout << mhs->info.nama << " terdaftar di " << mk->info.namaMK << "." << endl;
            }
            break;
        case 4:
            cout << "Kode MK yang dihapus: "; cin >> kode;
            if (deleteMK(LMK, LRel, kode)) {
                cout << "Mata kuliah dan relasinya dihapus." << endl;
            } else {
                cout << "Mata kuliah tidak ditemukan." << endl;
            }
            break;
        case 5:
            cout << "NIM yang dihapus: "; cin >> nim;
            if (deleteMhs(LMhs, LRel, nim)) {
                cout << "Mahasiswa dan relasinya dihapus." << endl;
            } else {
                cout << "Mahasiswa tidak ditemukan." << endl;
            }
            break;
        case 6:
            cout << "Kode MK: "; cin >> kode;
            cout << "NIM    : "; cin >> nim;
            mk = findMK(LMK, kode);
            mhs = findMhs(LMhs, nim);
            if (mk == NULL || mhs == NULL) {
                cout << "Mata kuliah atau mahasiswa tidak ditemukan." << endl;
            } else if (deleteRelasi(LRel, mk, mhs)) {
                cout << "Relasi dihapus." << endl;
            } else {
                cout << "Relasi tidak ada." << endl;
            }
            break;
        case 7:
            cout << "Kode MK: "; cin >> kode;
            mk = findMK(LMK, kode);
            if (mk != NULL) {
                cout << "Ditemukan: " << mk->info.namaMK << " (" << mk->info.sks << " SKS)" << endl;
            } else {
                cout << "Mata kuliah tidak ditemukan." << endl;
            }
            break;
        case 8:
            cout << "NIM: "; cin >> nim;
            mhs = findMhs(LMhs, nim);
            if (mhs != NULL) {
                cout << "Ditemukan: " << mhs->info.nama << " (angkatan " << mhs->info.angkatan << ")" << endl;
            } else {
                cout << "Mahasiswa tidak ditemukan." << endl;
            }
            break;
        case 9:
            cout << "Kode MK: "; cin >> kode;
            cout << "NIM    : "; cin >> nim;
            mk = findMK(LMK, kode);
            mhs = findMhs(LMhs, nim);
            if (mk == NULL || mhs == NULL) {
                cout << "Mata kuliah atau mahasiswa tidak ditemukan." << endl;
            } else {
                adrRelasi R = findRelasi(LRel, mk, mhs);
                if (R != NULL) {
                    cout << "Memiliki relasi (nilai " << R->info.nilai
                         << ", semester " << R->info.semester << ")." << endl;
                } else {
                    cout << "Tidak memiliki relasi." << endl;
                }
            }
            break;
        case 10:
            showMK(LMK);
            break;
        case 11:
            showMhs(LMhs);
            break;
        case 12:
            cout << "Kode MK: "; cin >> kode;
            mk = findMK(LMK, kode);
            if (mk == NULL) {
                cout << "Mata kuliah tidak ditemukan." << endl;
            } else {
                cout << "Mahasiswa pada " << mk->info.namaMK << ":" << endl;
                showMhsByMK(LRel, mk);
            }
            break;
        case 13:
            cout << "NIM: "; cin >> nim;
            mhs = findMhs(LMhs, nim);
            if (mhs == NULL) {
                cout << "Mahasiswa tidak ditemukan." << endl;
            } else {
                cout << "Mata kuliah " << mhs->info.nama << ":" << endl;
                showMKByMhs(LRel, mhs);
            }
            break;
        case 14:
            showMKBesertaMhs(LMK, LRel);
            break;
        case 15:
            showMhsBesertaMK(LMhs, LRel);
            break;
        case 16:
            cout << "Kode MK: "; cin >> kode;
            mk = findMK(LMK, kode);
            if (mk == NULL) {
                cout << "Mata kuliah tidak ditemukan." << endl;
            } else {
                cout << "Jumlah mahasiswa: " << countMhsByMK(LRel, mk) << endl;
            }
            break;
        case 17:
            cout << "NIM: "; cin >> nim;
            mhs = findMhs(LMhs, nim);
            if (mhs == NULL) {
                cout << "Mahasiswa tidak ditemukan." << endl;
            } else {
                cout << "Jumlah mata kuliah: " << countMKByMhs(LRel, mhs) << endl;
            }
            break;
        case 18:
            cout << "Jumlah mahasiswa tanpa mata kuliah: " << countMhsTanpaMK(LMhs, LRel) << endl;
            break;
        case 19:
            cout << "Jumlah mata kuliah tanpa mahasiswa: " << countMKTanpaMhs(LMK, LRel) << endl;
            break;
        case 20: {
            int jenis;
            cout << "1. Ganti mahasiswa dari mata kuliah tertentu" << endl;
            cout << "2. Ganti mata kuliah dari mahasiswa tertentu" << endl;
            cout << "Pilih: "; cin >> jenis;
            int hasil = -1;
            if (jenis == 1) {
                cout << "Kode MK        : "; cin >> kode;
                cout << "NIM lama       : "; cin >> nim;
                cout << "NIM pengganti  : "; cin >> nim2;
                mk = findMK(LMK, kode);
                mhs = findMhs(LMhs, nim);
                mhs2 = findMhs(LMhs, nim2);
                if (mk == NULL || mhs == NULL || mhs2 == NULL) {
                    cout << "Data tidak ditemukan." << endl;
                } else {
                    hasil = gantiMhsDariMK(LRel, mk, mhs, mhs2);
                }
            } else if (jenis == 2) {
                cout << "NIM                : "; cin >> nim;
                cout << "Kode MK lama       : "; cin >> kode;
                cout << "Kode MK pengganti  : "; cin >> kode2;
                mhs = findMhs(LMhs, nim);
                mk = findMK(LMK, kode);
                mk2 = findMK(LMK, kode2);
                if (mhs == NULL || mk == NULL || mk2 == NULL) {
                    cout << "Data tidak ditemukan." << endl;
                } else {
                    hasil = gantiMKDariMhs(LRel, mhs, mk, mk2);
                }
            } else {
                cout << "Pilihan tidak valid." << endl;
            }
            if (hasil == 0) {
                cout << "Relasi berhasil diubah." << endl;
            } else if (hasil == 1) {
                cout << "Relasi lama tidak ada." << endl;
            } else if (hasil == 2) {
                cout << "Relasi baru sudah ada." << endl;
            }
            break;
        }
        case 21:
            cout << "Kode MK: "; cin >> kode;
            mk = findMK(LMK, kode);
            if (mk == NULL) {
                cout << "Mata kuliah tidak ditemukan." << endl;
            } else if (countMhsByMK(LRel, mk) == 0) {
                cout << "Belum ada peserta pada mata kuliah ini." << endl;
            } else {
                cout << "Rata-rata nilai " << mk->info.namaMK << ": " << avgNilaiMK(LRel, mk) << endl;
            }
            break;
        case 22:
            cout << "Kode MK: "; cin >> kode;
            mk = findMK(LMK, kode);
            if (mk == NULL) {
                cout << "Mata kuliah tidak ditemukan." << endl;
            } else {
                mhs = maxNilaiMK(LRel, mk);
                if (mhs == NULL) {
                    cout << "Belum ada peserta pada mata kuliah ini." << endl;
                } else {
                    cout << "Nilai tertinggi: " << mhs->info.nama << endl;
                }
            }
            break;
        case 0:
            break;
        default:
            cout << "Pilihan tidak valid." << endl;
        }
    }
    cout << "Program selesai." << endl;
    return 0;
}
