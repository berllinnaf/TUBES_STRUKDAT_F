#include "bst.h"
#include "mll.h"
#include <cstdlib>
#include <ctime>
#include <iomanip>
#include <iostream>
#include <string>

using namespace std;

void clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void pauseScreen() {
    cout << "\nTekan [Enter] untuk melanjutkan...";
    string dummy;
    getline(cin, dummy);
}

void printHeaderMusic(string subjudul) {
    cout << "=========================================================="
         << endl;
    cout << "  __  __ _   _ ____ ___ ____ " << endl;
    cout << " |  \\/  | | | / ___|_ _/ ___|" << endl;
    cout << " | |\\/| | | | \\___ \\| | |    " << endl;
    cout << " | |  | | |_| |___) | | |___ " << endl;
    cout << " |_|  |_|\\___/|____/___\\____|  STREAMING PLAYLIST SYSTEM"
         << endl;
    cout << "=========================================================="
         << endl;
    cout << " >> " << subjudul << endl;
    cout << "----------------------------------------------------------"
         << endl;
}

string trimString(string s) {
    int start = 0;
    int end = (int)s.length() - 1;
    while (start <= end && (s[start] == ' ' || s[start] == '\t' ||
                            s[start] == '\r' || s[start] == '\n')) {
        start++;
    }
    while (end >= start && (s[end] == ' ' || s[end] == '\t' || s[end] == '\r' ||
                            s[end] == '\n')) {
        end--;
    }
    string hasil = "";
    if (start <= end) {
        hasil = s.substr(start, end - start + 1);
    }
    return hasil;
}

bool parseIntStrict(string s, int &out) {
    string clean = trimString(s);
    bool valid = false;
    if (!clean.empty()) {
        int idx = 0;
        bool neg = false;
        if (clean[0] == '-') {
            neg = true;
            idx = 1;
        } else if (clean[0] == '+') {
            idx = 1;
        }

        if (idx < (int)clean.length()) {
            long long val = 0;
            bool ok = true;
            while (idx < (int)clean.length() && ok) {
                char ch = clean[idx];
                if (ch >= '0' && ch <= '9') {
                    val = val * 10 + (ch - '0');
                    if (!neg && val > 2147483647LL) {
                        ok = false;
                    } else if (neg && val > 2147483648LL) {
                        ok = false;
                    }
                } else {
                    ok = false;
                }
                idx++;
            }
            if (ok) {
                if (neg) {
                    out = (int)(-val);
                } else {
                    out = (int)val;
                }
                valid = true;
            }
        }
    }
    return valid;
}

bool inputInt(string prompt, int &hasil) {
    bool valid = false;
    bool eofReached = false;
    string line;
    while (!valid && !eofReached) {
        cout << prompt;
        if (!getline(cin, line)) {
            eofReached = true;
        } else if (parseIntStrict(line, hasil)) {
            valid = true;
        } else {
            cout << "Input harus berupa angka bulat yang valid." << endl;
        }
    }
    return valid;
}

bool inputText(string prompt, string &hasil) {
    bool valid = false;
    bool eofReached = false;
    string line;
    while (!valid && !eofReached) {
        cout << prompt;
        if (!getline(cin, line)) {
            eofReached = true;
        } else {
            string clean = trimString(line);
            if (!clean.empty()) {
                hasil = clean;
                valid = true;
            } else {
                cout << "Input tidak boleh kosong." << endl;
            }
        }
    }
    return valid;
}

bool inputUsername(string prompt, string &hasil) {
    bool valid = false;
    bool eofReached = false;
    string line;
    while (!valid && !eofReached) {
        cout << prompt;
        if (!getline(cin, line)) {
            eofReached = true;
        } else {
            string clean = trimString(line);
            bool hasSpace = false;
            int i = 0;
            while (i < (int)clean.length() && !hasSpace) {
                if (clean[i] == ' ' || clean[i] == '\t') {
                    hasSpace = true;
                } else {
                    i++;
                }
            }
            if (clean.empty()) {
                cout << "Username tidak boleh kosong." << endl;
            } else if (hasSpace) {
                cout << "Username tidak boleh mengandung spasi." << endl;
            } else {
                hasil = clean;
                valid = true;
            }
        }
    }
    return valid;
}

bool addSong(ListChild &LC, adrNode &rootBST, infotypeChild x,
             int initialPlays) {
    bool sukses = false;
    if (searchChild(LC, x.id) == NULL && searchNode(rootBST, x.id) == NULL) {
        if (initialPlays < 0) {
            initialPlays = 0;
        }
        insertLastChild(LC, allocateChild(x));

        infotypeBST info;
        info.id = x.id;
        info.judul = x.judul;
        info.penyanyi = x.penyanyi;
        info.genre = x.genre;
        info.durasi = x.durasi;
        info.jumlah_diputar = initialPlays;
        insertNode(rootBST, allocateNode(info));
        sukses = true;
    }
    return sukses;
}

bool removeSong(ListParent &LP, ListChild &LC, adrNode &rootBST, int id) {
    bool hapusMLL = deleteChildById(LP, LC, id);
    bool hapusBST = false;
    deleteNode(rootBST, id, hapusBST);
    return (hapusMLL || hapusBST);
}

void formAddSong(ListChild &LC, adrNode &rootBST) {
    infotypeChild x;
    if (inputInt("ID Lagu        : ", x.id)) {
        if (x.id <= 0) {
            cout << "ID harus lebih dari 0." << endl;
        } else if (searchChild(LC, x.id) != NULL ||
                   searchNode(rootBST, x.id) != NULL) {
            cout << "ID lagu sudah ada." << endl;
        } else {
            if (inputText("Judul          : ", x.judul) &&
                inputText("Penyanyi       : ", x.penyanyi) &&
                inputText("Genre          : ", x.genre) &&
                inputInt("Durasi (detik) : ", x.durasi)) {
                if (x.durasi <= 0) {
                    cout << "Durasi harus lebih dari 0." << endl;
                } else if (addSong(LC, rootBST, x, 0)) {
                    cout << "Lagu berhasil ditambahkan." << endl;
                }
            }
        }
    }
}

void formRemoveSong(ListParent &LP, ListChild &LC, adrNode &rootBST) {
    if (isEmptyChild(LC) && isEmptyTree(rootBST)) {
        cout << "Katalog lagu masih kosong." << endl;
    } else {
        printAllChild(LC);
        int id = 0;
        if (inputInt("ID lagu yang dihapus: ", id)) {
            if (removeSong(LP, LC, rootBST, id)) {
                cout << "Lagu berhasil dihapus." << endl;
            } else {
                cout << "Lagu tidak ditemukan." << endl;
            }
        }
    }
}

void playShuffle(adrParent p, adrNode rootBST) {
    if (p == NULL) {
        cout << "Pengguna tidak ditemukan." << endl;
    } else if (isEmptyRelasi(p)) {
        cout << "Playlist @" << p->info.username << " masih kosong." << endl;
    } else {
        int total = countChildOfParent(p);
        adrChild *daftar = new adrChild[total];
        int n = 0;
        adrRelasi r = p->firstRelasi;
        while (r != NULL && n < total) {
            if (r->lagu != NULL) {
                daftar[n] = r->lagu;
                n++;
            }
            r = r->next;
        }

        for (int i = n - 1; i > 0; i--) {
            int j = rand() % (i + 1);
            adrChild temp = daftar[i];
            daftar[i] = daftar[j];
            daftar[j] = temp;
        }

        cout << "\n-- Memutar Playlist @" << p->info.username << " (Shuffle) --"
             << endl;
        cout << left << setw(4) << "No" << setw(6) << "ID" << setw(25)
             << "Judul" << setw(18) << "Penyanyi" << setw(8) << "Durasi"
             << right << setw(8) << "Diputar" << left << endl;
        cout << "--------------------------------------------------------------"
                "-------"
             << endl;

        for (int i = 0; i < n; i++) {
            playSong(rootBST, daftar[i]->info.id);
            adrNode node = searchNode(rootBST, daftar[i]->info.id);
            int putar = 0;
            if (node != NULL) {
                putar = node->info.jumlah_diputar;
            }
            cout << left << setw(4) << (i + 1) << setw(6) << daftar[i]->info.id
                 << setw(25) << daftar[i]->info.judul << setw(18)
                 << daftar[i]->info.penyanyi << setw(8)
                 << formatDuration(daftar[i]->info.durasi) << right << setw(8)
                 << putar << left << endl;
        }

        delete[] daftar;
    }
}

void loadDummyData(ListParent &LP, ListChild &LC, adrNode &rootBST) {
    int addedUser = 0;
    int addedSong = 0;
    int addedRelasi = 0;

    infotypeParent users[5] = {{"rafi", "Rafi Pratama", "Premium"},
                               {"dina", "Dina Wijaya", "Free"},
                               {"fajar", "Fajar Nugraha", "Premium"},
                               {"salsa", "Salsa Putri", "Free"},
                               {"bima", "Bima Saputra", "Premium"}};

    for (int i = 0; i < 5; i++) {
        if (searchParent(LP, users[i].username) == NULL) {
            insertFirstParent(LP, allocateParent(users[i]));
            addedUser++;
        }
    }

    infotypeChild songs[10] = {
        {50, "Hati-Hati di Jalan", "Tulus", "Pop", 242},
        {30, "Separuh Aku", "Noah", "Pop", 268},
        {70, "Bohemian Rhapsody", "Queen", "Rock", 354},
        {20, "Sial", "Mahalini", "Pop", 243},
        {40, "Komang", "Raim Laode", "Indie", 222},
        {60, "Kangen", "Dewa 19", "Rock", 330},
        {80, "Fly Me to the Moon", "Frank Sinatra", "Jazz", 147},
        {10, "Monokrom", "Tulus", "Pop", 215},
        {35, "Evaluasi", "Hindia", "Indie", 194},
        {65, "Smells Like Teen Spirit", "Nirvana", "Rock", 301}};

    int playAwal[10] = {12, 9, 18, 15, 11, 7, 5, 6, 14, 8};

    for (int i = 0; i < 10; i++) {
        if (addSong(LC, rootBST, songs[i], playAwal[i])) {
            addedSong++;
        }
    }

    string relUser[19] = {"rafi",  "rafi",  "rafi",  "rafi",  "dina",
                          "dina",  "dina",  "dina",  "fajar", "fajar",
                          "fajar", "fajar", "fajar", "salsa", "salsa",
                          "salsa", "bima",  "bima",  "bima"};
    int relId[19] = {50, 30, 70, 40, 50, 70, 60, 35, 50, 20,
                     40, 35, 80, 50, 10, 80, 70, 65, 60};

    for (int i = 0; i < 19; i++) {
        adrParent p = searchParent(LP, relUser[i]);
        adrChild c = searchChild(LC, relId[i]);
        if (p != NULL && c != NULL && !isRelated(p, c)) {
            insertFirstRelasi(p, allocateRelasi(c));
            addedRelasi++;
        }
    }

    if (addedUser == 0 && addedSong == 0 && addedRelasi == 0) {
        cout << "Data awal sudah pernah dimuat." << endl;
    } else {
        cout << "Data awal berhasil dimuat (" << addedUser << " pengguna, "
             << addedSong << " lagu, " << addedRelasi << " relasi)." << endl;
    }
}

void menuPengguna(ListParent &LP, ListChild &LC) {
    bool kembali = false;
    while (!kembali && !cin.eof()) {
        clearScreen();
        printHeaderMusic("KELOLA PENGGUNA & PLAYLIST");
        cout << " 1.  Tambah Pengguna" << endl;
        cout << " 2.  Hapus Pengguna" << endl;
        cout << " 3.  Cari Pengguna" << endl;
        cout << " 4.  Tambah Lagu ke Playlist" << endl;
        cout << " 5.  Hapus Lagu dari Playlist" << endl;
        cout << " 6.  Cek Lagu di Playlist Pengguna" << endl;
        cout << " 7.  Tampilkan Semua Pengguna & Playlist" << endl;
        cout << " 8.  Tampilkan Semua Lagu & Penyimpannya" << endl;
        cout << " 9.  Hitung Lagu di Playlist Pengguna" << endl;
        cout << " 10. Hitung Pengguna Penyimpan Lagu" << endl;
        cout << " 11. Daftar Semua Pengguna" << endl;
        cout << " 0.  Kembali" << endl;
        cout << "----------------------------------------------------------"
             << endl;

        int pilih = 0;
        if (!inputInt(" Pilih [0-11]: ", pilih)) {
            kembali = true;
        } else if (pilih == 1) {
            clearScreen();
            printHeaderMusic("TAMBAH PENGGUNA");
            infotypeParent x;
            if (inputUsername("Username : ", x.username)) {
                if (searchParent(LP, x.username) != NULL) {
                    cout << "Username sudah terdaftar." << endl;
                } else if (inputText("Nama     : ", x.nama)) {
                    int tipe = 0;
                    bool tipeValid = false;
                    bool eofTipe = false;
                    while (!tipeValid && !eofTipe) {
                        if (!inputInt("Tipe Akun (1. Free, 2. Premium): ",
                                      tipe)) {
                            eofTipe = true;
                        } else if (tipe == 1) {
                            x.tipe_akun = "Free";
                            tipeValid = true;
                        } else if (tipe == 2) {
                            x.tipe_akun = "Premium";
                            tipeValid = true;
                        } else {
                            cout << "Pilihan harus 1 atau 2." << endl;
                        }
                    }
                    if (tipeValid) {
                        insertFirstParent(LP, allocateParent(x));
                        cout << "Pengguna berhasil ditambahkan." << endl;
                    }
                }
            }
            pauseScreen();
        } else if (pilih == 2) {
            clearScreen();
            printHeaderMusic("HAPUS PENGGUNA");
            if (isEmptyParent(LP)) {
                cout << "Daftar pengguna masih kosong." << endl;
            } else {
                printAllParent(LP);
                string uname;
                if (inputUsername("Username yang dihapus: ", uname)) {
                    if (deleteParentByUsername(LP, uname)) {
                        cout << "Pengguna beserta relasinya berhasil dihapus."
                             << endl;
                    } else {
                        cout << "Pengguna tidak ditemukan." << endl;
                    }
                }
            }
            pauseScreen();
        } else if (pilih == 3) {
            clearScreen();
            printHeaderMusic("CARI PENGGUNA");
            if (isEmptyParent(LP)) {
                cout << "Daftar pengguna masih kosong." << endl;
            } else {
                string uname;
                if (inputUsername("Username dicari: ", uname)) {
                    adrParent p = searchParent(LP, uname);
                    if (p == NULL) {
                        cout << "Pengguna tidak ditemukan." << endl;
                    } else {
                        printPlaylist(p);
                    }
                }
            }
            pauseScreen();
        } else if (pilih == 4) {
            clearScreen();
            printHeaderMusic("TAMBAH LAGU KE PLAYLIST");
            if (isEmptyParent(LP) || isEmptyChild(LC)) {
                cout << "Pastikan data pengguna dan lagu sudah tersedia."
                     << endl;
            } else {
                printAllParent(LP);
                string uname;
                if (inputUsername("Username: ", uname)) {
                    adrParent p = searchParent(LP, uname);
                    if (p == NULL) {
                        cout << "Pengguna tidak ditemukan." << endl;
                    } else {
                        printAllChild(LC);
                        int id = 0;
                        if (inputInt("ID Lagu: ", id)) {
                            adrChild c = searchChild(LC, id);
                            if (c == NULL) {
                                cout << "Lagu tidak ditemukan." << endl;
                            } else if (isRelated(p, c)) {
                                cout << "Lagu sudah ada di playlist." << endl;
                            } else {
                                insertFirstRelasi(p, allocateRelasi(c));
                                cout << "Lagu ditambahkan ke playlist @"
                                     << p->info.username << "." << endl;
                            }
                        }
                    }
                }
            }
            pauseScreen();
        } else if (pilih == 5) {
            clearScreen();
            printHeaderMusic("HAPUS LAGU DARI PLAYLIST");
            if (isEmptyParent(LP)) {
                cout << "Daftar pengguna masih kosong." << endl;
            } else {
                printAllParent(LP);
                string uname;
                if (inputUsername("Username: ", uname)) {
                    adrParent p = searchParent(LP, uname);
                    if (p == NULL) {
                        cout << "Pengguna tidak ditemukan." << endl;
                    } else if (isEmptyRelasi(p)) {
                        cout << "Playlist masih kosong." << endl;
                    } else {
                        printPlaylist(p);
                        int id = 0;
                        if (inputInt("ID lagu yang dihapus dari playlist: ",
                                     id)) {
                            adrChild c = searchChild(LC, id);
                            if (c != NULL && deleteRelasi(p, c)) {
                                cout << "Lagu dihapus dari playlist." << endl;
                            } else {
                                cout << "Lagu tidak ada di playlist pengguna "
                                        "tersebut."
                                     << endl;
                            }
                        }
                    }
                }
            }
            pauseScreen();
        } else if (pilih == 6) {
            clearScreen();
            printHeaderMusic("CEK LAGU DI PLAYLIST PENGGUNA");
            if (isEmptyParent(LP) || isEmptyChild(LC)) {
                cout << "Pastikan data pengguna dan lagu sudah tersedia."
                     << endl;
            } else {
                string uname;
                int id = 0;
                if (inputUsername("Username: ", uname) &&
                    inputInt("ID Lagu : ", id)) {
                    adrParent p = searchParent(LP, uname);
                    adrChild c = searchChild(LC, id);
                    if (p == NULL) {
                        cout << "Pengguna tidak ditemukan." << endl;
                    } else if (c == NULL) {
                        cout << "Lagu tidak ditemukan." << endl;
                    } else if (isRelated(p, c)) {
                        cout << "@" << p->info.username << " menyimpan lagu \""
                             << c->info.judul << "\"." << endl;
                    } else {
                        cout << "@" << p->info.username
                             << " tidak menyimpan lagu \"" << c->info.judul
                             << "\"." << endl;
                    }
                }
            }
            pauseScreen();
        } else if (pilih == 7) {
            clearScreen();
            printHeaderMusic("SEMUA PENGGUNA & PLAYLIST");
            printAllParentWithChild(LP);
            pauseScreen();
        } else if (pilih == 8) {
            clearScreen();
            printHeaderMusic("SEMUA LAGU & PENYIMPANNYA");
            printAllChildWithParent(LP, LC);
            pauseScreen();
        } else if (pilih == 9) {
            clearScreen();
            printHeaderMusic("HITUNG LAGU DI PLAYLIST PENGGUNA");
            if (isEmptyParent(LP)) {
                cout << "Daftar pengguna masih kosong." << endl;
            } else {
                string uname;
                if (inputUsername("Username: ", uname)) {
                    adrParent p = searchParent(LP, uname);
                    if (p == NULL) {
                        cout << "Pengguna tidak ditemukan." << endl;
                    } else {
                        cout << "Jumlah lagu di playlist @" << p->info.username
                             << ": " << countChildOfParent(p) << endl;
                    }
                }
            }
            pauseScreen();
        } else if (pilih == 10) {
            clearScreen();
            printHeaderMusic("HITUNG PENGGUNA PENYIMPAN LAGU");
            if (isEmptyChild(LC)) {
                cout << "Daftar lagu masih kosong." << endl;
            } else {
                int id = 0;
                if (inputInt("ID Lagu: ", id)) {
                    adrChild c = searchChild(LC, id);
                    if (c == NULL) {
                        cout << "Lagu tidak ditemukan." << endl;
                    } else {
                        cout << "Lagu \"" << c->info.judul
                             << "\" disimpan oleh " << countParentOfChild(LP, c)
                             << " pengguna." << endl;
                    }
                }
            }
            pauseScreen();
        } else if (pilih == 11) {
            clearScreen();
            printHeaderMusic("DAFTAR SEMUA PENGGUNA");
            printAllParent(LP);
            pauseScreen();
        } else if (pilih == 0) {
            kembali = true;
        } else {
            cout << "Pilihan tidak valid." << endl;
            pauseScreen();
        }
    }
}

void menuKatalog(ListParent &LP, ListChild &LC, adrNode &rootBST) {
    bool kembali = false;
    while (!kembali && !cin.eof()) {
        clearScreen();
        printHeaderMusic("KELOLA KATALOG LAGU");
        cout << " 1. Tambah Lagu" << endl;
        cout << " 2. Hapus Lagu" << endl;
        cout << " 3. Cari Lagu" << endl;
        cout << " 4. Tampilkan Semua Lagu" << endl;
        cout << " 0. Kembali" << endl;
        cout << "----------------------------------------------------------"
             << endl;

        int pilih = 0;
        if (!inputInt(" Pilih [0-4]: ", pilih)) {
            kembali = true;
        } else if (pilih == 1) {
            clearScreen();
            printHeaderMusic("TAMBAH LAGU BARU");
            formAddSong(LC, rootBST);
            pauseScreen();
        } else if (pilih == 2) {
            clearScreen();
            printHeaderMusic("HAPUS LAGU");
            formRemoveSong(LP, LC, rootBST);
            pauseScreen();
        } else if (pilih == 3) {
            clearScreen();
            printHeaderMusic("CARI DETAIL LAGU");
            if (isEmptyChild(LC)) {
                cout << "Daftar lagu masih kosong." << endl;
            } else {
                int id = 0;
                if (inputInt("ID lagu dicari: ", id)) {
                    adrChild c = searchChild(LC, id);
                    adrNode node = searchNode(rootBST, id);
                    if (c == NULL) {
                        cout << "Lagu tidak ditemukan." << endl;
                    } else {
                        int putar = 0;
                        if (node != NULL) {
                            putar = node->info.jumlah_diputar;
                        }
                        cout << "ID       : " << c->info.id << endl;
                        cout << "Judul    : " << c->info.judul << endl;
                        cout << "Penyanyi : " << c->info.penyanyi << endl;
                        cout << "Genre    : " << c->info.genre << endl;
                        cout << "Durasi   : " << formatDuration(c->info.durasi)
                             << endl;
                        cout << "Diputar  : " << putar << " kali" << endl;
                        cout << "Disimpan : " << countParentOfChild(LP, c)
                             << " pengguna" << endl;
                    }
                }
            }
            pauseScreen();
        } else if (pilih == 4) {
            clearScreen();
            printHeaderMusic("DAFTAR SEMUA LAGU");
            printAllChild(LC);
            pauseScreen();
        } else if (pilih == 0) {
            kembali = true;
        } else {
            cout << "Pilihan tidak valid." << endl;
            pauseScreen();
        }
    }
}

void menuBST(ListParent &LP, ListChild &LC, adrNode &rootBST) {
    bool kembali = false;
    while (!kembali && !cin.eof()) {
        clearScreen();
        printHeaderMusic("OPERASI & STATISTIK BST");
        cout << " 1. Insert Lagu" << endl;
        cout << " 2. Search ID Lagu" << endl;
        cout << " 3. Delete Lagu" << endl;
        cout << " 4. Traversal In-Order" << endl;
        cout << " 5. Traversal Pre-Order" << endl;
        cout << " 6. Traversal Post-Order" << endl;
        cout << " 7. Statistik BST (Min, Max, Tinggi, Jumlah Node)" << endl;
        cout << " 0. Kembali" << endl;
        cout << "----------------------------------------------------------"
             << endl;

        int pilih = 0;
        if (!inputInt(" Pilih [0-7]: ", pilih)) {
            kembali = true;
        } else if (pilih == 1) {
            clearScreen();
            printHeaderMusic("INSERT LAGU KE BST");
            formAddSong(LC, rootBST);
            pauseScreen();
        } else if (pilih == 2) {
            clearScreen();
            printHeaderMusic("SEARCH ID LAGU DI BST");
            if (isEmptyTree(rootBST)) {
                cout << "BST masih kosong." << endl;
            } else {
                int id = 0;
                if (inputInt("ID lagu dicari: ", id)) {
                    adrNode node = searchNode(rootBST, id);
                    if (node == NULL) {
                        cout << "ID lagu tidak ditemukan." << endl;
                    } else {
                        cout << "ID       : " << node->info.id << endl;
                        cout << "Judul    : " << node->info.judul << endl;
                        cout << "Penyanyi : " << node->info.penyanyi << endl;
                        cout << "Genre    : " << node->info.genre << endl;
                        cout << "Durasi   : "
                             << formatDurationBST(node->info.durasi) << endl;
                        cout << "Diputar  : " << node->info.jumlah_diputar
                             << " kali" << endl;
                    }
                }
            }
            pauseScreen();
        } else if (pilih == 3) {
            clearScreen();
            printHeaderMusic("DELETE LAGU DARI BST");
            formRemoveSong(LP, LC, rootBST);
            pauseScreen();
        } else if (pilih == 4) {
            clearScreen();
            printHeaderMusic("TRAVERSAL IN-ORDER BST");
            printTraversal(rootBST, 1);
            pauseScreen();
        } else if (pilih == 5) {
            clearScreen();
            printHeaderMusic("TRAVERSAL PRE-ORDER BST");
            printTraversal(rootBST, 2);
            pauseScreen();
        } else if (pilih == 6) {
            clearScreen();
            printHeaderMusic("TRAVERSAL POST-ORDER BST");
            printTraversal(rootBST, 3);
            pauseScreen();
        } else if (pilih == 7) {
            clearScreen();
            printHeaderMusic("STATISTIK POHON BST");
            if (isEmptyTree(rootBST)) {
                cout << "BST masih kosong." << endl;
                cout << "Tinggi pohon : 0" << endl;
                cout << "Jumlah node  : 0" << endl;
            } else {
                adrNode minNode = findMin(rootBST);
                adrNode maxNode = findMax(rootBST);
                cout << "ID Minimum   : " << minNode->info.id << " ("
                     << minNode->info.judul << ")" << endl;
                cout << "ID Maksimum  : " << maxNode->info.id << " ("
                     << maxNode->info.judul << ")" << endl;
                cout << "Tinggi pohon : " << treeHeight(rootBST) << endl;
                cout << "Jumlah node  : " << countNodes(rootBST) << endl;
            }
            pauseScreen();
        } else if (pilih == 0) {
            kembali = true;
        } else {
            cout << "Pilihan tidak valid." << endl;
            pauseScreen();
        }
    }
}

void menuPemutaran(ListParent &LP, ListChild &LC, adrNode &rootBST) {
    bool kembali = false;
    while (!kembali && !cin.eof()) {
        clearScreen();
        printHeaderMusic("PEMUTARAN & ANALISIS");
        cout << " 1. Putar Lagu" << endl;
        cout << " 2. Lagu Paling Populer" << endl;
        cout << " 3. Rekomendasi Lagu untuk Pengguna" << endl;
        cout << " 4. Total Durasi Playlist Pengguna" << endl;
        cout << " 5. Putar Playlist Acak (Shuffle)" << endl;
        cout << " 6. Top 5 Lagu Trending" << endl;
        cout << " 7. Lagu yang Sama antara Dua Pengguna" << endl;
        cout << " 0. Kembali" << endl;
        cout << "----------------------------------------------------------"
             << endl;

        int pilih = 0;
        if (!inputInt(" Pilih [0-7]: ", pilih)) {
            kembali = true;
        } else if (pilih == 1) {
            clearScreen();
            printHeaderMusic("PUTAR LAGU");
            if (isEmptyTree(rootBST)) {
                cout << "Katalog lagu masih kosong." << endl;
            } else {
                printTraversal(rootBST, 1);
                int id = 0;
                if (inputInt("\nID lagu yang diputar: ", id)) {
                    if (playSong(rootBST, id)) {
                        adrNode node = searchNode(rootBST, id);
                        cout << "Memutar: " << node->info.judul << " - "
                             << node->info.penyanyi
                             << " (total diputar: " << node->info.jumlah_diputar
                             << " kali)" << endl;
                    } else {
                        cout << "Lagu tidak ditemukan." << endl;
                    }
                }
            }
            pauseScreen();
        } else if (pilih == 2) {
            clearScreen();
            printHeaderMusic("LAGU PALING POPULER (TERBANYAK DISIMPAN)");
            printMostSavedSongs(LP, LC);
            pauseScreen();
        } else if (pilih == 3) {
            clearScreen();
            printHeaderMusic("REKOMENDASI LAGU UNTUK PENGGUNA");
            if (isEmptyParent(LP)) {
                cout << "Daftar pengguna masih kosong." << endl;
            } else {
                printAllParent(LP);
                string uname;
                if (inputUsername("Username: ", uname)) {
                    printRecommendations(searchParent(LP, uname), LC);
                }
            }
            pauseScreen();
        } else if (pilih == 4) {
            clearScreen();
            printHeaderMusic("TOTAL DURASI PLAYLIST PENGGUNA");
            if (isEmptyParent(LP)) {
                cout << "Daftar pengguna masih kosong." << endl;
            } else {
                printAllParent(LP);
                string uname;
                if (inputUsername("Username: ", uname)) {
                    adrParent p = searchParent(LP, uname);
                    if (p == NULL) {
                        cout << "Pengguna tidak ditemukan." << endl;
                    } else {
                        int total = totalPlaylistDuration(p);
                        int jam = total / 3600;
                        int menit = (total % 3600) / 60;
                        int detik = total % 60;
                        cout << "Playlist @" << p->info.username << ": "
                             << countChildOfParent(p) << " lagu" << endl;
                        if (jam > 0) {
                            cout << "Total durasi: " << jam << " jam " << menit
                                 << " menit " << detik << " detik (" << total
                                 << " detik)" << endl;
                        } else {
                            cout << "Total durasi: " << menit << " menit "
                                 << detik << " detik (" << total << " detik)"
                                 << endl;
                        }
                    }
                }
            }
            pauseScreen();
        } else if (pilih == 5) {
            clearScreen();
            printHeaderMusic("PUTAR PLAYLIST ACAK (SHUFFLE)");
            if (isEmptyParent(LP)) {
                cout << "Daftar pengguna masih kosong." << endl;
            } else {
                printAllParent(LP);
                string uname;
                if (inputUsername("Username: ", uname)) {
                    playShuffle(searchParent(LP, uname), rootBST);
                }
            }
            pauseScreen();
        } else if (pilih == 6) {
            clearScreen();
            printHeaderMusic("TOP 5 LAGU TRENDING");
            printTrending(rootBST, 5);
            pauseScreen();
        } else if (pilih == 7) {
            clearScreen();
            printHeaderMusic("LAGU YANG SAMA ANTARA DUA PENGGUNA");
            if (isEmptyParent(LP)) {
                cout << "Daftar pengguna masih kosong." << endl;
            } else {
                printAllParent(LP);
                string u1, u2;
                if (inputUsername("Username pertama : ", u1) &&
                    inputUsername("Username kedua   : ", u2)) {
                    printCommonSongs(searchParent(LP, u1),
                                     searchParent(LP, u2));
                }
            }
            pauseScreen();
        } else if (pilih == 0) {
            kembali = true;
        } else {
            cout << "Pilihan tidak valid." << endl;
            pauseScreen();
        }
    }
}

int main() {
    srand((unsigned int)time(0));

    ListParent LP;
    ListChild LC;
    adrNode rootBST;

    createListParent(LP);
    createListChild(LC);
    createTree(rootBST);

    bool keluar = false;
    while (!keluar && !cin.eof()) {
        cout << "\n=== Playlist Layanan Streaming Musik ===" << endl;
        cout << "1. Kelola Pengguna & Playlist" << endl;
        cout << "2. Kelola Katalog Lagu" << endl;
        cout << "3. Operasi & Statistik BST" << endl;
        cout << "4. Pemutaran & Analisis" << endl;
        cout << "5. Isi Data Awal (Dummy)" << endl;
        cout << "0. Keluar" << endl;

        int pilih = 0;
        if (!inputInt("Pilih menu: ", pilih)) {
            keluar = true;
        } else if (pilih == 1) {
            menuPengguna(LP, LC);
        } else if (pilih == 2) {
            menuKatalog(LP, LC, rootBST);
        } else if (pilih == 3) {
            menuBST(LP, LC, rootBST);
        } else if (pilih == 4) {
            menuPemutaran(LP, LC, rootBST);
        } else if (pilih == 5) {
            clearScreen();
            printHeaderMusic("ISI DATA DUMMY AWAL");
            loadDummyData(LP, LC, rootBST);
            pauseScreen();
        } else if (pilih == 0) {
            keluar = true;
        } else {
            cout << "Pilihan tidak valid." << endl;
        }
    }

    clearScreen();

    clearListParent(LP);
    clearListChild(LC);
    clearTree(rootBST);

    return 0;
}
