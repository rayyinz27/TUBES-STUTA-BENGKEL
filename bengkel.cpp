#include "bengkel.h"

void createList(ListMontir &LM, ListKendaraan &LK, ListRelasi &LR) {
    LM.first = NULL;
    LK.first = NULL;
    LR.first = NULL;
}

// ===== PIC 1: Montir =====
adrMontir createElmMontir(Montir x) {
    adrMontir p = new ElmMontir;
    p->info = x;
    p->next = NULL;
    return p;
}

bool insertMontir(ListMontir &L, Montir x) {
    if (findMontir(L, x.idMontir) != NULL) {
        return false;
    }
    adrMontir p = createElmMontir(x);
    if (L.first == NULL) {
        L.first = p;
    } else {
        adrMontir q = L.first;
        while (q->next != NULL) {
            q = q->next;
        }
        q->next = p;
    }
    return true;
}

adrMontir findMontir(ListMontir L, string id) {
    adrMontir p = L.first;
    while (p != NULL && p->info.idMontir != id) {
        p = p->next;
    }
    return p;
}

void showAllMontir(ListMontir L) {
    if (L.first == NULL) {
        cout << "Data montir kosong." << endl;
        return;
    }
    for (adrMontir p = L.first; p != NULL; p = p->next) {
        cout << p->info.idMontir << " | " << p->info.nama << " | "
             << p->info.spesialisasi << " | " << p->info.pengalaman
             << " tahun" << endl;
    }
}

void deleteMontir(ListMontir &LM, ListRelasi &LR, adrMontir m) {
    // hapus dulu semua relasi milik montir ini
    adrRelasi r = LR.first;
    while (r != NULL) {
        adrRelasi berikut = r->next;
        if (r->montir == m) {
            deleteRelasi(LR, r);
        }
        r = berikut;
    }
    if (LM.first == m) {
        LM.first = m->next;
    } else {
        adrMontir prec = LM.first;
        while (prec->next != m) {
            prec = prec->next;
        }
        prec->next = m->next;
    }
    delete m;
}

void showKendaraanDariMontir(ListRelasi L, adrMontir m) {
    bool ada = false;
    for (adrRelasi r = L.first; r != NULL; r = r->next) {
        if (r->montir == m) {
            cout << r->kendaraan->info.plat << " | " << r->kendaraan->info.merk
                 << " | " << r->kendaraan->info.pemilik << " | "
                 << r->kendaraan->info.tahun << endl;
            ada = true;
        }
    }
    if (!ada) {
        cout << "Montir ini belum menangani kendaraan." << endl;
    }
}

int countKendaraanMontir(ListRelasi L, adrMontir m) {
    int n = 0;
    for (adrRelasi r = L.first; r != NULL; r = r->next) {
        if (r->montir == m) {
            n++;
        }
    }
    return n;
}

void showMontirBesertaKendaraan(ListMontir LM, ListRelasi LR) {
    if (LM.first == NULL) {
        cout << "Data montir kosong." << endl;
        return;
    }
    for (adrMontir m = LM.first; m != NULL; m = m->next) {
        cout << m->info.idMontir << " | " << m->info.nama << " | "
             << m->info.spesialisasi << " | " << m->info.pengalaman
             << " tahun" << endl;
        bool ada = false;
        for (adrRelasi r = LR.first; r != NULL; r = r->next) {
            if (r->montir == m) {
                cout << "   - " << r->kendaraan->info.plat << " | "
                     << r->kendaraan->info.merk << " | "
                     << r->kendaraan->info.pemilik << " | "
                     << r->kendaraan->info.tahun << " | Servis: "
                     << r->info.jenisPerbaikan << ", Rp" << r->info.biaya << endl;
                ada = true;
            }
        }
        if (!ada) {
            cout << "   (belum ada kendaraan)" << endl;
        }
    }
}

int countMontirTanpaKendaraan(ListMontir LM, ListRelasi LR) {
    int n = 0;
    for (adrMontir m = LM.first; m != NULL; m = m->next) {
        if (countKendaraanMontir(LR, m) == 0) {
            n++;
        }
    }
    return n;
}

// ===== PIC 2: Kendaraan =====
adrKendaraan createElmKendaraan(Kendaraan x) {
    adrKendaraan p = new ElmKendaraan;
    p->info = x;
    p->next = NULL;
    return p;
}

bool insertKendaraan(ListKendaraan &L, Kendaraan x) {
    if (findKendaraan(L, x.plat) != NULL) {
        return false;
    }
    adrKendaraan p = createElmKendaraan(x);
    if (L.first == NULL) {
        L.first = p;
    } else {
        adrKendaraan q = L.first;
        while (q->next != NULL) {
            q = q->next;
        }
        q->next = p;
    }
    return true;
}

adrKendaraan findKendaraan(ListKendaraan L, string plat) {
    adrKendaraan p = L.first;
    while (p != NULL && p->info.plat != plat) {
        p = p->next;
    }
    return p;
}

void showAllKendaraan(ListKendaraan L) {
    if (L.first == NULL) {
        cout << "Data kendaraan kosong." << endl;
        return;
    }
    for (adrKendaraan p = L.first; p != NULL; p = p->next) {
        cout << p->info.plat << " | " << p->info.merk << " | "
             << p->info.pemilik << " | " << p->info.tahun << endl;
    }
}

void deleteKendaraan(ListKendaraan &LK, ListRelasi &LR, adrKendaraan k) {
    // hapus dulu semua relasi milik kendaraan ini
    adrRelasi r = LR.first;
    while (r != NULL) {
        adrRelasi berikut = r->next;
        if (r->kendaraan == k) {
            deleteRelasi(LR, r);
        }
        r = berikut;
    }
    if (LK.first == k) {
        LK.first = k->next;
    } else {
        adrKendaraan prec = LK.first;
        while (prec->next != k) {
            prec = prec->next;
        }
        prec->next = k->next;
    }
    delete k;
}

void showMontirDariKendaraan(ListRelasi L, adrKendaraan k) {
    bool ada = false;
    for (adrRelasi r = L.first; r != NULL; r = r->next) {
        if (r->kendaraan == k) {
            cout << r->montir->info.idMontir << " | " << r->montir->info.nama
                 << " | " << r->montir->info.spesialisasi << " | "
                 << r->montir->info.pengalaman << " tahun" << endl;
            ada = true;
        }
    }
    if (!ada) {
        cout << "Kendaraan ini belum ditangani montir." << endl;
    }
}

int countMontirKendaraan(ListRelasi L, adrKendaraan k) {
    int n = 0;
    for (adrRelasi r = L.first; r != NULL; r = r->next) {
        if (r->kendaraan == k) {
            n++;
        }
    }
    return n;
}

int countKendaraanTanpaMontir(ListKendaraan LK, ListRelasi LR) {
    int n = 0;
    for (adrKendaraan k = LK.first; k != NULL; k = k->next) {
        if (countMontirKendaraan(LR, k) == 0) {
            n++;
        }
    }
    return n;
}

void showKendaraanBesertaMontir(ListKendaraan LK, ListRelasi LR) {
    if (LK.first == NULL) {
        cout << "Data kendaraan kosong." << endl;
        return;
    }
    for (adrKendaraan k = LK.first; k != NULL; k = k->next) {
        cout << k->info.plat << " | " << k->info.merk << " | "
             << k->info.pemilik << " | " << k->info.tahun << endl;
        bool ada = false;
        for (adrRelasi r = LR.first; r != NULL; r = r->next) {
            if (r->kendaraan == k) {
                cout << "   - " << r->montir->info.idMontir << " | "
                     << r->montir->info.nama << " | "
                     << r->montir->info.spesialisasi << " | "
                     << r->montir->info.pengalaman << " tahun | Servis: "
                     << r->info.jenisPerbaikan << ", Rp" << r->info.biaya << endl;
                ada = true;
            }
        }
        if (!ada) {
            cout << "   (belum ditangani montir)" << endl;
        }
    }
}

// ===== Relasi (bersama): insertRelasi, deleteRelasi = PIC 1, findRelasi, ganti relasi = PIC 2 =====
adrRelasi createElmRelasi(adrMontir m, adrKendaraan k, Servis x) {
    adrRelasi p = new ElmRelasi;
    p->info = x;
    p->montir = m;
    p->kendaraan = k;
    p->next = NULL;
    return p;
}

adrRelasi findRelasi(ListRelasi L, adrMontir m, adrKendaraan k) {
    adrRelasi p = L.first;
    while (p != NULL && (p->montir != m || p->kendaraan != k)) {
        p = p->next;
    }
    return p;
}

bool insertRelasi(ListRelasi &L, adrMontir m, adrKendaraan k, Servis x) {
    if (m == NULL || k == NULL || findRelasi(L, m, k) != NULL) {
        return false;
    }
    adrRelasi p = createElmRelasi(m, k, x);
    if (L.first == NULL) {
        L.first = p;
    } else {
        adrRelasi q = L.first;
        while (q->next != NULL) {
            q = q->next;
        }
        q->next = p;
    }
    return true;
}

void deleteRelasi(ListRelasi &L, adrRelasi r) {
    if (L.first == r) {
        L.first = r->next;
    } else {
        adrRelasi prec = L.first;
        while (prec->next != r) {
            prec = prec->next;
        }
        prec->next = r->next;
    }
    delete r;
}

bool gantiKendaraanRelasi(ListRelasi LR, adrRelasi r, adrKendaraan kBaru) {
    // ditolak jika pasangan baru sudah ada
    if (r == NULL || kBaru == NULL || findRelasi(LR, r->montir, kBaru) != NULL) {
        return false;
    }
    r->kendaraan = kBaru;
    return true;
}

bool gantiMontirRelasi(ListRelasi LR, adrRelasi r, adrMontir mBaru) {
    if (r == NULL || mBaru == NULL || findRelasi(LR, mBaru, r->kendaraan) != NULL) {
        return false;
    }
    r->montir = mBaru;
    return true;
}
