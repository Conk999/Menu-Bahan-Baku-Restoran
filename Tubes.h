#ifndef TUBES_H_INCLUDED
#define TUBES_H_INCLUDED

#include <iostream>
#include <string>

using namespace std;

// ==================== DEFINISI TIPE MLL-02 ====================
typedef struct elmParent *adrParent;
typedef struct elmRelasi *adrRelasi;
typedef struct elmChild *adrChild;

struct infotypeParent {
    int nomorMenu;
    string namaMenu;
    string kategori;
    int hargaMenu;
};

struct infotypeChild {
    string idBahan;
    string namaBahan;
    string satuan;
    int stok;
    string tanggalExpired;
    int hargaBeli;
};

struct infotypeRelasi {
    string takaran;
    int jumlah;
};

struct elmParent {
    infotypeParent info;
    adrParent next;
};

struct elmChild {
    infotypeChild info;
    adrChild next;
};

struct elmRelasi {
    infotypeRelasi info;
    adrRelasi next;
    adrParent parent;
    adrChild child;
};

struct listParent {
    adrParent first;
};

struct listChild {
    adrChild first;
};

struct listRelasi {
    adrRelasi first;
};

// ==================== DEFINISI TIPE BST ====================
typedef struct nodeBST *adrBST;

struct infotypeBST {
    string namaMenu;      // key pencarian
    int jumlahTerjual;    // untuk fitur menu terlaris
    adrParent menu;       // alamat menu pada list parent
};

struct nodeBST {
    infotypeBST info;
    adrBST left;
    adrBST right;
};

struct BST {
    adrBST root;
};

// ==================== A. PEMBENTUKAN LIST & ELEMEN ====================
// I.S. List belum terdefinisi
// F.S. List kosong terbentuk dengan first = nullptr
void createListParent(listParent &Lp);
void createListChild(listChild &Lc);
void createListRelasi(listRelasi &Lr);

// I.S. Data menu diterima
// F.S. Elemen parent baru terbentuk dengan next = nullptr dan alamatnya dikembalikan
adrParent createElmParent(int nomorMenu, string namaMenu, string kategori, int hargaMenu);

// I.S. Data bahan diterima
// F.S. Elemen child baru terbentuk dengan next = nullptr dan alamatnya dikembalikan
adrChild createElmChild(string idBahan, string namaBahan, string satuan, int stok, string tanggalExpired, int hargaBeli);

// I.S. Data resep diterima
// F.S. Elemen relasi baru terbentuk dengan next, parent, dan child = nullptr, alamatnya dikembalikan
adrRelasi createElmRelasi(string takaran, int jumlah);

// I.S. p hasil createElmRelasi, pr dan ch alamat valid
// F.S. p->parent = pr dan p->child = ch
void setRelasi(adrRelasi p, adrParent pr, adrChild ch);

// ==================== B. PENAMBAHAN ELEMEN ====================
// I.S. Lp boleh kosong, p sudah terbentuk
// F.S. p menjadi elemen terakhir Lp (insert last)
void addParent(listParent &Lp, adrParent p);

// I.S. Lc boleh kosong, p sudah terbentuk
// F.S. p menjadi elemen pertama Lc (insert first)
void addChild(listChild &Lc, adrChild p);

// I.S. Lr boleh kosong, p sudah terbentuk dan parent serta child-nya sudah terisi
// F.S. p disisipkan setelah relasi terakhir milik parent yang sama, atau menjadi elemen pertama bila parent belum punya relasi
void addRelasi(listRelasi &Lr, adrRelasi p);

// ==================== C. PENGHAPUSAN ELEMEN ====================
// I.S. Lp boleh kosong
// F.S. Bila ditemukan, parent dan seluruh relasinya dilepas dari list dan p berisi alamat parent tersebut; bila tidak, p = nullptr
void deleteParent(listParent &Lp, listRelasi &Lr, int nomorMenu, adrParent &p);

// I.S. Lc boleh kosong
// F.S. Bila ditemukan, child dan seluruh relasinya dilepas dari list dan p berisi alamat child tersebut; bila tidak, p = nullptr
void deleteChild(listChild &Lc, listRelasi &Lr, string idBahan, adrChild &p);

// I.S. Lr boleh kosong
// F.S. Bila relasi pr-ch ditemukan, relasi dilepas dari Lr dan r berisi alamatnya; bila tidak, r = nullptr
void deleteRelasi(listRelasi &Lr, adrParent pr, adrChild ch, adrRelasi &r);

// ==================== D. PENCARIAN & PENGECEKAN RELASI ====================
// I.S. Lp boleh kosong
// F.S. Mengembalikan alamat parent dengan nomorMenu tersebut bila ditemukan, nullptr bila tidak
adrParent findParent(listParent Lp, int nomorMenu);

// I.S. Lc boleh kosong
// F.S. Mengembalikan alamat child dengan idBahan tersebut bila ditemukan, nullptr bila tidak
adrChild findChild(listChild Lc, string idBahan);

// I.S. Lr boleh kosong
// F.S. Mengembalikan alamat relasi antara pr dan ch, nullptr bila tidak ada
adrRelasi findRelasi(listRelasi Lr, adrParent pr, adrChild ch);

// I.S. Lr boleh kosong
// F.S. Mengembalikan true bila pr dan ch berelasi, false bila tidak
bool cekRelasi(listRelasi Lr, adrParent pr, adrChild ch);

// ==================== E. PENAMPILAN & PENGHITUNGAN ====================
// I.S. Lp boleh kosong
// F.S. Seluruh menu tampil beserta bahan, takaran, dan jumlahnya; tampil pesan bila data kosong
void showAllParent(listParent Lp, listRelasi Lr);

// I.S. Lc boleh kosong
// F.S. Seluruh bahan tampil beserta menu yang memakainya; tampil pesan bila data kosong
void showAllChild(listChild Lc, listRelasi Lr);

// I.S. Lr boleh kosong, pr valid
// F.S. Mengembalikan banyaknya child yang berelasi dengan pr
int countChild(listRelasi Lr, adrParent pr);

// I.S. Lr boleh kosong, ch valid
// F.S. Mengembalikan banyaknya parent yang berelasi dengan ch
int countParent(listRelasi Lr, adrChild ch);

// ==================== F. BINARY SEARCH TREE (REKURSIF) ====================
// I.S. BST belum terdefinisi
// F.S. BST kosong terbentuk dengan root = nullptr
void createBST(BST &T);

// I.S. Nama menu dan alamat menu diterima
// F.S. Node baru terbentuk dengan jumlahTerjual = 0, left dan right = nullptr, alamatnya dikembalikan
adrBST createNodeBST(string namaMenu, adrParent menu);

// I.S. root boleh kosong, p sudah terbentuk
// F.S. p masuk ke posisi sesuai key namaMenu; bila nama sudah ada, p tidak dimasukkan
void insertBST(adrBST &root, adrBST p);

// I.S. root boleh kosong
// F.S. Mengembalikan alamat node dengan key namaMenu tersebut, nullptr bila tidak ada
adrBST searchBST(adrBST root, string namaMenu);

// I.S. root boleh kosong
// F.S. Node dengan key namaMenu terhapus dengan mempertahankan sifat BST
void deleteBST(adrBST &root, string namaMenu);

// I.S. root boleh kosong
// F.S. Seluruh node tampil sesuai urutan traversal (in-order / pre-order / post-order)
void inOrder(adrBST root);
void preOrder(adrBST root);
void postOrder(adrBST root);

// I.S. root tidak kosong
// F.S. Mengembalikan alamat node dengan key terkecil / terbesar
adrBST minBST(adrBST root);
adrBST maxBST(adrBST root);

// I.S. root boleh kosong
// F.S. Mengembalikan tinggi pohon (pohon kosong = 0, root berada di level 1)
int heightBST(adrBST root);

// I.S. root boleh kosong
// F.S. Mengembalikan jumlah node pada pohon
int countNodeBST(adrBST root);

// ==================== G. FUNGSIONALITAS KHUSUS & TAMBAHAN ====================
// I.S. pr valid, Lr boleh kosong
// F.S. Mengembalikan total biaya bahan satu porsi, yaitu jumlah dari (jumlah * hargaBeli) seluruh bahan milik pr
int hitungHargaMenu(listRelasi Lr, adrParent pr);

// I.S. pr valid, Lr boleh kosong
// F.S. Mengembalikan true bila stok seluruh bahan pr cukup untuk satu porsi, false bila ada yang kurang
bool cekStokMenu(listRelasi Lr, adrParent pr);

// I.S. root dan Lr boleh kosong
// F.S. Bila menu ditemukan dan stok cukup, stok setiap bahan berkurang sebesar jumlah pada resep, jumlahTerjual bertambah 1, dan berhasil = true; bila tidak, data tidak berubah dan berhasil = false
void jualMenu(adrBST root, listRelasi Lr, string namaMenu, bool &berhasil);

// I.S. Lp boleh kosong
// F.S. Seluruh menu yang tidak dapat dibuat satu porsi tampil beserta bahan yang kurang; tampil pesan bila tidak ada
void showMenuHabis(listParent Lp, listRelasi Lr);

// I.S. root boleh kosong
// F.S. terlaris berisi alamat node dengan jumlahTerjual terbesar (nullptr bila pohon kosong)
void cariTerlaris(adrBST root, adrBST &terlaris);

// I.S. root boleh kosong
// F.S. Menu dengan jumlahTerjual terbanyak tampil; tampil pesan bila belum ada penjualan
void showMenuTerlaris(adrBST root);

// I.S. Lc boleh kosong
// F.S. Seluruh bahan dengan stok di bawah batas tampil sebagai peringatan
void showStokMinimum(listChild Lc, int batas);

#endif // TUBES_H_INCLUDED