# Playlist Layanan Streaming Musik

Proyek mata kuliah Struktur Data yang mengimplementasikan simulasi manajemen _playlist_ dan katalog pada layanan _streaming_ musik menggunakan bahasa pemrograman C++. Sistem akan menggabungkan dua struktur data utama, yaitu Multi Linked-List untuk mengelola relasi _many-to-many_ antara pengguna dan lagu, serta Binary Search Tree (BST) untuk pengindeksan katalog lagu dan pelacakan statistik pemutaran secara efisien.

## Anggota Kelompok

| Nama Lengkap                   | NIM          |
| :----------------------------- | :----------- |
| Berllin Nafiyen                | 108072530026 |
| Dimas Ramadhan Syahputra       | 108072500034 |
| Ritchie Prudence Mulia Pribadi | 108072500040 |

---

## Struktur Folder

```text
tubes_strukdat_f/
├── .gitignore      # Konfigurasi berkas Git
├── README.md       # Dokumentasi proyek dan panduan penggunaan
├── ketentuan       # Dokumen spesifikasi dan batasan teknis tugas besar
├── bst.h           # Header ADT Binary Search Tree (deklarasi struct & primitif katalog lagu)
├── bst.cpp         # Implementasi fungsi dan prosedur operasi BST
├── mll.h           # Header ADT Multi Linked-List MLL-01 (deklarasi Pengguna, Lagu, & Relasi)
├── mll.cpp         # Implementasi fungsi dan prosedur operasi MLL serta logika bisnis playlist
└── main.cpp        # Program utama, inisialisasi dummy data, dan antarmuka menu interaktif
```

---

## Arsitektur Struktur Data

Sistem ini memanfaatkan dua struktur data yang saling tersinkronisasi melalui identitas unik **`ID Lagu`**:

### 1. Multi Linked-List (Model dengan list relasi (N to M))

Digunakan untuk merepresentasikan hubungan _many-to-many_ di mana satu pengguna dapat menyimpan banyak lagu ke dalam _playlist_-nya, dan satu lagu dapat disimpan oleh banyak pengguna.

![Gambaran MLL-01](https://lms.telkomuniversity.ac.id/pluginfile.php/625546/mod_label/intro/Picture2%20%281%29.png)

```text
MLL-01 (List Parent horizontal -> List Relasi vertikal -> List Child horizontal)
firstParent -> [User 1] -----> [User 2] -----> [User 3] -> NULL
                  |               |               |
                  v               v               v
              [Relasi] -+     [Relasi] -+        NULL
                  |     |               |
                  v     |               |
              [Relasi] -|--+            |
                        v  |            v
firstChild  -> [Lagu 1] -> [Lagu 2] -> [Lagu 3] -> NULL

BST Katalog Lagu (key: ID lagu | info: jumlah diputar)
        [ID: 20]
        /      \
   [ID: 10]  [ID: 30]
```

- **Elemen Parent (`Pengguna`):** Menyimpan atribut `username` (unik), `nama`, dan `tipeAkun` (_Free_ / _Premium_), serta pointer `firstRelasi` yang mengarah ke daftar lagu miliknya.
- **Elemen Child (`Lagu`):** Menyimpan atribut `idLagu` (unik), `judul`, `penyanyi`, `genre`, dan `durasi` (dalam detik).
- **Elemen Relasi:** Berbentuk _linked list_ vertikal yang melekat di dalam masing-masing node `Parent`. Setiap node relasi menyimpan pointer (`toChild`) yang menunjuk langsung ke elemen `Lagu` pada `ListChild`.

### 2. Binary Search Tree (BST)

Digunakan sebagai indeks pencarian cepat ($O(\log n)$) untuk **Katalog Lagu** global dengan `idLagu` sebagai _key_ utama.

- **Atribut Node BST:** Menyimpan `idLagu` (_key_), informasi ringkas lagu (`judul`, `penyanyi`), dan statistik global `jumlahDiputar` (_play count_).
- **Sinkronisasi:** Setiap kali lagu ditambahkan ke katalog MLL atau dihapus dari sistem, node pada BST ikut diperbarui. Saat pengguna memutar lagu dari _playlist_, sistem mencari `idLagu` pada BST dan menaikkan nilai `jumlahDiputar`.

---

## Fitur Utama

### Fungsionalitas Umum MLL & BST

- **Manajemen Data (CRUD):** Menambah pengguna (_insert first_), menambah lagu (_insert last_), menambahkan lagu ke _playlist_ pengguna (_insert relasi_), serta menghapus pengguna, lagu, maupun relasi tertentu secara sinkron.
- **Pencarian & Penelusuran:** Mencari pengguna, mencari lagu (via MLL maupun BST), mengecek status relasi lagu di _playlist_, serta _traversal_ BST (**In-Order**, **Pre-Order**, **Post-Order**).
- **Statistik Struktur:** Menghitung jumlah lagu per pengguna, jumlah penyimpan per lagu, nilai _min/max_ ID lagu di BST, tinggi pohon (_height_), dan total node katalog.

### Fungsionalitas

1. **Pemutaran Lagu (_Play_):** Memutar lagu tertentu dan menambahkan _counter_ `jumlahDiputar` pada node lagu terkait di dalam BST.
2. **Lagu Paling Banyak Disimpan:** Menganalisis seluruh relasi MLL untuk menemukan lagu yang paling banyak ditambahkan ke _playlist_ oleh para pengguna.
3. **Rekomendasi Berdasarkan Genre:** Menganalisis genre lagu yang paling dominan di _playlist_ seorang pengguna, lalu merekomendasikan lagu lain dengan genre yang sama yang belum pernah ia simpan.
4. **Total Durasi Playlist:** Menghitung akumulasi total durasi seluruh lagu yang tersimpan di dalam _playlist_ seorang pengguna.

### Fitur Tambahan

- **Mode Acak (_Shuffle Play_):** Memutar seluruh lagu di dalam _playlist_ pengguna secara acak sekaligus memperbarui statistik pemutaran di BST.
- **Top 5 Lagu Trending:** Menampilkan 5 lagu teratas dengan jumlah pemutaran terbanyak berdasarkan data pada BST.
- **Irisan Playlist (_Common Songs_):** Menampilkan daftar lagu yang sama-sama disimpan oleh dua pengguna berbeda.

---

<!-- ## Batasan Teknis Implementasi

Seluruh kode sumber dalam proyek ini mematuhi aturan standar praktikum Struktur Data:

- **Tanpa Variabel Global:** Seluruh struktur data (`ListParent`, `ListChild`, dan `adrBST`) dilewatkan melalui parameter fungsi/prosedur.
- **Kontrol Perulangan Terstruktur:** Tidak menggunakan perintah `break` atau `return` di dalam blok perulangan (`for` / `while`).
- **Dokumentasi Spesifikasi:** Setiap subprogram dilengkapi keterangan kondisi awal (`I.S.`) dan kondisi akhir (`F.S.`).
- **Library Standar Terbatas:** Hanya menggunakan library dasar C++ untuk I/O (`<iostream>`), manipulasi teks (`<string>`), serta pengacakan angka (`<cstdlib>`, `<ctime>`).

--- -->

## Cara Kompilasi dan Menjalankan Program

Pastikan kompiler **G++ (MinGW / GCC)** sudah terpasang pada sistem Anda. Buka terminal atau _Command Prompt_ pada direktori utama proyek, lalu jalankan perintah berikut:

### 1. Kompilasi Program

Gabungkan seluruh berkas sumber (`.cpp`) menjadi satu berkas _executable_:

```bash
g++ main.cpp mll.cpp bst.cpp -o streaming_app
```

### 2. Menjalankan Program

- **Windows (CMD / PowerShell):**
  ```bash
  streaming_app.exe
  ```
- **Linux / macOS / Git Bash:**
  ```bash
  ./streaming_app
  ```

---

## Panduan Penggunaan Singkat

1. **Inisialisasi Data Awal:** Saat program pertama kali dijalankan, sistem akan memuat data awal (_dummy data_) pengguna, katalog lagu, dan relasi _playlist_ sehingga seluruh fitur dapat langsung diuji.
2. **Navigasi Menu:** Pilih menu utama berdasarkan kategori operasi yang diinginkan (Manajemen Pengguna, Manajemen Katalog Lagu & BST, Manajemen Playlist/Relasi, atau Fitur Layanan Streaming).
3. **Simulasi Pemutaran & Rekomendasi:**
   - Masuk ke menu **Playlist / Streaming**, pilih pengguna berdasarkan `username` yang tersedia.
   - Coba jalankan fitur **Putar Lagu** atau **Shuffle Playlist**, lalu periksa perubahannya pada menu **Top 5 Lagu Trending** atau **Traversal BST** untuk melihat peningkatan jumlah pemutaran.
   - Gunakan fitur **Rekomendasi Lagu** untuk melihat saran lagu otomatis sesuai genre favorit pengguna tersebut.
4. **Penghapusan Data:** Jika menghapus lagu dari katalog utama, pastikan untuk mengecek kembali daftar _playlist_ pengguna guna memverifikasi bahwa relasi lagu tersebut telah terhapus secara otomatis tanpa meninggalkan _dangling pointer_.
