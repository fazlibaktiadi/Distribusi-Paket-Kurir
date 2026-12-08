#ifndef KURIR_H_INCLUDED
#define KURIR_H_INCLUDED

#include <iostream>
using namespace std;

struct Paket {
    string resi;
    string penerima;
    string alamat;
    float berat;
    string status;
};
typedef struct ElmPaket *adrPaket;
struct ElmPaket {
    Paket    info;
    adrPaket next;
};
struct ListPaket {
    adrPaket first;
};

struct Kurir {
    string id;
    string nama;
    string wilayah;
    int    jumlahTerkirim;
};
typedef struct ElmKurir *adrKurir;
struct ElmKurir {
    Kurir      info;
    ListPaket paket;
    adrKurir next;
};
struct ListKurir {
    adrKurir first;
};

struct InfoResi {
    string   resi;
    string   idKurir;
    adrPaket paket;
    string   status;
};
typedef struct NodeBST *adrBST;
struct NodeBST {
    InfoResi info;
    adrBST   left;
    adrBST   right;
};

void     createListKurir(ListKurir &L);
void     createListPaket(ListPaket &LP);
adrKurir createNodeKurir(const string &id, const string &nama, const string &wilayah);
adrPaket createNodePaket(const string &resi, const string &penerima,
                         const string &alamat, float berat);
void     insertLastKurir(ListKurir &L, adrKurir P);
void     insertFirstPaket(ListPaket &LP, adrPaket P);
void     hapusPaketDariList(ListPaket &LP, const string &resi, adrPaket &hasil);

void tambahKurir(ListKurir &L, const string &id, const string &nama, const string &wilayah);
void tambahPaket(ListKurir &L, adrBST &root, const string &idKurir, const string &resi,
                 const string &penerima, const string &alamat, float berat);
void tambahRelasi(ListKurir &L, ListPaket &pool, adrBST &root,
                  const string &idKurir, const string &resi);

void hapusKurir(ListKurir &L, adrBST &root, const string &idKurir);
void hapusPaket(ListKurir &L, ListPaket &pool, adrBST &root, const string &resi);
void hapusRelasi(ListKurir &L, ListPaket &pool, adrBST &root,
                 const string &idKurir, const string &resi);

adrKurir cariKurir(const ListKurir &L, const string &id);
adrPaket cariPaket(const ListPaket &LP, const string &resi);
bool     cekRelasi(const ListKurir &L, const string &idKurir, const string &resi);

void tampilPaket(adrPaket P);
void tampilKurirBesertaPaket(const ListKurir &L, const ListPaket &pool);
void tampilPaketBesertaKurir(const ListKurir &L, const ListPaket &pool);
int   hitungPaketKurir(adrKurir K);
int   hitungKurirDariPaket(const ListKurir &L, const string &resi);

void   createBST(adrBST &root);
adrBST createNodeBST(const InfoResi &x);
void   insertBST(adrBST &root, const InfoResi &x);
adrBST searchBST(adrBST root, const string &key);
adrBST nodeMin(adrBST root);
adrBST nodeMax(adrBST root);
void   deleteBST(adrBST &root, const string &key);
void   inOrder(adrBST root);
void   preOrder(adrBST root);
void   postOrder(adrBST root);
int    tinggiBST(adrBST root);
int    jumlahNodeBST(adrBST root);
void   tampilInfoBST(adrBST root);

void lacakPaket(adrBST root, const ListKurir &L, const string &resi);
void ubahStatusPaket(ListKurir &L, adrBST &root, const string &resi, const string &statusBaru);
void pindahkanPaket(ListKurir &L, adrBST &root, const string &idAsal, const string &idTujuan);
float hitungTotalBerat(adrKurir K);
void kurirBeratTerbesar(const ListKurir &L);

int estimasiOngkir(float berat);
void rekapKinerjaKurir(const ListKurir &L);

#endif
