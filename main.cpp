#include "bengkel.h"
#include <cstdlib>
#include <limits>

string inputTeks(string label) {
    string s;
    do {
        cout << label;
        if (!getline(cin, s)) exit(0);
    } while (s.empty());
    return s;
}

int inputAngka(string label) {
    int n;
    while (true) {
        cout << label;
        if (cin >> n && n >= 0) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return n;
        }
        if (cin.eof()) exit(0);
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Masukkan angka 0 atau lebih." << endl;
    }
}

// ===== Submenu 1: Kelola Montir =====
void menuMontir(ListMontir &LM, ListRelasi &LR) {
    int pilih;
    do {
        cout << "\n--- KELOLA MONTIR ---\n"
             << "1. Tambah montir\n"
             << "2. Cari montir\n"
             << "3. Tampilkan semua montir\n"
             << "4. Hapus montir\n"
             << "5. Tampilkan kendaraan yang ditangani montir\n"
             << "6. Hitung kendaraan yang ditangani montir\n"
             << "0. Kembali\n";
        pilih = inputAngka("Pilih: ");

        if (pilih == 1) {
            Montir m;
            m.idMontir = inputTeks("ID montir: ");
            m.nama = inputTeks("Nama: ");
            m.spesialisasi = inputTeks("Spesialisasi: ");
            m.pengalaman = inputAngka("Pengalaman (tahun): ");
            cout << (insertMontir(LM, m) ? "Montir ditambahkan." : "ID sudah dipakai.") << endl;
        } else if (pilih == 3) {
            showAllMontir(LM);
        } else if (pilih >= 2 && pilih <= 6) {
            adrMontir m = findMontir(LM, inputTeks("ID montir: "));
            if (m == NULL) {
                cout << "Montir tidak ditemukan." << endl;
            } else if (pilih == 2) {
                cout << m->info.nama << " | " << m->info.spesialisasi << " | "
                     << m->info.pengalaman << " tahun" << endl;
            } else if (pilih == 4) {
                deleteMontir(LM, LR, m);
                cout << "Montir dan relasinya dihapus." << endl;
            } else if (pilih == 5) {
                showKendaraanDariMontir(LR, m);
            } else {
                cout << "Jumlah kendaraan: " << countKendaraanMontir(LR, m) << endl;
            }
        } else if (pilih != 0) {
            cout << "Menu tidak ada." << endl;
        }
    } while (pilih != 0);
}

// ===== Submenu 2: Kelola Kendaraan =====
void menuKendaraan(ListKendaraan &LK, ListRelasi &LR) {
    int pilih;
    do {
        cout << "\n--- KELOLA KENDARAAN ---\n"
             << "1. Tambah kendaraan\n"
             << "2. Cari kendaraan\n"
             << "3. Tampilkan semua kendaraan\n"
             << "4. Hapus kendaraan\n"
             << "5. Tampilkan montir yang menangani kendaraan\n"
             << "6. Hitung montir yang menangani kendaraan\n"
             << "0. Kembali\n";
        pilih = inputAngka("Pilih: ");

        if (pilih == 1) {
            Kendaraan k;
            k.plat = inputTeks("Plat: ");
            k.merk = inputTeks("Merk: ");
            k.pemilik = inputTeks("Pemilik: ");
            k.tahun = inputAngka("Tahun: ");
            cout << (insertKendaraan(LK, k) ? "Kendaraan ditambahkan." : "Plat sudah terdaftar.") << endl;
        } else if (pilih == 3) {
            showAllKendaraan(LK);
        } else if (pilih >= 2 && pilih <= 6) {
            adrKendaraan k = findKendaraan(LK, inputTeks("Plat: "));
            if (k == NULL) {
                cout << "Kendaraan tidak ditemukan." << endl;
            } else if (pilih == 2) {
                cout << k->info.merk << " | " << k->info.pemilik << " | "
                     << k->info.tahun << endl;
            } else if (pilih == 4) {
                deleteKendaraan(LK, LR, k);
                cout << "Kendaraan dan relasinya dihapus." << endl;
            } else if (pilih == 5) {
                showMontirDariKendaraan(LR, k);
            } else {
                cout << "Jumlah montir: " << countMontirKendaraan(LR, k) << endl;
            }
        } else if (pilih != 0) {
            cout << "Menu tidak ada." << endl;
        }
    } while (pilih != 0);
}

// ===== Submenu 3: Kelola Relasi Servis =====
void menuRelasi(ListMontir &LM, ListKendaraan &LK, ListRelasi &LR) {
    int pilih;
    do {
        cout << "\n--- KELOLA RELASI SERVIS ---\n"
             << "1. Tambah relasi servis\n"
             << "2. Cek relasi montir dan kendaraan\n"
             << "3. Hapus relasi servis\n"
             << "4. Ganti kendaraan pada relasi\n"
             << "5. Ganti montir pada relasi\n"
             << "0. Kembali\n";
        pilih = inputAngka("Pilih: ");

        if (pilih >= 1 && pilih <= 5) {
            adrMontir m = findMontir(LM, inputTeks("ID montir: "));
            adrKendaraan k = findKendaraan(LK, inputTeks("Plat: "));
            if (m == NULL || k == NULL) {
                cout << "Montir atau kendaraan tidak ditemukan." << endl;
                continue;
            }
            adrRelasi r = findRelasi(LR, m, k);
            if (pilih == 1) {
                if (r != NULL) {
                    cout << "Relasi sudah ada." << endl;
                } else {
                    Servis s;
                    s.jenisPerbaikan = inputTeks("Jenis perbaikan: ");
                    s.biaya = inputAngka("Biaya (Rp): ");
                    insertRelasi(LR, m, k, s);
                    cout << "Relasi ditambahkan." << endl;
                }
            } else if (r == NULL) {
                cout << (pilih == 2 ? "Tidak ada relasi." : "Relasi tidak ditemukan.") << endl;
            } else if (pilih == 2) {
                cout << "Ada relasi: " << r->info.jenisPerbaikan
                     << ", Rp" << r->info.biaya << endl;
            } else if (pilih == 3) {
                deleteRelasi(LR, r);
                cout << "Relasi dihapus." << endl;
            } else {
                bool berhasil;
                if (pilih == 4) {
                    berhasil = gantiKendaraanRelasi(LR, r, findKendaraan(LK, inputTeks("Plat baru: ")));
                } else {
                    berhasil = gantiMontirRelasi(LR, r, findMontir(LM, inputTeks("ID montir baru: ")));
                }
                cout << (berhasil ? "Relasi diubah." : "Gagal: data baru tidak ada atau relasinya sudah ada.") << endl;
            }
        } else if (pilih != 0) {
            cout << "Menu tidak ada." << endl;
        }
    } while (pilih != 0);
}

// ===== Submenu 4: Laporan =====
void menuLaporan(ListMontir &LM, ListKendaraan &LK, ListRelasi &LR) {
    int pilih;
    do {
        cout << "\n--- LAPORAN DAN HITUNG ---\n"
             << "1. Tampilkan setiap montir beserta kendaraan\n"
             << "2. Tampilkan setiap kendaraan beserta montir\n"
             << "3. Hitung kendaraan tanpa montir\n"
             << "4. Hitung montir tanpa kendaraan\n"
             << "0. Kembali\n";
        pilih = inputAngka("Pilih: ");

        if (pilih == 1) {
            showMontirBesertaKendaraan(LM, LR);
        } else if (pilih == 2) {
            showKendaraanBesertaMontir(LK, LR);
        } else if (pilih == 3) {
            cout << "Kendaraan tanpa montir: " << countKendaraanTanpaMontir(LK, LR) << endl;
        } else if (pilih == 4) {
            cout << "Montir tanpa kendaraan: " << countMontirTanpaKendaraan(LM, LR) << endl;
        } else if (pilih != 0) {
            cout << "Menu tidak ada." << endl;
        }
    } while (pilih != 0);
}

int main() {
    ListMontir LM;
    ListKendaraan LK;
    ListRelasi LR;
    createList(LM, LK, LR);
    int pilih;

    do {
        cout << "\n=== SERVIS BENGKEL MOTOR ===\n"
             << "1. Kelola montir\n"
             << "2. Kelola kendaraan\n"
             << "3. Kelola relasi servis\n"
             << "4. Laporan dan hitung\n"
             << "0. Keluar\n";
        pilih = inputAngka("Pilih: ");

        if (pilih == 1) {
            menuMontir(LM, LR);
        } else if (pilih == 2) {
            menuKendaraan(LK, LR);
        } else if (pilih == 3) {
            menuRelasi(LM, LK, LR);
        } else if (pilih == 4) {
            menuLaporan(LM, LK, LR);
        } else if (pilih != 0) {
            cout << "Menu tidak ada." << endl;
        }
    } while (pilih != 0);

    return 0;
}
