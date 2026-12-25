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

int main() {
    ListMontir LM;
    ListKendaraan LK;
    ListRelasi LR;
    createList(LM, LK, LR);
    int pilih;

    do {
        cout << "\n=== SERVIS BENGKEL MOTOR ===\n"
             << "1. Tambah montir\n"
             << "2. Tambah kendaraan\n"
             << "3. Tambah relasi servis\n"
             << "4. Cari montir\n"
             << "5. Cari kendaraan\n"
             << "6. Cek relasi montir dan kendaraan\n"
             << "7. Tampilkan semua montir\n"
             << "8. Tampilkan semua kendaraan\n"
             << "9. Hapus montir\n"
             << "10. Hapus kendaraan\n"
             << "11. Hapus relasi servis\n"
             << "12. Tampilkan kendaraan dari montir\n"
             << "13. Tampilkan montir dari kendaraan\n"
             << "14. Hitung kendaraan dari montir\n"
             << "15. Hitung montir dari kendaraan\n"
             << "16. Hitung kendaraan tanpa montir\n"
             << "17. Tampilkan setiap montir beserta kendaraan\n"
             << "18. Tampilkan setiap kendaraan beserta montir\n"
             << "19. Hitung montir tanpa kendaraan\n"
             << "20. Ganti kendaraan pada relasi\n"
             << "21. Ganti montir pada relasi\n"
             << "0. Keluar\n";
        pilih = inputAngka("Pilih: ");

        if (pilih == 1) {
            Montir m;
            m.idMontir = inputTeks("ID montir: ");
            m.nama = inputTeks("Nama: ");
            m.spesialisasi = inputTeks("Spesialisasi: ");
            m.pengalaman = inputAngka("Pengalaman (tahun): ");
            cout << (insertMontir(LM, m) ? "Montir ditambahkan." : "ID sudah dipakai.") << endl;
        } else if (pilih == 2) {
            Kendaraan k;
            k.plat = inputTeks("Plat: ");
            k.merk = inputTeks("Merk: ");
            k.pemilik = inputTeks("Pemilik: ");
            k.tahun = inputAngka("Tahun: ");
            cout << (insertKendaraan(LK, k) ? "Kendaraan ditambahkan." : "Plat sudah terdaftar.") << endl;
        } else if (pilih == 3 || pilih == 6) {
            adrMontir m = findMontir(LM, inputTeks("ID montir: "));
            adrKendaraan k = findKendaraan(LK, inputTeks("Plat: "));
            if (m == NULL || k == NULL) {
                cout << "Montir atau kendaraan tidak ditemukan." << endl;
            } else if (pilih == 3) {
                if (findRelasi(LR, m, k) != NULL) {
                    cout << "Relasi sudah ada." << endl;
                } else {
                    Servis s;
                    s.jenisPerbaikan = inputTeks("Jenis perbaikan: ");
                    s.biaya = inputAngka("Biaya (Rp): ");
                    insertRelasi(LR, m, k, s);
                    cout << "Relasi ditambahkan." << endl;
                }
            } else {
                adrRelasi r = findRelasi(LR, m, k);
                if (r == NULL) {
                    cout << "Tidak ada relasi." << endl;
                } else {
                    cout << "Ada relasi: " << r->info.jenisPerbaikan
                         << ", Rp" << r->info.biaya << endl;
                }
            }
        } else if (pilih == 4) {
            adrMontir m = findMontir(LM, inputTeks("ID montir: "));
            if (m == NULL) cout << "Montir tidak ditemukan." << endl;
            else cout << m->info.nama << " | " << m->info.spesialisasi << " | "
                      << m->info.pengalaman << " tahun" << endl;
        } else if (pilih == 5) {
            adrKendaraan k = findKendaraan(LK, inputTeks("Plat: "));
            if (k == NULL) cout << "Kendaraan tidak ditemukan." << endl;
            else cout << k->info.merk << " | " << k->info.pemilik << " | "
                      << k->info.tahun << endl;
        } else if (pilih == 7) {
            showAllMontir(LM);
        } else if (pilih == 8) {
            showAllKendaraan(LK);
        } else if (pilih == 9 || pilih == 12 || pilih == 14) {
            adrMontir m = findMontir(LM, inputTeks("ID montir: "));
            if (m == NULL) {
                cout << "Montir tidak ditemukan." << endl;
            } else if (pilih == 9) {
                deleteMontir(LM, LR, m);
                cout << "Montir dan relasinya dihapus." << endl;
            } else if (pilih == 12) {
                showKendaraanDariMontir(LR, m);
            } else {
                cout << "Jumlah kendaraan: " << countKendaraanMontir(LR, m) << endl;
            }
        } else if (pilih == 10 || pilih == 13 || pilih == 15) {
            adrKendaraan k = findKendaraan(LK, inputTeks("Plat: "));
            if (k == NULL) {
                cout << "Kendaraan tidak ditemukan." << endl;
            } else if (pilih == 10) {
                deleteKendaraan(LK, LR, k);
                cout << "Kendaraan dan relasinya dihapus." << endl;
            } else if (pilih == 13) {
                showMontirDariKendaraan(LR, k);
            } else {
                cout << "Jumlah montir: " << countMontirKendaraan(LR, k) << endl;
            }
        } else if (pilih == 11) {
            adrMontir m = findMontir(LM, inputTeks("ID montir: "));
            adrKendaraan k = findKendaraan(LK, inputTeks("Plat: "));
            adrRelasi r = NULL;
            if (m != NULL && k != NULL) r = findRelasi(LR, m, k);
            if (r == NULL) {
                cout << "Relasi tidak ditemukan." << endl;
            } else {
                deleteRelasi(LR, r);
                cout << "Relasi dihapus." << endl;
            }
        } else if (pilih == 16) {
            cout << "Kendaraan tanpa montir: " << countKendaraanTanpaMontir(LK, LR) << endl;
        } else if (pilih == 17) {
            showMontirBesertaKendaraan(LM, LR);
        } else if (pilih == 18) {
            showKendaraanBesertaMontir(LK, LR);
        } else if (pilih == 19) {
            cout << "Montir tanpa kendaraan: " << countMontirTanpaKendaraan(LM, LR) << endl;
        } else if (pilih == 20 || pilih == 21) {
            adrMontir m = findMontir(LM, inputTeks("ID montir pada relasi: "));
            adrKendaraan k = findKendaraan(LK, inputTeks("Plat pada relasi: "));
            adrRelasi r = NULL;
            if (m != NULL && k != NULL) r = findRelasi(LR, m, k);
            if (r == NULL) {
                cout << "Relasi tidak ditemukan." << endl;
            } else {
                bool berhasil;
                if (pilih == 20) {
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

    return 0;
}
