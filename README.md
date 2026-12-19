# 🍽️ Tubes STD — Menu Masakan & Bahan Baku Restoran

Aplikasi konsol berbasis **C++** untuk mengelola menu masakan dan bahan baku restoran. Dibuat sebagai Tugas Besar mata kuliah **Struktur Data (STD)**, Topik 14 (MLL-02), Telkom University.

Satu menu bisa memakai banyak bahan baku, dan satu bahan baku bisa dipakai di banyak menu. Hubungan *many-to-many* ini dimodelkan dengan **Multi Linked List (MLL)**, sedangkan data menu juga disimpan di **Binary Search Tree (BST)** dengan key nama menu.

> **Status:** ✅ selesai. Seluruh fungsionalitas umum dan khusus sudah dikerjakan.

---

## 📌 Deskripsi Singkat

Restoran perlu tahu harga modal setiap menu, stok bahan yang tersisa, dan menu mana yang masih bisa dipesan. Program ini membantu hal tersebut:

- Menghitung harga beli bahan baku sesuai takaran resep.
- Mengurangi stok bahan secara otomatis setiap ada penjualan satu porsi menu.
- Mengecek menu yang habis atau tidak bisa dipesan berdasarkan sisa stok.
- Menampilkan menu yang paling sering terjual.

Saat dijalankan, program langsung terisi **data dummy**: 5 menu, 9 bahan baku, dan 14 relasi resep, sehingga semua fitur bisa langsung dicoba.

---

## 🧱 Struktur Data

### 1. Multi Linked List (Parent – Relasi – Child)

| Elemen | Isi |
|---|---|
| **Parent** (Menu) | `nomorMenu`, `namaMenu`, `kategori`, `hargaMenu` |
| **Child** (Bahan Baku) | `idBahan`, `namaBahan`, `satuan`, `stok`, `tanggalExpired`, `hargaBeli` |
| **Relasi** (list terpisah) | `takaran` (satuan), `jumlah` |

Elemen relasi menyimpan pointer ke parent dan child sehingga satu menu bisa terhubung ke banyak bahan dan sebaliknya. `addRelasi` menyisipkan relasi baru setelah relasi terakhir milik parent yang sama, sehingga resep satu menu tetap berkelompok.

```
listParent  ──►  [Menu A] ──► [Menu B] ──► ...
                    ▲            ▲
listRelasi  ──►  [relasi] ──► [relasi] ──► ...
                    ▼            ▼
listChild   ──►  [Bahan 1] ──► [Bahan 2] ──► ...
```

### 2. Binary Search Tree (BST)

Menyimpan data menu dengan **key = nama menu** (urutan alfabet), dikerjakan secara **rekursif**. Setiap node berisi `namaMenu`, `jumlahTerjual`, dan pointer `menu` ke elemen parent di MLL, sehingga hasil pencarian nama langsung menunjuk ke data menu beserta resepnya. Nama menu yang sama tidak bisa dimasukkan dua kali.

---

## ⚙️ Fitur

### Fungsionalitas khusus (Topik 14)
- [x] Menjumlahkan harga beli setiap bahan baku sesuai takaran resep (`hitungHargaMenu`)
- [x] Mengurangi stok bahan baku otomatis saat transaksi penjualan satu porsi menu (`jualMenu`)
- [x] Mengecek menu yang habis / tidak bisa dipesan berdasarkan sisa stok (`showMenuHabis`)
- [x] Menampilkan menu yang paling sering terjual (`showMenuTerlaris`)

### Fungsionalitas umum MLL
- [x] Insert, delete, dan search untuk parent, child, dan relasi
- [x] Menampilkan seluruh parent beserta child-nya, dan seluruh child beserta parent-nya
- [x] Menghitung jumlah child dari parent tertentu dan jumlah parent dari child tertentu

### Fungsionalitas umum BST
- [x] Insert node berdasarkan key
- [x] Mencari node berdasarkan key
- [x] Menghapus node (kasus daun, satu anak, dua anak)
- [x] Traversal in-order, pre-order, dan post-order
- [x] Menampilkan nilai minimum, maksimum, tinggi pohon, dan jumlah node

### Fitur tambahan (opsional)
- [x] Peringatan stok di bawah batas minimum (`showStokMinimum`)
- [ ] Laporan penjualan menu per periode
- [ ] Mengaitkan tren penjualan menu dengan takaran bahan bakunya

---

## 🕹️ Menu Program

| No | Menu | Isi |
|---|---|---|
| 1 | Tambah Data | menu, bahan baku, resep (nomor menu, nama menu, dan ID bahan harus unik) |
| 2 | Hapus Data | menu (beserta relasi dan node BST), bahan baku (beserta relasi), satu relasi |
| 3 | Tampilkan & Hitung Data MLL | tampil menu dan bahan, cek relasi, `countChild`, `countParent` |
| 4 | Pencarian & Informasi BST | cari menu, tiga traversal, statistik pohon |
| 5 | Transaksi & Analisis Restoran | jual 1 porsi, harga pokok dan margin, menu habis, menu terlaris, stok minimum |

---

## 📐 Batasan Teknis

- ADT dasar list tidak boleh dimodifikasi.
- Tidak boleh ada `break` / `return` di dalam perulangan.
- Semua subprogram berparameter (tanpa variabel global) dan dilengkapi **I.S. / F.S.**
- Library yang dipakai hanya untuk I/O, string, boolean, dan random number (project ini hanya memakai `iostream` dan `string`).

---

## ⚠️ Catatan Penggunaan

- Pilihan menu diisi dengan **angka**. Jangan mengetik huruf pada pilihan menu, karena input non-angka belum divalidasi.
- Nama menu dan bahan dibaca dengan `cin >>`, jadi **tidak boleh mengandung spasi**. Gunakan garis bawah, misalnya `Nasi_Goreng`.
- Pencarian nama menu membedakan huruf besar dan kecil.

---

## 📁 Struktur Folder

```
Tubes/
├── Tubes.h      # Deklarasi struct, tipe, dan prototype fungsi (lengkap dengan I.S. / F.S.)
├── Tubes.cpp    # Implementasi MLL, BST, dan fungsi fitur khusus
├── main.cpp     # Program utama, menu, dan data dummy
└── Tubes.cbp    # File project Code::Blocks
```

---

## ▶️ Cara Menjalankan

**Pakai Code::Blocks**
1. Buka file `Tubes.cbp`.
2. Pilih target **Debug** atau **Release**.
3. Build and Run (`F9`).

**Pakai terminal (g++)**
```bash
g++ -Wall main.cpp Tubes.cpp -o Tubes
./Tubes          # Linux / macOS
Tubes.exe        # Windows
```

---

## 👥 Anggota Kelompok

| Nama | NIM |
|---|---|
| Mochammad Dzikri Abbas | 103012500052 |
| Fauzan Yusuf Habibie | 103012500302 |

**Mata kuliah:** Struktur Data
**Program studi:** S1 Informatika, Fakultas Informatika
**Kampus:** Telkom University
