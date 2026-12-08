#include <iostream>
#include <cstdlib>
#include "kurir.h"
using namespace std;

const int LEBAR = 44;

string rataKiri(const string &s, int lebar) {
    string hasil = s;
    while ((int)hasil.length() < lebar) {
        hasil = hasil + " ";
    }
    return hasil;
}

string rataTengah(const string &s, int lebar) {
    int sisa = lebar - (int)s.length();
    int kiri = sisa / 2;
    return string(kiri, ' ') + s + string(sisa - kiri, ' ');
}

void garis(char isi) {
    cout << "+" << string(LEBAR, isi) << "+" << endl;
}

void barisMenu(const string &teks) {
    cout << "|" << rataKiri("  " + teks, LEBAR) << "|" << endl;
}

void tampilKotakMenu(const string &judul, const string item[], int n, const string &akhir) {
    int i;
    cout << endl;
    garis('=');
    cout << "|" << rataTengah(judul, LEBAR) << "|" << endl;
    garis('-');
    for (i = 0; i < n; i++) {
        barisMenu(item[i]);
    }
    barisMenu(akhir);
    garis('=');
}

void tampilMenuUtama() {
    string item[6] = {
        "1. Data Kurir",
        "2. Data Paket",
        "3. Relasi Kurir - Paket",
        "4. Pelacakan Resi (BST)",
        "5. Fitur Khusus",
        "6. Fitur Saran"
    };
    tampilKotakMenu("DISTRIBUSI PAKET KURIR", item, 6, "0. Keluar");
}

void bacaTeks(const string &label, string &s) {
    cout << label;
    getline(cin >> ws, s);
}

int bacaAngka(const string &label) {
    string s;
    int hasil = -1;
    bacaTeks(label, s);
    if (s.length() > 0 && s[0] >= '0' && s[0] <= '9') {
        hasil = atoi(s.c_str());
    }
    return hasil;
}

float bacaFloat(const string &label) {
    string s;
    bacaTeks(label, s);
    return (float)atof(s.c_str());
}

void menuTambahKurir(ListKurir &L) {
    string id, nama, wilayah;
    bacaTeks("ID kurir : ", id);
    bacaTeks("Nama     : ", nama);
    bacaTeks("Wilayah  : ", wilayah);
    tambahKurir(L, id, nama, wilayah);
}

void menuTambahPaket(ListKurir &L, adrBST &root) {
    string idK, resi, penerima, alamat;
    float berat;
    bacaTeks("ID kurir    : ", idK);
    bacaTeks("Nomor resi  : ", resi);
    bacaTeks("Penerima    : ", penerima);
    bacaTeks("Alamat      : ", alamat);
    berat = bacaFloat("Berat (kg)  : ");
    tambahPaket(L, root, idK, resi, penerima, alamat, berat);
}

void menuCari(const ListKurir &L, const ListPaket &pool, bool cariKurirMode) {
    string kunci;
    adrKurir K;
    adrPaket P;
    adrKurir Q;
    if (cariKurirMode) {
        bacaTeks("ID kurir : ", kunci);
        K = cariKurir(L, kunci);
        if (K == nullptr) {
            cout << "Kurir tidak ditemukan." << endl;
        } else {
            cout << K->info.id << " | " << K->info.nama << " | " << K->info.wilayah << endl;
        }
    } else {
        bacaTeks("Nomor resi : ", kunci);
        P = nullptr;
        Q = L.first;
        while (Q != nullptr && P == nullptr) {
            P = cariPaket(Q->paket, kunci);
            Q = Q->next;
        }
        if (P == nullptr) {
            P = cariPaket(pool, kunci);
        }
        if (P == nullptr) {
            cout << "Paket tidak ditemukan." << endl;
        } else {
            tampilPaket(P);
        }
    }
}

void menuCekRelasi(const ListKurir &L) {
    string idK, resi;
    bacaTeks("ID kurir    : ", idK);
    bacaTeks("Nomor resi  : ", resi);
    if (cekRelasi(L, idK, resi)) {
        cout << "Kurir " << idK << " membawa paket " << resi << "." << endl;
    } else {
        cout << "Tidak berelasi." << endl;
    }
}

void menuHitung(const ListKurir &L) {
    string kunci;
    int pilih;
    adrKurir K;
    pilih = bacaAngka("1. Paket milik kurir  2. Kurir dari paket : ");
    if (pilih == 1) {
        bacaTeks("ID kurir : ", kunci);
        K = cariKurir(L, kunci);
        if (K == nullptr) {
            cout << "Kurir tidak ditemukan." << endl;
        } else {
            cout << "Jumlah paket: " << hitungPaketKurir(K) << endl;
        }
    } else if (pilih == 2) {
        bacaTeks("Nomor resi : ", kunci);
        cout << "Jumlah kurir: " << hitungKurirDariPaket(L, kunci) << endl;
    } else {
        cout << "Pilihan tidak valid." << endl;
    }
}

void menuOngkir() {
    float berat = bacaFloat("Berat paket (kg) : ");
    cout << "Estimasi ongkir  : Rp" << estimasiOngkir(berat) << endl;
}

void submenuKurir(ListKurir &L, ListPaket &pool, adrBST &root) {
    string item[3] = {"1. Tambah kurir", "2. Hapus kurir (beserta paket)", "3. Cari kurir"};
    string a;
    int pilih = -1;
    tampilKotakMenu("DATA KURIR", item, 3, "0. Kembali");
    while (pilih != 0) {
        pilih = bacaAngka("Pilih (0 = kembali): ");
        if (pilih == 1) {
            menuTambahKurir(L);
        } else if (pilih == 2) {
            bacaTeks("ID kurir : ", a);
            hapusKurir(L, root, a);
        } else if (pilih == 3) {
            menuCari(L, pool, true);
        } else if (pilih != 0) {
            cout << "Menu tidak valid." << endl;
        }
        if (pilih != 0) {
            cout << endl;
        }
    }
}

void submenuPaket(ListKurir &L, ListPaket &pool, adrBST &root) {
    string item[3] = {"1. Tambah paket ke kurir", "2. Hapus paket", "3. Cari paket"};
    string a;
    int pilih = -1;
    tampilKotakMenu("DATA PAKET", item, 3, "0. Kembali");
    while (pilih != 0) {
        pilih = bacaAngka("Pilih (0 = kembali): ");
        if (pilih == 1) {
            menuTambahPaket(L, root);
        } else if (pilih == 2) {
            bacaTeks("Nomor resi : ", a);
            hapusPaket(L, pool, root, a);
        } else if (pilih == 3) {
            menuCari(L, pool, false);
        } else if (pilih != 0) {
            cout << "Menu tidak valid." << endl;
        }
        if (pilih != 0) {
            cout << endl;
        }
    }
}

void submenuRelasi(ListKurir &L, ListPaket &pool, adrBST &root) {
    string item[6] = {
        "1. Buat relasi (paket tanpa kurir)",
        "2. Hapus relasi kurir-paket",
        "3. Cek relasi kurir-paket",
        "4. Tampil kurir beserta paket",
        "5. Tampil paket beserta kurir",
        "6. Hitung paket / kurir"
    };
    string a, b;
    int pilih = -1;
    tampilKotakMenu("RELASI KURIR - PAKET", item, 6, "0. Kembali");
    while (pilih != 0) {
        pilih = bacaAngka("Pilih (0 = kembali): ");
        if (pilih == 1) {
            bacaTeks("ID kurir    : ", a);
            bacaTeks("Nomor resi  : ", b);
            tambahRelasi(L, pool, root, a, b);
        } else if (pilih == 2) {
            bacaTeks("ID kurir    : ", a);
            bacaTeks("Nomor resi  : ", b);
            hapusRelasi(L, pool, root, a, b);
        } else if (pilih == 3) {
            menuCekRelasi(L);
        } else if (pilih == 4) {
            tampilKurirBesertaPaket(L, pool);
        } else if (pilih == 5) {
            tampilPaketBesertaKurir(L, pool);
        } else if (pilih == 6) {
            menuHitung(L);
        } else if (pilih != 0) {
            cout << "Menu tidak valid." << endl;
        }
        if (pilih != 0) {
            cout << endl;
        }
    }
}

void submenuBST(adrBST root) {
    string item[4] = {
        "1. Traversal in-order",
        "2. Traversal pre-order",
        "3. Traversal post-order",
        "4. Min, max, tinggi, jumlah node"
    };
    int pilih = -1;
    tampilKotakMenu("PELACAKAN RESI (BST)", item, 4, "0. Kembali");
    while (pilih != 0) {
        pilih = bacaAngka("Pilih (0 = kembali): ");
        if (pilih == 1) {
            inOrder(root);
            cout << endl;
        } else if (pilih == 2) {
            preOrder(root);
            cout << endl;
        } else if (pilih == 3) {
            postOrder(root);
            cout << endl;
        } else if (pilih == 4) {
            tampilInfoBST(root);
        } else if (pilih != 0) {
            cout << "Menu tidak valid." << endl;
        }
        if (pilih != 0) {
            cout << endl;
        }
    }
}

void submenuKhusus(ListKurir &L, adrBST &root) {
    string item[4] = {
        "1. Lacak paket + kurir pembawa",
        "2. Ubah status paket",
        "3. Pindahkan paket antar kurir",
        "4. Kurir berat terbesar"
    };
    string a, b;
    int pilih = -1;
    tampilKotakMenu("FITUR KHUSUS", item, 4, "0. Kembali");
    while (pilih != 0) {
        pilih = bacaAngka("Pilih (0 = kembali): ");
        if (pilih == 1) {
            bacaTeks("Nomor resi : ", a);
            lacakPaket(root, L, a);
        } else if (pilih == 2) {
            bacaTeks("Nomor resi : ", a);
            bacaTeks("Status baru (diproses/dikirim/diterima) : ", b);
            ubahStatusPaket(L, root, a, b);
        } else if (pilih == 3) {
            bacaTeks("ID kurir asal   : ", a);
            bacaTeks("ID kurir tujuan : ", b);
            pindahkanPaket(L, root, a, b);
        } else if (pilih == 4) {
            kurirBeratTerbesar(L);
        } else if (pilih != 0) {
            cout << "Menu tidak valid." << endl;
        }
        if (pilih != 0) {
            cout << endl;
        }
    }
}

void submenuSaran(const ListKurir &L) {
    string item[2] = {"1. Estimasi ongkos kirim", "2. Rekap kinerja kurir"};
    int pilih = -1;
    tampilKotakMenu("FITUR SARAN", item, 2, "0. Kembali");
    while (pilih != 0) {
        pilih = bacaAngka("Pilih (0 = kembali): ");
        if (pilih == 1) {
            menuOngkir();
        } else if (pilih == 2) {
            rekapKinerjaKurir(L);
        } else if (pilih != 0) {
            cout << "Menu tidak valid." << endl;
        }
        if (pilih != 0) {
            cout << endl;
        }
    }
}

int main() {
    ListKurir L;
    ListPaket pool;
    adrBST root;
    int pilih = -1;
    createListKurir(L);
    createListPaket(pool);
    createBST(root);
    while (pilih != 0) {
        tampilMenuUtama();
        pilih = bacaAngka("Pilih: ");
        if (pilih == 1) {
            submenuKurir(L, pool, root);
        } else if (pilih == 2) {
            submenuPaket(L, pool, root);
        } else if (pilih == 3) {
            submenuRelasi(L, pool, root);
        } else if (pilih == 4) {
            submenuBST(root);
        } else if (pilih == 5) {
            submenuKhusus(L, root);
        } else if (pilih == 6) {
            submenuSaran(L);
        } else if (pilih != 0) {
            cout << "Menu tidak valid." << endl;
        }
    }
    cout << "Program selesai." << endl;
    return 0;
}
