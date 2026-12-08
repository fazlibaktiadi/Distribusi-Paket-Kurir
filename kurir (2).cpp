#include "kurir.h"

void createListKurir(ListKurir &L) {
    L.first = nullptr;
}

void createListPaket(ListPaket &LP) {
    LP.first = nullptr;
}

adrKurir createNodeKurir(const string &id, const string &nama, const string &wilayah) {
    adrKurir P = new ElmKurir;
    P->info.id = id;
    P->info.nama = nama;
    P->info.wilayah = wilayah;
    P->info.jumlahTerkirim = 0;
    createListPaket(P->paket);
    P->next = nullptr;
    return P;
}

adrPaket createNodePaket(const string &resi, const string &penerima,
                         const string &alamat, float berat) {
    adrPaket P = new ElmPaket;
    P->info.resi = resi;
    P->info.penerima = penerima;
    P->info.alamat = alamat;
    P->info.berat = berat;
    P->info.status = "diproses";
    P->next = nullptr;
    return P;
}

void insertLastKurir(ListKurir &L, adrKurir P) {
    adrKurir Q;
    if (L.first == nullptr) {
        L.first = P;
    } else {
        Q = L.first;
        while (Q->next != nullptr) {
             Q = Q->next;
        }
        Q->next = P;
    }
}

void insertFirstPaket(ListPaket &LP, adrPaket P) {
    P->next = LP.first;
    LP.first = P;
}

void hapusPaketDariList(ListPaket &LP, const string &resi, adrPaket &hasil) {
    adrPaket P = LP.first;
    adrPaket prev = nullptr;
    while (P != nullptr && P->info.resi != resi) {
        prev = P;
        P = P->next;
    }
    if (P != nullptr) {
        if (prev == nullptr) {
            LP.first = P->next;
        } else {
            prev->next = P->next;
        }
        P->next = nullptr;
    }
    hasil = P;
}

void tambahKurir(ListKurir &L, const string &id, const string &nama, const string &wilayah) {
    if (cariKurir(L, id) != nullptr) {
        cout << "ID kurir sudah terdaftar." << endl;
    } else {
        insertLastKurir(L, createNodeKurir(id, nama, wilayah));
        cout << "Kurir " << id << " berhasil ditambahkan." << endl;
    }
}

void tambahPaket(ListKurir &L, adrBST &root, const string &idKurir, const string &resi,
                 const string &penerima, const string &alamat, float berat) {
    adrKurir K = cariKurir(L, idKurir);
    adrPaket P;
    InfoResi x;
    if (K == nullptr) {
        cout << "Kurir tidak ditemukan." << endl;
    } else if (searchBST(root, resi) != nullptr) {
        cout << "Nomor resi sudah terdaftar." << endl;
    } else {
        P = createNodePaket(resi, penerima, alamat, berat);
        insertFirstPaket(K->paket, P);
        x.resi = resi;
        x.idKurir = idKurir;
        x.paket = P;
        x.status = P->info.status;
        insertBST(root, x);
        cout << "Paket " << resi << " ditambahkan ke kurir " << idKurir << "." << endl;
    }
}

void tambahRelasi(ListKurir &L, ListPaket &pool, adrBST &root,
                   const string &idKurir, const string &resi) {
    adrKurir K = cariKurir(L, idKurir);
    adrPaket P;
    adrBST N;
    if (K == nullptr) {
        cout << "Kurir tidak ditemukan." << endl;
    } else {
        hapusPaketDariList(pool, resi, P);
        if (P == nullptr) {
             cout << "Paket tidak ada di daftar paket tanpa kurir." << endl;
        } else {
             insertFirstPaket(K->paket, P);
             N = searchBST(root, resi);
             if (N != nullptr) {
                 N->info.idKurir = idKurir;
             }
             cout << "Relasi kurir " << idKurir << " - paket " << resi << " dibuat." << endl;
        }
    }
}

void hapusKurir(ListKurir &L, adrBST &root, const string &idKurir) {
    adrKurir P = L.first;
    adrKurir prev = nullptr;
    adrPaket C;
    while (P != nullptr && P->info.id != idKurir) {
        prev = P;
        P = P->next;
    }
    if (P == nullptr) {
        cout << "Kurir tidak ditemukan." << endl;
    } else {
        while (P->paket.first != nullptr) {
             C = P->paket.first;
             P->paket.first = C->next;
             deleteBST(root, C->info.resi);
             delete C;
        }
        if (prev == nullptr) {
             L.first = P->next;
        } else {
             prev->next = P->next;
        }
        delete P;
        cout << "Kurir beserta paketnya berhasil dihapus." << endl;
    }
}

void hapusPaket(ListKurir &L, ListPaket &pool, adrBST &root, const string &resi) {
    adrKurir K = L.first;
    adrPaket P = nullptr;
    while (K != nullptr && P == nullptr) {
        hapusPaketDariList(K->paket, resi, P);
        K = K->next;
    }
    if (P == nullptr) {
        hapusPaketDariList(pool, resi, P);
    }
    if (P == nullptr) {
        cout << "Paket tidak ditemukan." << endl;
    } else {
        deleteBST(root, resi);
        delete P;
        cout << "Paket berhasil dihapus." << endl;
    }
}

void hapusRelasi(ListKurir &L, ListPaket &pool, adrBST &root,
                  const string &idKurir, const string &resi) {
    adrKurir K = cariKurir(L, idKurir);
    adrPaket P = nullptr;
    adrBST N;
    if (K == nullptr) {
        cout << "Kurir tidak ditemukan." << endl;
    } else {
        hapusPaketDariList(K->paket, resi, P);
        if (P == nullptr) {
             cout << "Kurir tersebut tidak membawa paket itu." << endl;
        } else {
             insertFirstPaket(pool, P);
             N = searchBST(root, resi);
             if (N != nullptr) {
                 N->info.idKurir = "-";
             }
             cout << "Relasi berhasil diputus." << endl;
        }
    }
}

adrKurir cariKurir(const ListKurir &L, const string &id) {
    adrKurir P = L.first;
    while (P != nullptr && P->info.id != id) {
        P = P->next;
    }
    return P;
}

adrPaket cariPaket(const ListPaket &LP, const string &resi) {
    adrPaket P = LP.first;
    while (P != nullptr && P->info.resi != resi) {
        P = P->next;
    }
    return P;
}

bool cekRelasi(const ListKurir &L, const string &idKurir, const string &resi) {
    adrKurir K = cariKurir(L, idKurir);
    bool hasil = false;
    if (K != nullptr) {
        hasil = (cariPaket(K->paket, resi) != nullptr);
    }
    return hasil;
}

void tampilPaket(adrPaket P) {
    cout << "   - Resi: " << P->info.resi
         << " | Penerima: " << P->info.penerima
         << " | Alamat: " << P->info.alamat
         << " | Berat: " << P->info.berat << " kg"
         << " | Status: " << P->info.status << endl;
}

void tampilKurirBesertaPaket(const ListKurir &L, const ListPaket &pool) {
    adrKurir K = L.first;
    adrPaket P;
    if (K == nullptr) {
        cout << "Belum ada kurir." << endl;
    }
    while (K != nullptr) {
        cout << "[" << K->info.id << "] " << K->info.nama
             << " (Wilayah: " << K->info.wilayah << ")" << endl;
        P = K->paket.first;
        if (P == nullptr) {
            cout << "    (tidak membawa paket)" << endl;
        }
        while (P != nullptr) {
            tampilPaket(P);
            P = P->next;
        }
        K = K->next;
    }
    if (pool.first != nullptr) {
        cout << "[Paket tanpa kurir]" << endl;
        P = pool.first;
        while (P != nullptr) {
            tampilPaket(P);
            P = P->next;
         }
    }
}

void tampilPaketBesertaKurir(const ListKurir &L, const ListPaket &pool) {
    adrKurir K = L.first;
    adrPaket P;
    while (K != nullptr) {
        P = K->paket.first;
        while (P != nullptr) {
            tampilPaket(P);
            cout << "      dibawa oleh: " << K->info.nama << " [" << K->info.id << "]" << endl;
            P = P->next;
        }
        K = K->next;
    }
    P = pool.first;
    while (P != nullptr) {
        tampilPaket(P);
        cout << "     dibawa oleh: (belum ada kurir)" << endl;
        P = P->next;
    }
}

int hitungPaketKurir(adrKurir K) {
    int n = 0;
    adrPaket P = K->paket.first;
    while (P != nullptr) {
        n++;
        P = P->next;
    }
    return n;
}

int hitungKurirDariPaket(const ListKurir &L, const string &resi) {
    int n = 0;
    adrKurir K = L.first;
    while (K != nullptr) {
        if (cariPaket(K->paket, resi) != nullptr) {
            n++;
        }
        K = K->next;
    }
    return n;
}

void createBST(adrBST &root) {
    root = nullptr;
}

adrBST createNodeBST(const InfoResi &x) {
    adrBST N = new NodeBST;
    N->info = x;
    N->left = nullptr;
    N->right = nullptr;
    return N;
}

void insertBST(adrBST &root, const InfoResi &x) {
    if (root == nullptr) {
        root = createNodeBST(x);
    } else if (x.resi < root->info.resi) {
        insertBST(root->left, x);
    } else if (x.resi > root->info.resi) {
        insertBST(root->right, x);
    }
}

adrBST searchBST(adrBST root, const string &key) {
    adrBST hasil;
    if (root == nullptr) {
        hasil = nullptr;
    } else if (key == root->info.resi) {
        hasil = root;
    } else if (key < root->info.resi) {
        hasil = searchBST(root->left, key);
    } else {
        hasil = searchBST(root->right, key);
    }
    return hasil;
}

adrBST nodeMin(adrBST root) {
    adrBST N = root;
    if (N != nullptr) {
        while (N->left != nullptr) {
            N = N->left;
        }
    }
    return N;
}

adrBST nodeMax(adrBST root) {
    adrBST N = root;
    if (N != nullptr) {
        while (N->right != nullptr) {
            N = N->right;
        }
    }
    return N;
}

void deleteBST(adrBST &root, const string &key) {
    adrBST temp;
    adrBST pengganti;
    if (root != nullptr) {
        if (key < root->info.resi) {
            deleteBST(root->left, key);
        } else if (key > root->info.resi) {
            deleteBST(root->right, key);
        } else {
            if (root->left == nullptr && root->right == nullptr) {
                 delete root;
                 root = nullptr;
            } else if (root->left == nullptr) {
                 temp = root;
                 root = root->right;
                 delete temp;
            } else if (root->right == nullptr) {
                 temp = root;
                 root = root->left;
                 delete temp;
            } else {
                 pengganti = nodeMin(root->right);
                 root->info = pengganti->info;
                 deleteBST(root->right, pengganti->info.resi);
            }
        }
    }
}

void inOrder(adrBST root) {
    if (root != nullptr) {
        inOrder(root->left);
        cout << root->info.resi << " ";
        inOrder(root->right);
    }
}

void preOrder(adrBST root) {
    if (root != nullptr) {
        cout << root->info.resi << " ";
        preOrder(root->left);
        preOrder(root->right);
    }
}

void postOrder(adrBST root) {
    if (root != nullptr) {
        postOrder(root->left);
        postOrder(root->right);
        cout << root->info.resi << " ";
    }
}

int tinggiBST(adrBST root) {
    int t, a, b;
    if (root == nullptr) {
        t = 0;
    } else {
        a = tinggiBST(root->left);
        b = tinggiBST(root->right);
        if (a > b) {
             t = 1 + a;
        } else {
             t = 1 + b;
        }
    }
    return t;
}

int jumlahNodeBST(adrBST root) {
    int n;
    if (root == nullptr) {
        n = 0;
    } else {
        n = 1 + jumlahNodeBST(root->left) + jumlahNodeBST(root->right);
    }
    return n;
}

void tampilInfoBST(adrBST root) {
    if (root == nullptr) {
        cout << "BST kosong." << endl;
    } else {
        cout << "Minimum     : " << nodeMin(root)->info.resi << endl;
        cout << "Maksimum    : " << nodeMax(root)->info.resi << endl;
        cout << "Tinggi      : " << tinggiBST(root) << endl;
        cout << "Jumlah node : " << jumlahNodeBST(root) << endl;
    }
}

void lacakPaket(adrBST root, const ListKurir &L, const string &resi) {
    adrBST N = searchBST(root, resi);
    adrKurir K;
    if (N == nullptr) {
        cout << "Nomor resi tidak ditemukan." << endl;
    } else {
        cout << "Resi    : " << N->info.resi << endl;
        cout << "Status : " << N->info.status << endl;
        if (N->info.paket != nullptr) {
             cout << "Penerima : " << N->info.paket->info.penerima << endl;
             cout << "Alamat   : " << N->info.paket->info.alamat << endl;
             cout << "Berat    : " << N->info.paket->info.berat << " kg" << endl;
        }
        K = cariKurir(L, N->info.idKurir);
        if (K != nullptr) {
             cout << "Kurir    : " << K->info.nama << " [" << K->info.id << "]"
                  << " - Wilayah " << K->info.wilayah << endl;
        } else {
             cout << "Kurir    : " << N->info.idKurir << endl;
        }
    }
}

void ubahStatusPaket(ListKurir &L, adrBST &root, const string &resi, const string &statusBaru) {
    adrBST N = searchBST(root, resi);
    adrKurir K;
    adrPaket P;
    if (N == nullptr) {
        cout << "Nomor resi tidak ditemukan." << endl;
    } else if (N->info.paket == nullptr) {
        cout << "Paket sudah diterima, status tidak dapat diubah." << endl;
    } else if (statusBaru != "diproses" && statusBaru != "dikirim" && statusBaru != "diterima") {
        cout << "Status tidak valid." << endl;
    } else {
        K = cariKurir(L, N->info.idKurir);
        if (K == nullptr) {
             cout << "Paket belum memiliki kurir." << endl;
        } else {
             N->info.status = statusBaru;
             N->info.paket->info.status = statusBaru;
             if (statusBaru == "diterima") {
                 hapusPaketDariList(K->paket, resi, P);
                 K->info.jumlahTerkirim++;
                 N->info.paket = nullptr;
                 delete P;
                 cout << "Paket diterima dan dihapus dari daftar kurir." << endl;
             } else {
                 cout << "Status diubah menjadi " << statusBaru << "." << endl;
             }
        }
    }
}

void pindahkanPaket(ListKurir &L, adrBST &root, const string &idAsal, const string &idTujuan) {
    adrKurir A = cariKurir(L, idAsal);
    adrKurir B = cariKurir(L, idTujuan);
    adrPaket P;
    adrBST N;
    int n = 0;
    if (A == nullptr || B == nullptr) {
        cout << "Kurir asal/tujuan tidak ditemukan." << endl;
    } else if (A == B) {
        cout << "Kurir asal dan tujuan sama." << endl;
    } else if (A->info.wilayah != B->info.wilayah) {
        cout << "Wilayah kedua kurir berbeda, pemindahan dibatalkan." << endl;
    } else {
        while (A->paket.first != nullptr) {
             P = A->paket.first;
             A->paket.first = P->next;
             insertFirstPaket(B->paket, P);
             N = searchBST(root, P->info.resi);
             if (N != nullptr) {
                  N->info.idKurir = idTujuan;
             }
             n++;
        }
        cout << n << " paket dipindahkan dari " << idAsal << " ke " << idTujuan << "." << endl;
    }
}

float hitungTotalBerat(adrKurir K) {
    float total = 0;
    adrPaket P = K->paket.first;
    while (P != nullptr) {
        total = total + P->info.berat;
        P = P->next;
    }
    return total;
}

void kurirBeratTerbesar(const ListKurir &L) {
    adrKurir P = L.first;
    adrKurir maxK = nullptr;
    float maxB = -1;
    float b;
    while (P != nullptr) {
        b = hitungTotalBerat(P);
        if (b > maxB) {
             maxB = b;
             maxK = P;
        }
        P = P->next;
    }
    if (maxK == nullptr) {
        cout << "Belum ada kurir." << endl;
    } else {
        cout << "Kurir dengan total berat terbesar: " << maxK->info.nama
              << " [" << maxK->info.id << "] = " << maxB << " kg ("
              << hitungPaketKurir(maxK) << " paket)" << endl;
    }
}

int estimasiOngkir(float berat) {
    int kg = (int)berat;
    if (berat > (float)kg) {
        kg++;
    }
    return kg * 10000;
}

void rekapKinerjaKurir(const ListKurir &L) {
    adrKurir K = L.first;
    if (K == nullptr) {
        cout << "Belum ada kurir." << endl;
    }
    while (K != nullptr) {
        cout << K->info.id << " | " << K->info.nama
             << " | Terkirim: " << K->info.jumlahTerkirim
             << " | Sedang dibawa: " << hitungPaketKurir(K) << endl;
        K = K->next;
    }
}
