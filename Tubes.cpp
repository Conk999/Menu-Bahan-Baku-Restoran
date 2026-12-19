#include "Tubes.h"
#include <iostream>

// ==================== A. PEMBENTUKAN LIST & ELEMEN ====================

void createListParent(listParent &Lp) {
    Lp.first = nullptr;
}

void createListChild(listChild &Lc) {
    Lc.first = nullptr;
}

void createListRelasi(listRelasi &Lr) {
    Lr.first = nullptr;
}

adrParent createElmParent(int nomorMenu, string namaMenu, string kategori, int hargaMenu) {
    adrParent p = new elmParent;
    p->info.nomorMenu = nomorMenu;
    p->info.namaMenu = namaMenu;
    p->info.kategori = kategori;
    p->info.hargaMenu = hargaMenu;
    p->next = nullptr;
    return p;
}

adrChild createElmChild(string idBahan, string namaBahan, string satuan, int stok, string tanggalExpired, int hargaBeli) {
    adrChild p = new elmChild;
    p->info.idBahan = idBahan;
    p->info.namaBahan = namaBahan;
    p->info.satuan = satuan;
    p->info.stok = stok;
    p->info.tanggalExpired = tanggalExpired;
    p->info.hargaBeli = hargaBeli;
    p->next = nullptr;
    return p;
}

adrRelasi createElmRelasi(string takaran, int jumlah) {
    adrRelasi p = new elmRelasi;
    p->info.takaran = takaran;
    p->info.jumlah = jumlah;
    p->next = nullptr;
    p->parent = nullptr;
    p->child = nullptr;
    return p;
}

void setRelasi(adrRelasi p, adrParent pr, adrChild ch) {
    if (p != nullptr) {
        p->parent = pr;
        p->child = ch;
    }
}

// ==================== B. PENAMBAHAN ELEMEN ====================

void addParent(listParent &Lp, adrParent p) {
    if (Lp.first == nullptr) {
        Lp.first = p;
    } else {
        adrParent q = Lp.first;
        while (q->next != nullptr) {
            q = q->next;
        }
        q->next = p;
    }
}

void addChild(listChild &Lc, adrChild p) {
    if (Lc.first == nullptr) {
        Lc.first = p;
    } else {
        adrChild q = Lc.first;
        while (q->next != nullptr) {
            q = q->next;
        }
        q->next = p;
    }
}

void addRelasi(listRelasi &Lr, adrRelasi p) {
    // Insert after relasi terakhir milik parent yang sama (insert first bila belum punya relasi)
    if (Lr.first == nullptr) {
        Lr.first = p;
    } else {
        adrRelasi q = Lr.first;
        adrRelasi lastSame = nullptr;
        while (q != nullptr) {
            if (q->parent == p->parent) {
                lastSame = q;
            }
            q = q->next;
        }
        if (lastSame == nullptr) {
            p->next = Lr.first;
            Lr.first = p;
        } else {
            p->next = lastSame->next;
            lastSame->next = p;
        }
    }
}

// ==================== C. PENGHAPUSAN ELEMEN ====================

void deleteParent(listParent &Lp, listRelasi &Lr, int nomorMenu, adrParent &p) {
    adrParent curr = Lp.first;
    adrParent prev = nullptr;
    bool found = false;

    while (curr != nullptr && !found) {
        if (curr->info.nomorMenu == nomorMenu) {
            found = true;
        } else {
            prev = curr;
            curr = curr->next;
        }
    }

    if (!found) {
        p = nullptr;
    } else {
        p = curr;
        // Lepas dan hapus seluruh relasi milik parent p dari Lr
        adrRelasi rCurr = Lr.first;
        adrRelasi rPrev = nullptr;
        while (rCurr != nullptr) {
            if (rCurr->parent == p) {
                adrRelasi rDel = rCurr;
                if (rPrev == nullptr) {
                    Lr.first = rCurr->next;
                    rCurr = Lr.first;
                } else {
                    rPrev->next = rCurr->next;
                    rCurr = rPrev->next;
                }
                delete rDel;
            } else {
                rPrev = rCurr;
                rCurr = rCurr->next;
            }
        }

        // Lepas parent p dari Lp
        if (prev == nullptr) {
            Lp.first = p->next;
        } else {
            prev->next = p->next;
        }
        p->next = nullptr;
    }
}

void deleteChild(listChild &Lc, listRelasi &Lr, string idBahan, adrChild &p) {
    adrChild curr = Lc.first;
    adrChild prev = nullptr;
    bool found = false;

    while (curr != nullptr && !found) {
        if (curr->info.idBahan == idBahan) {
            found = true;
        } else {
            prev = curr;
            curr = curr->next;
        }
    }

    if (!found) {
        p = nullptr;
    } else {
        p = curr;
        // Lepas dan hapus seluruh relasi milik child p dari Lr
        adrRelasi rCurr = Lr.first;
        adrRelasi rPrev = nullptr;
        while (rCurr != nullptr) {
            if (rCurr->child == p) {
                adrRelasi rDel = rCurr;
                if (rPrev == nullptr) {
                    Lr.first = rCurr->next;
                    rCurr = Lr.first;
                } else {
                    rPrev->next = rCurr->next;
                    rCurr = rPrev->next;
                }
                delete rDel;
            } else {
                rPrev = rCurr;
                rCurr = rCurr->next;
            }
        }

        // Lepas child p dari Lc
        if (prev == nullptr) {
            Lc.first = p->next;
        } else {
            prev->next = p->next;
        }
        p->next = nullptr;
    }
}

void deleteRelasi(listRelasi &Lr, adrParent pr, adrChild ch, adrRelasi &r) {
    adrRelasi curr = Lr.first;
    adrRelasi prev = nullptr;
    bool found = false;

    while (curr != nullptr && !found) {
        if (curr->parent == pr && curr->child == ch) {
            found = true;
        } else {
            prev = curr;
            curr = curr->next;
        }
    }

    if (!found) {
        r = nullptr;
    } else {
        r = curr;
        if (prev == nullptr) {
            Lr.first = r->next;
        } else {
            prev->next = r->next;
        }
        r->next = nullptr;
        r->parent = nullptr;
        r->child = nullptr;
    }
}

// ==================== D. PENCARIAN & PENGECEKAN RELASI ====================

adrParent findParent(listParent Lp, int nomorMenu) {
    adrParent p = Lp.first;
    adrParent found = nullptr;
    while (p != nullptr && found == nullptr) {
        if (p->info.nomorMenu == nomorMenu) {
            found = p;
        } else {
            p = p->next;
        }
    }
    return found;
}

adrChild findChild(listChild Lc, string idBahan) {
    adrChild p = Lc.first;
    adrChild found = nullptr;
    while (p != nullptr && found == nullptr) {
        if (p->info.idBahan == idBahan) {
            found = p;
        } else {
            p = p->next;
        }
    }
    return found;
}

adrRelasi findRelasi(listRelasi Lr, adrParent pr, adrChild ch) {
    adrRelasi r = Lr.first;
    adrRelasi found = nullptr;
    while (r != nullptr && found == nullptr) {
        if (r->parent == pr && r->child == ch) {
            found = r;
        } else {
            r = r->next;
        }
    }
    return found;
}

bool cekRelasi(listRelasi Lr, adrParent pr, adrChild ch) {
    return findRelasi(Lr, pr, ch) != nullptr;
}

// ==================== E. PENAMPILAN & PENGHITUNGAN ====================

void showAllParent(listParent Lp, listRelasi Lr) {
    if (Lp.first == nullptr) {
        cout << "Data menu kosong." << endl;
    } else {
        adrParent p = Lp.first;
        while (p != nullptr) {
            cout << "----------------------------------------" << endl;
            cout << "No. Menu    : " << p->info.nomorMenu << endl;
            cout << "Nama Menu   : " << p->info.namaMenu << endl;
            cout << "Kategori    : " << p->info.kategori << endl;
            cout << "Harga Jual  : Rp" << p->info.hargaMenu << endl;
            cout << "Biaya Bahan : Rp" << hitungHargaMenu(Lr, p) << endl;
            cout << "Komposisi Bahan:" << endl;

            adrRelasi r = Lr.first;
            bool adaBahan = false;
            while (r != nullptr) {
                if (r->parent == p && r->child != nullptr) {
                    cout << "  - [" << r->child->info.idBahan << "] "
                         << r->child->info.namaBahan << " : "
                         << r->info.jumlah << " " << r->info.takaran
                         << " (Stok: " << r->child->info.stok << " " << r->child->info.satuan << ")" << endl;
                    adaBahan = true;
                }
                r = r->next;
            }
            if (!adaBahan) {
                cout << "  (Belum ada bahan baku yang direlasikan)" << endl;
            }
            p = p->next;
        }
        cout << "----------------------------------------" << endl;
    }
}

void showAllChild(listChild Lc, listRelasi Lr) {
    if (Lc.first == nullptr) {
        cout << "Data bahan baku kosong." << endl;
    } else {
        adrChild c = Lc.first;
        while (c != nullptr) {
            cout << "----------------------------------------" << endl;
            cout << "ID Bahan    : " << c->info.idBahan << endl;
            cout << "Nama Bahan  : " << c->info.namaBahan << endl;
            cout << "Stok        : " << c->info.stok << " " << c->info.satuan << endl;
            cout << "Harga Beli  : Rp" << c->info.hargaBeli << " / " << c->info.satuan << endl;
            cout << "Tgl Expired : " << c->info.tanggalExpired << endl;
            cout << "Dipakai pada Menu:" << endl;

            adrRelasi r = Lr.first;
            bool dipakai = false;
            while (r != nullptr) {
                if (r->child == c && r->parent != nullptr) {
                    cout << "  - [" << r->parent->info.nomorMenu << "] "
                         << r->parent->info.namaMenu << " ("
                         << r->info.jumlah << " " << r->info.takaran << ")" << endl;
                    dipakai = true;
                }
                r = r->next;
            }
            if (!dipakai) {
                cout << "  (Belum dipakai di menu manapun)" << endl;
            }
            c = c->next;
        }
        cout << "----------------------------------------" << endl;
    }
}

int countChild(listRelasi Lr, adrParent pr) {
    int count = 0;
    adrRelasi r = Lr.first;
    while (r != nullptr) {
        if (r->parent == pr) {
            count++;
        }
        r = r->next;
    }
    return count;
}

int countParent(listRelasi Lr, adrChild ch) {
    int count = 0;
    adrRelasi r = Lr.first;
    while (r != nullptr) {
        if (r->child == ch) {
            count++;
        }
        r = r->next;
    }
    return count;
}

// ==================== F. BINARY SEARCH TREE (REKURSIF) ====================

void createBST(BST &T) {
    T.root = nullptr;
}

adrBST createNodeBST(string namaMenu, adrParent menu) {
    adrBST p = new nodeBST;
    p->info.namaMenu = namaMenu;
    p->info.jumlahTerjual = 0;
    p->info.menu = menu;
    p->left = nullptr;
    p->right = nullptr;
    return p;
}

void insertBST(adrBST &root, adrBST p) {
    if (root == nullptr) {
        root = p;
    } else if (p->info.namaMenu < root->info.namaMenu) {
        insertBST(root->left, p);
    } else if (p->info.namaMenu > root->info.namaMenu) {
        insertBST(root->right, p);
    }
}

adrBST searchBST(adrBST root, string namaMenu) {
    if (root == nullptr) {
        return nullptr;
    } else if (namaMenu == root->info.namaMenu) {
        return root;
    } else if (namaMenu < root->info.namaMenu) {
        return searchBST(root->left, namaMenu);
    } else {
        return searchBST(root->right, namaMenu);
    }
}

void deleteBST(adrBST &root, string namaMenu) {
    if (root != nullptr) {
        if (namaMenu < root->info.namaMenu) {
            deleteBST(root->left, namaMenu);
        } else if (namaMenu > root->info.namaMenu) {
            deleteBST(root->right, namaMenu);
        } else {
            // Node ditemukan
            if (root->left == nullptr && root->right == nullptr) {
                // Kasus 1: Daun
                delete root;
                root = nullptr;
            } else if (root->left == nullptr) {
                // Kasus 2a: Satu anak kanan
                adrBST temp = root;
                root = root->right;
                delete temp;
            } else if (root->right == nullptr) {
                // Kasus 2b: Satu anak kiri
                adrBST temp = root;
                root = root->left;
                delete temp;
            } else {
                // Kasus 3: Dua anak (diganti node minimum subpohon kanan)
                adrBST pengganti = minBST(root->right);
                root->info = pengganti->info;
                deleteBST(root->right, pengganti->info.namaMenu);
            }
        }
    }
}

void inOrder(adrBST root) {
    if (root != nullptr) {
        inOrder(root->left);
        cout << "  - " << root->info.namaMenu << " (Terjual: " << root->info.jumlahTerjual << " porsi)" << endl;
        inOrder(root->right);
    }
}

void preOrder(adrBST root) {
    if (root != nullptr) {
        cout << "  - " << root->info.namaMenu << " (Terjual: " << root->info.jumlahTerjual << " porsi)" << endl;
        preOrder(root->left);
        preOrder(root->right);
    }
}

void postOrder(adrBST root) {
    if (root != nullptr) {
        postOrder(root->left);
        postOrder(root->right);
        cout << "  - " << root->info.namaMenu << " (Terjual: " << root->info.jumlahTerjual << " porsi)" << endl;
    }
}

adrBST minBST(adrBST root) {
    if (root == nullptr || root->left == nullptr) {
        return root;
    } else {
        return minBST(root->left);
    }
}

adrBST maxBST(adrBST root) {
    if (root == nullptr || root->right == nullptr) {
        return root;
    } else {
        return maxBST(root->right);
    }
}

int heightBST(adrBST root) {
    if (root == nullptr) {
        return 0;
    } else {
        int kiri = heightBST(root->left);
        int kanan = heightBST(root->right);
        if (kiri > kanan) {
            return kiri + 1;
        } else {
            return kanan + 1;
        }
    }
}

int countNodeBST(adrBST root) {
    if (root == nullptr) {
        return 0;
    } else {
        return 1 + countNodeBST(root->left) + countNodeBST(root->right);
    }
}

// ==================== G. FUNGSIONALITAS KHUSUS & TAMBAHAN ====================

int hitungHargaMenu(listRelasi Lr, adrParent pr) {
    int total = 0;
    adrRelasi r = Lr.first;
    while (r != nullptr) {
        if (r->parent == pr && r->child != nullptr) {
            total += (r->info.jumlah * r->child->info.hargaBeli);
        }
        r = r->next;
    }
    return total;
}

bool cekStokMenu(listRelasi Lr, adrParent pr) {
    bool cukup = true;
    adrRelasi r = Lr.first;
    while (r != nullptr) {
        if (r->parent == pr && r->child != nullptr) {
            if (r->child->info.stok < r->info.jumlah) {
                cukup = false;
            }
        }
        r = r->next;
    }
    return cukup;
}

void jualMenu(adrBST root, listRelasi Lr, string namaMenu, bool &berhasil) {
    berhasil = false;
    adrBST node = searchBST(root, namaMenu);

    if (node == nullptr || node->info.menu == nullptr) {
        cout << "Transaksi gagal: Menu \"" << namaMenu << "\" tidak ditemukan." << endl;
    } else {
        adrParent pr = node->info.menu;
        if (!cekStokMenu(Lr, pr)) {
            cout << "Transaksi ditolak: Stok bahan baku tidak mencukupi untuk \"" << namaMenu << "\"." << endl;
            cout << "Bahan yang kurang:" << endl;
            adrRelasi r = Lr.first;
            while (r != nullptr) {
                if (r->parent == pr && r->child != nullptr) {
                    if (r->child->info.stok < r->info.jumlah) {
                        cout << "  - " << r->child->info.namaBahan
                             << " (Butuh: " << r->info.jumlah << " " << r->info.takaran
                             << ", Tersedia: " << r->child->info.stok << " " << r->child->info.satuan << ")" << endl;
                    }
                }
                r = r->next;
            }
        } else {
            adrRelasi r = Lr.first;
            while (r != nullptr) {
                if (r->parent == pr && r->child != nullptr) {
                    r->child->info.stok -= r->info.jumlah;
                }
                r = r->next;
            }
            node->info.jumlahTerjual++;
            berhasil = true;
        }
    }
}

void showMenuHabis(listParent Lp, listRelasi Lr) {
    if (Lp.first == nullptr) {
        cout << "Data menu kosong." << endl;
    } else {
        adrParent p = Lp.first;
        bool adaHabis = false;
        while (p != nullptr) {
            if (!cekStokMenu(Lr, p)) {
                adaHabis = true;
                cout << "Menu Habis / Tidak Dapat Dipesan: [" << p->info.nomorMenu << "] " << p->info.namaMenu << endl;
                adrRelasi r = Lr.first;
                while (r != nullptr) {
                    if (r->parent == p && r->child != nullptr) {
                        if (r->child->info.stok < r->info.jumlah) {
                            cout << "  - Kurang: " << r->child->info.namaBahan
                                 << " (Butuh " << r->info.jumlah << " " << r->info.takaran
                                 << ", Sisa " << r->child->info.stok << " " << r->child->info.satuan << ")" << endl;
                        }
                    }
                    r = r->next;
                }
            }
            p = p->next;
        }
        if (!adaHabis) {
            cout << "Semua menu tersedia dan dapat dipesan." << endl;
        }
    }
}

void cariTerlaris(adrBST root, adrBST &terlaris) {
    if (root != nullptr) {
        if (terlaris == nullptr || root->info.jumlahTerjual > terlaris->info.jumlahTerjual) {
            terlaris = root;
        }
        cariTerlaris(root->left, terlaris);
        cariTerlaris(root->right, terlaris);
    }
}

void showMenuTerlaris(adrBST root) {
    adrBST terlaris = nullptr;
    cariTerlaris(root, terlaris);
    if (terlaris == nullptr || terlaris->info.jumlahTerjual == 0) {
        cout << "Belum ada penjualan menu." << endl;
    } else {
        cout << "Menu Paling Terlaris: " << terlaris->info.namaMenu
             << " (" << terlaris->info.jumlahTerjual << " porsi terjual)" << endl;
    }
}

void showStokMinimum(listChild Lc, int batas) {
    if (Lc.first == nullptr) {
        cout << "Data bahan baku kosong." << endl;
    } else {
        adrChild c = Lc.first;
        bool adaWarning = false;
        while (c != nullptr) {
            if (c->info.stok < batas) {
                adaWarning = true;
                cout << "  [PERINGATAN] [" << c->info.idBahan << "] " << c->info.namaBahan
                     << " -> Sisa stok: " << c->info.stok << " " << c->info.satuan
                     << " (Batas min: " << batas << ")" << endl;
            }
            c = c->next;
        }
        if (!adaWarning) {
            cout << "Semua stok bahan baku aman (>= " << batas << ")." << endl;
        }
    }
}
