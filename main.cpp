#include "Tubes.h"
#include <iostream>

// ==================== HELPER TAMPIL DATA RINGKAS ====================

// I.S. Lp boleh kosong
// F.S. Daftar menu yang sudah ada tampil ringkas di layar
void tampilDaftarMenuRingkas(listParent Lp) {
    cout << "[Daftar Menu yang Sudah Ada]" << endl;
    if (Lp.first == nullptr) {
        cout << "  (Belum ada data menu)" << endl;
    } else {
        adrParent p = Lp.first;
        while (p != nullptr) {
            cout << "  - No." << p->info.nomorMenu << " | " << p->info.namaMenu
                 << " (" << p->info.kategori << ") - Rp" << p->info.hargaMenu << endl;
            p = p->next;
        }
    }
    cout << endl;
}

// I.S. Lc boleh kosong
// F.S. Daftar bahan baku yang sudah ada tampil ringkas di layar
void tampilDaftarBahanRingkas(listChild Lc) {
    cout << "[Daftar Bahan Baku yang Sudah Ada]" << endl;
    if (Lc.first == nullptr) {
        cout << "  (Belum ada data bahan baku)" << endl;
    } else {
        adrChild c = Lc.first;
        while (c != nullptr) {
            cout << "  - [" << c->info.idBahan << "] " << c->info.namaBahan
                 << " | Stok: " << c->info.stok << " " << c->info.satuan
                 << " | Harga Beli: Rp" << c->info.hargaBeli << "/" << c->info.satuan << endl;
            c = c->next;
        }
    }
    cout << endl;
}

// I.S. Lr boleh kosong
// F.S. Daftar resep/relasi yang sudah terdaftar tampil ringkas di layar
void tampilDaftarRelasiRingkas(listRelasi Lr) {
    cout << "[Daftar Resep / Relasi yang Sudah Ada]" << endl;
    if (Lr.first == nullptr) {
        cout << "  (Belum ada relasi resep)" << endl;
    } else {
        adrRelasi r = Lr.first;
        while (r != nullptr) {
            if (r->parent != nullptr && r->child != nullptr) {
                cout << "  - No." << r->parent->info.nomorMenu << " " << r->parent->info.namaMenu
                     << " <-> [" << r->child->info.idBahan << "] " << r->child->info.namaBahan
                     << " (" << r->info.jumlah << " " << r->info.takaran << ")" << endl;
            }
            r = r->next;
        }
    }
    cout << endl;
}

// ==================== INISIALISASI DUMMY DATA (5 MENU) ====================

// I.S. Lp, Lc, Lr, dan T dalam keadaan kosong
// F.S. Terisi 5 menu masakan, 9 bahan baku, dan 14 relasi resep awal
void initDummyData(listParent &Lp, listChild &Lc, listRelasi &Lr, BST &T) {
    adrParent p1 = createElmParent(1, "Nasi_Goreng", "Makanan", 25000);
    adrParent p2 = createElmParent(2, "Mie_Goreng", "Makanan", 22000);
    adrParent p3 = createElmParent(3, "Ayam_Bakar_Madu", "Makanan", 35000);
    adrParent p4 = createElmParent(4, "Omelet_Spesial", "Makanan", 18000);
    adrParent p5 = createElmParent(5, "Es_Teh_Manis", "Minuman", 8000);

    addParent(Lp, p1);
    addParent(Lp, p2);
    addParent(Lp, p3);
    addParent(Lp, p4);
    addParent(Lp, p5);

    insertBST(T.root, createNodeBST(p1->info.namaMenu, p1));
    insertBST(T.root, createNodeBST(p2->info.namaMenu, p2));
    insertBST(T.root, createNodeBST(p3->info.namaMenu, p3));
    insertBST(T.root, createNodeBST(p4->info.namaMenu, p4));
    insertBST(T.root, createNodeBST(p5->info.namaMenu, p5));

    adrChild b09 = createElmChild("B09", "Gula Pasir", "gram", 2000, "2027-05-10", 18);
    adrChild b08 = createElmChild("B08", "Teh Celup", "kantong", 100, "2027-08-20", 500);
    adrChild b07 = createElmChild("B07", "Susu Cair", "ml", 1000, "2026-12-20", 20);
    adrChild b06 = createElmChild("B06", "Madu", "ml", 500, "2027-06-15", 120);
    adrChild b05 = createElmChild("B05", "Daging Ayam", "gram", 3000, "2026-12-25", 35);
    adrChild b04 = createElmChild("B04", "Mie Basah", "gram", 4000, "2026-12-30", 12);
    adrChild b03 = createElmChild("B03", "Bawang Putih", "gram", 1000, "2026-12-30", 40);
    adrChild b02 = createElmChild("B02", "Telur", "butir", 30, "2026-12-30", 2500);
    adrChild b01 = createElmChild("B01", "Nasi", "gram", 5000, "2026-12-30", 15);

    addChild(Lc, b01);
    addChild(Lc, b02);
    addChild(Lc, b03);
    addChild(Lc, b04);
    addChild(Lc, b05);
    addChild(Lc, b06);
    addChild(Lc, b07);
    addChild(Lc, b08);
    addChild(Lc, b09);

    adrRelasi r;

    // Resep Nasi Goreng
    r = createElmRelasi("gram", 200); setRelasi(r, p1, b01); addRelasi(Lr, r);
    r = createElmRelasi("butir", 1);  setRelasi(r, p1, b02); addRelasi(Lr, r);
    r = createElmRelasi("gram", 10);  setRelasi(r, p1, b03); addRelasi(Lr, r);

    // Resep Mie Goreng
    r = createElmRelasi("gram", 150); setRelasi(r, p2, b04); addRelasi(Lr, r);
    r = createElmRelasi("butir", 1);  setRelasi(r, p2, b02); addRelasi(Lr, r);
    r = createElmRelasi("gram", 10);  setRelasi(r, p2, b03); addRelasi(Lr, r);

    // Resep Ayam Bakar Madu
    r = createElmRelasi("gram", 250); setRelasi(r, p3, b05); addRelasi(Lr, r);
    r = createElmRelasi("ml", 30);    setRelasi(r, p3, b06); addRelasi(Lr, r);
    r = createElmRelasi("gram", 15);  setRelasi(r, p3, b03); addRelasi(Lr, r);

    // Resep Omelet Spesial
    r = createElmRelasi("butir", 3);  setRelasi(r, p4, b02); addRelasi(Lr, r);
    r = createElmRelasi("ml", 50);    setRelasi(r, p4, b07); addRelasi(Lr, r);
    r = createElmRelasi("gram", 5);   setRelasi(r, p4, b03); addRelasi(Lr, r);

    // Resep Es Teh Manis
    r = createElmRelasi("kantong", 1); setRelasi(r, p5, b08); addRelasi(Lr, r);
    r = createElmRelasi("gram", 20);   setRelasi(r, p5, b09); addRelasi(Lr, r);
}

// ==================== SUBMENU 1: TAMBAH DATA ====================

// I.S. Lp, Lc, Lr, dan T sudah terdefinisi
// F.S. Data eksisting ditampilkan di atas, lalu data baru ditambahkan sesuai pilihan pengguna
void menuTambah(listParent &Lp, listChild &Lc, listRelasi &Lr, BST &T) {
    int sub = -1;

    while (sub != 0) {
        cout << "\n--- [1] TAMBAH DATA BARU ---" << endl;
        cout << "1. Tambah Menu Masakan (Parent + BST)" << endl;
        cout << "2. Tambah Bahan Baku (Child)" << endl;
        cout << "3. Tambah Resep / Relasi (Menu <-> Bahan Baku)" << endl;
        cout << "0. Kembali ke Menu Utama" << endl;
        cout << "Pilih: ";
        cin >> sub;
        cout << endl;

        if (sub == 1) {
            tampilDaftarMenuRingkas(Lp);

            int nomor, harga;
            string nama, kategori;
            cout << "--- Input Menu Baru ---" << endl;
            cout << "Nomor Menu   : ";
            cin >> nomor;
            cout << "Nama Menu    : ";
            cin >> nama;
            cout << "Kategori     : ";
            cin >> kategori;
            cout << "Harga Menu   : ";
            cin >> harga;

            if (findParent(Lp, nomor) != nullptr || searchBST(T.root, nama) != nullptr) {
                cout << "Gagal: Nomor menu atau nama menu sudah terdaftar (harus unik)." << endl;
            } else {
                adrParent p = createElmParent(nomor, nama, kategori, harga);
                addParent(Lp, p);
                adrBST node = createNodeBST(nama, p);
                insertBST(T.root, node);
                cout << "Menu \"" << nama << "\" berhasil ditambahkan ke MLL dan BST." << endl;
            }

        } else if (sub == 2) {
            tampilDaftarBahanRingkas(Lc);

            string id, nama, satuan, expired;
            int stok, hargaBeli;
            cout << "--- Input Bahan Baku Baru ---" << endl;
            cout << "ID Bahan         : ";
            cin >> id;
            cout << "Nama Bahan       : ";
            cin >> nama;
            cout << "Satuan           : ";
            cin >> satuan;
            cout << "Stok Awal        : ";
            cin >> stok;
            cout << "Tanggal Expired  : ";
            cin >> expired;
            cout << "Harga Beli       : ";
            cin >> hargaBeli;

            if (findChild(Lc, id) != nullptr) {
                cout << "Gagal: ID Bahan \"" << id << "\" sudah terdaftar." << endl;
            } else {
                adrChild c = createElmChild(id, nama, satuan, stok, expired, hargaBeli);
                addChild(Lc, c);
                cout << "Bahan baku \"" << nama << "\" berhasil ditambahkan." << endl;
            }

        } else if (sub == 3) {
            tampilDaftarMenuRingkas(Lp);
            tampilDaftarBahanRingkas(Lc);
            tampilDaftarRelasiRingkas(Lr);

            int nomor, jumlah;
            string id, takaran;
            cout << "--- Input Resep / Relasi Baru ---" << endl;
            cout << "Nomor Menu : ";
            cin >> nomor;
            cout << "ID Bahan   : ";
            cin >> id;

            adrParent pr = findParent(Lp, nomor);
            adrChild ch = findChild(Lc, id);

            if (pr == nullptr || ch == nullptr) {
                cout << "Gagal: Nomor menu atau ID bahan tidak ditemukan." << endl;
            } else if (cekRelasi(Lr, pr, ch)) {
                cout << "Gagal: Relasi antara menu dan bahan tersebut sudah ada." << endl;
            } else {
                cout << "Takaran (satuan resep, misal gram/butir): ";
                cin >> takaran;
                cout << "Jumlah pemakaian per porsi               : ";
                cin >> jumlah;


                adrRelasi r = createElmRelasi(takaran, jumlah);
                setRelasi(r, pr, ch);
                addRelasi(Lr, r);
                cout << "Resep berhasil ditambahkan (" << pr->info.namaMenu << " -> " << ch->info.namaBahan << ")." << endl;
            }

        } else if (sub != 0) {
            cout << "Pilihan tidak valid." << endl;
        }
    }
}

// ==================== SUBMENU 2: HAPUS DATA ====================

// I.S. Lp, Lc, Lr, dan T sudah terdefinisi
// F.S. Data (menu, bahan baku, atau relasi) terhapus sesuai pilihan pengguna
void menuHapus(listParent &Lp, listChild &Lc, listRelasi &Lr, BST &T) {
    int sub = -1;
    string dummy;

    while (sub != 0) {
        cout << "\n--- [2] HAPUS DATA ---" << endl;
        cout << "1. Hapus Menu Masakan (Parent + Relasi + BST)" << endl;
        cout << "2. Hapus Bahan Baku (Child + Relasi)" << endl;
        cout << "3. Hapus Resep / Relasi Tertentu" << endl;
        cout << "0. Kembali ke Menu Utama" << endl;
        cout << "Pilih: ";
        cin >> sub;
        cout << endl;

        if (sub == 1) {
            tampilDaftarMenuRingkas(Lp);
            int nomor;
            cout << "Masukkan Nomor Menu yang akan dihapus: ";
            cin >> nomor;

            adrParent p = nullptr;
            deleteParent(Lp, Lr, nomor, p);
            if (p == nullptr) {
                cout << "Menu dengan nomor " << nomor << " tidak ditemukan." << endl;
            } else {
                deleteBST(T.root, p->info.namaMenu);
                cout << "Menu \"" << p->info.namaMenu << "\" beserta relasi dan node BST-nya berhasil dihapus." << endl;
                delete p;
            }

        } else if (sub == 2) {
            tampilDaftarBahanRingkas(Lc);
            string id;
            cout << "Masukkan ID Bahan yang akan dihapus: ";
            getline(cin, id);

            adrChild c = nullptr;
            deleteChild(Lc, Lr, id, c);
            if (c == nullptr) {
                cout << "Bahan baku dengan ID \"" << id << "\" tidak ditemukan." << endl;
            } else {
                cout << "Bahan baku \"" << c->info.namaBahan << "\" beserta seluruh relasinya berhasil dihapus." << endl;
                delete c;
            }

        } else if (sub == 3) {
            tampilDaftarRelasiRingkas(Lr);
            int nomor;
            string id;
            cout << "Nomor Menu : ";
            cin >> nomor;
            cout << "ID Bahan   : ";
            cin >> id;
            adrParent pr = findParent(Lp, nomor);
            adrChild ch = findChild(Lc, id);
            if (pr == nullptr || ch == nullptr) {
                cout << "Menu atau bahan tidak ditemukan." << endl;
            } else {
                adrRelasi r = nullptr;
                deleteRelasi(Lr, pr, ch, r);
                if (r == nullptr) {
                    cout << "Relasi antara menu dan bahan tersebut tidak ditemukan." << endl;
                } else {
                    cout << "Relasi berhasil dihapus." << endl;
                    delete r;
                }
            }

        } else if (sub != 0) {
            cout << "Pilihan tidak valid." << endl;
        }
    }
}

// ==================== SUBMENU 3: TAMPILKAN & HITUNG MLL ====================

// I.S. Lp, Lc, dan Lr sudah terdefinisi
// F.S. Informasi relasi MLL tampil sesuai pilihan pengguna
void menuTampilMLL(listParent Lp, listChild Lc, listRelasi Lr) {
    int sub = -1;
    string dummy;

    while (sub != 0) {
        cout << "\n--- [3] TAMPILKAN & HITUNG DATA MLL ---" << endl;
        cout << "1. Tampilkan Semua Menu beserta Bahan Bakunya" << endl;
        cout << "2. Tampilkan Semua Bahan Baku beserta Menu Penggunanya" << endl;
        cout << "3. Cek Relasi antara Menu dan Bahan Baku" << endl;
        cout << "4. Hitung Jumlah Bahan pada Suatu Menu" << endl;
        cout << "5. Hitung Jumlah Menu yang Memakai Suatu Bahan" << endl;
        cout << "0. Kembali ke Menu Utama" << endl;
        cout << "Pilih: ";
        cin >> sub;
        cout << endl;

        if (sub == 1) {
            showAllParent(Lp, Lr);

        } else if (sub == 2) {
            showAllChild(Lc, Lr);

        } else if (sub == 3) {
            int nomor;
            string id;
            cout << "Nomor Menu : ";
            cin >> nomor;
            cout << "ID Bahan   : ";
            cin >> id;

            adrParent pr = findParent(Lp, nomor);
            adrChild ch = findChild(Lc, id);
            if (pr == nullptr || ch == nullptr) {
                cout << "Menu atau bahan tidak ditemukan." << endl;
            } else if (cekRelasi(Lr, pr, ch)) {
                adrRelasi r = findRelasi(Lr, pr, ch);
                cout << "BERELASI: " << pr->info.namaMenu << " menggunakan "
                     << r->info.jumlah << " " << r->info.takaran << " " << ch->info.namaBahan << "." << endl;
            } else {
                cout << "TIDAK BERELASI: " << pr->info.namaMenu << " tidak menggunakan " << ch->info.namaBahan << "." << endl;
            }

        } else if (sub == 4) {
            int nomor;
            cout << "Nomor Menu: ";
            cin >> nomor;
            adrParent pr = findParent(Lp, nomor);
            if (pr == nullptr) {
                cout << "Menu tidak ditemukan." << endl;
            } else {
                cout << "Menu \"" << pr->info.namaMenu << "\" memiliki " << countChild(Lr, pr) << " jenis bahan baku." << endl;
            }

        } else if (sub == 5) {
            string id;
            cout << "ID Bahan: ";
            cin >> id;
            adrChild ch = findChild(Lc, id);
            if (ch == nullptr) {
                cout << "Bahan baku tidak ditemukan." << endl;
            } else {
                cout << "Bahan \"" << ch->info.namaBahan << "\" dipakai oleh " << countParent(Lr, ch) << " menu." << endl;
            }

        } else if (sub != 0) {
            cout << "Pilihan tidak valid." << endl;
        }
    }
}

// ==================== SUBMENU 4: BINARY SEARCH TREE ====================

// I.S. T sudah terdefinisi
// F.S. Hasil pencarian atau traversal/informasi BST tampil sesuai pilihan pengguna
void menuBST(BST T) {
    int sub = -1;

    while (sub != 0) {
        cout << "\n--- [4] PENCARIAN & INFORMASI BST ---" << endl;
        cout << "1. Cari Menu berdasarkan Nama (Search BST)" << endl;
        cout << "2. Tampilkan Traversal (In-Order, Pre-Order, Post-Order)" << endl;
        cout << "3. Tampilkan Statistik Pohon (Jumlah Node, Tinggi, Min & Max)" << endl;
        cout << "0. Kembali ke Menu Utama" << endl;
        cout << "Pilih: ";
        cin >> sub;
        cout << endl;

        if (sub == 1) {
            string nama;
            cout << "Masukkan Nama Menu: ";
            cin >> nama;

            adrBST res = searchBST(T.root, nama);
            if (res == nullptr) {
                cout << "Menu \"" << nama << "\" tidak ditemukan di BST." << endl;
            } else {
                cout << "Ditemukan di BST:" << endl;
                cout << "  Nama Menu     : " << res->info.namaMenu << endl;
                cout << "  Nomor Menu    : " << res->info.menu->info.nomorMenu << endl;
                cout << "  Kategori      : " << res->info.menu->info.kategori << endl;
                cout << "  Harga Jual    : Rp" << res->info.menu->info.hargaMenu << endl;
                cout << "  Jumlah Terjual: " << res->info.jumlahTerjual << " porsi" << endl;
            }

        } else if (sub == 2) {
            if (T.root == nullptr) {
                cout << "BST kosong." << endl;
            } else {
                cout << "Traversal In-Order (Urut Alfabet):" << endl;
                inOrder(T.root);
                cout << "\nTraversal Pre-Order:" << endl;
                preOrder(T.root);
                cout << "\nTraversal Post-Order:" << endl;
                postOrder(T.root);
            }

        } else if (sub == 3) {
            if (T.root == nullptr) {
                cout << "BST kosong." << endl;
            } else {
                cout << "Jumlah Node             : " << countNodeBST(T.root) << endl;
                cout << "Tinggi Pohon            : " << heightBST(T.root) << endl;
                cout << "Menu Terkecil (Alfabet) : " << minBST(T.root)->info.namaMenu << endl;
                cout << "Menu Terbesar (Alfabet) : " << maxBST(T.root)->info.namaMenu << endl;
            }

        } else if (sub != 0) {
            cout << "Pilihan tidak valid." << endl;
        }
    }
}

// ==================== SUBMENU 5: TRANSAKSI & FITUR KHUSUS ====================

// I.S. Lp, Lc, Lr, dan T sudah terdefinisi
// F.S. Fitur operasional restoran dijalankan sesuai pilihan pengguna
void menuFiturKhusus(listParent Lp, listChild Lc, listRelasi Lr, BST T) {
    int sub = -1;
    string dummy;

    while (sub != 0) {
        cout << "\n--- [5] TRANSAKSI & ANALISIS RESTORAN ---" << endl;
        cout << "1. Transaksi Penjualan Menu (1 Porsi)" << endl;
        cout << "2. Hitung Harga Pokok (Biaya Bahan) per Porsi Menu" << endl;
        cout << "3. Cek Menu yang Habis / Tidak Dapat Dipesan" << endl;
        cout << "4. Tampilkan Menu Paling Sering Terjual" << endl;
        cout << "5. Peringatan Stok Bahan Baku di Bawah Batas Minimum" << endl;
        cout << "0. Kembali ke Menu Utama" << endl;
        cout << "Pilih: ";
        cin >> sub;
        cout << endl;

        if (sub == 1) {
            string nama;
            bool berhasil = false;
            cout << "Masukkan Nama Menu yang dipesan: ";
            cin >> nama;

            jualMenu(T.root, Lr, nama, berhasil);
            if (berhasil) {
                cout << "Transaksi berhasil! Stok bahan berkurang dan penjualan \"" << nama << "\" tercatat." << endl;
            }

        } else if (sub == 2) {
            int nomor;
            cout << "Masukkan Nomor Menu: ";
            cin >> nomor;

            adrParent pr = findParent(Lp, nomor);
            if (pr == nullptr) {
                cout << "Menu tidak ditemukan." << endl;
            } else {
                int modal = hitungHargaMenu(Lr, pr);
                cout << "Menu        : " << pr->info.namaMenu << endl;
                cout << "Biaya Bahan : Rp" << modal << " / porsi" << endl;
                cout << "Harga Jual  : Rp" << pr->info.hargaMenu << " / porsi" << endl;
                cout << "Selisih     : Rp" << (pr->info.hargaMenu - modal) << endl;
            }

        } else if (sub == 3) {
            showMenuHabis(Lp, Lr);

        } else if (sub == 4) {
            showMenuTerlaris(T.root);

        } else if (sub == 5) {
            int batas;
            cout << "Masukkan batas minimum stok: ";
            cin >> batas;
            showStokMinimum(Lc, batas);

        } else if (sub != 0) {
            cout << "Pilihan tidak valid." << endl;
        }
    }
}

// ==================== PROGRAM UTAMA ====================
int main() {
    listParent Lp;
    listChild Lc;
    listRelasi Lr;
    BST T;

    createListParent(Lp);
    createListChild(Lc);
    createListRelasi(Lr);
    createBST(T);
    initDummyData(Lp, Lc, Lr, T);

    int pilihan = -1;

    while (pilihan != 0) {
        cout << "\n============================================================" << endl;
        cout << "   SISTEM MANAJEMEN MENU MASAKAN & BAHAN BAKU RESTORAN" << endl;
        cout << "============================================================" << endl;
        cout << "1. Tambah Data Baru (Menu / Bahan Baku / Resep)" << endl;
        cout << "2. Hapus Data (Menu / Bahan Baku / Resep)" << endl;
        cout << "3. Tampilkan & Hitung Data MLL" << endl;
        cout << "4. Pencarian & Informasi BST" << endl;
        cout << "5. Transaksi & Analisis Restoran (Fitur Khusus)" << endl;
        cout << "0. Keluar" << endl;
        cout << "============================================================" << endl;
        cout << "Pilih nomor menu: ";
        cin >> pilihan;

        if (pilihan == 1) {
            menuTambah(Lp, Lc, Lr, T);
        } else if (pilihan == 2) {
            menuHapus(Lp, Lc, Lr, T);
        } else if (pilihan == 3) {
            menuTampilMLL(Lp, Lc, Lr);
        } else if (pilihan == 4) {
            menuBST(T);
        } else if (pilihan == 5) {
            menuFiturKhusus(Lp, Lc, Lr, T);
        } else if (pilihan == 0) {
            cout << "\nProgram selesai. Terima kasih!" << endl;
        } else {
            cout << "\nPilihan menu tidak valid. Silakan pilih angka 0 - 5." << endl;
        }
    }

    return 0;
}
