#include "mll.h"
#include <iomanip>

void createListParent(ListParent &LP) {
    LP.first = NULL;
}

void createListChild(ListChild &LC) {
    LC.first = NULL;
}

bool isEmptyParent(ListParent LP) {
    return LP.first == NULL;
}

bool isEmptyChild(ListChild LC) {
    return LC.first == NULL;
}

bool isEmptyRelasi(adrParent p) {
    return (p == NULL || p->firstRelasi == NULL);
}

adrParent allocateParent(infotypeParent x) {
    adrParent p = new elmParent;
    p->info = x;
    p->next = NULL;
    p->firstRelasi = NULL;
    return p;
}

adrChild allocateChild(infotypeChild x) {
    adrChild c = new elmChild;
    c->info = x;
    c->next = NULL;
    return c;
}

adrRelasi allocateRelasi(adrChild c) {
    adrRelasi r = new elmRelasi;
    r->lagu = c;
    r->next = NULL;
    return r;
}

void insertFirstParent(ListParent &LP, adrParent p) {
    if (p != NULL) {
        p->next = LP.first;
        LP.first = p;
    }
}

void insertLastChild(ListChild &LC, adrChild c) {
    if (c != NULL) {
        c->next = NULL;
        if (LC.first == NULL) {
            LC.first = c;
        } else {
            adrChild q = LC.first;
            while (q->next != NULL) {
                q = q->next;
            }
            q->next = c;
        }
    }
}

void insertFirstRelasi(adrParent p, adrRelasi r) {
    if (p != NULL && r != NULL) {
        r->next = p->firstRelasi;
        p->firstRelasi = r;
    }
}

void deleteFirstParent(ListParent &LP, adrParent &p) {
    p = NULL;
    if (LP.first != NULL) {
        p = LP.first;
        LP.first = p->next;
        p->next = NULL;
    }
}

void deleteLastParent(ListParent &LP, adrParent &p) {
    p = NULL;
    if (LP.first != NULL) {
        if (LP.first->next == NULL) {
            p = LP.first;
            LP.first = NULL;
        } else {
            adrParent q = LP.first;
            while (q->next->next != NULL) {
                q = q->next;
            }
            p = q->next;
            q->next = NULL;
        }
    }
}

void deleteAfterParent(ListParent &LP, adrParent prec, adrParent &p) {
    p = NULL;
    if (LP.first != NULL && prec != NULL && prec->next != NULL) {
        p = prec->next;
        prec->next = p->next;
        p->next = NULL;
    }
}

void deleteFirstChild(ListChild &LC, adrChild &c) {
    c = NULL;
    if (LC.first != NULL) {
        c = LC.first;
        LC.first = c->next;
        c->next = NULL;
    }
}

void deleteLastChild(ListChild &LC, adrChild &c) {
    c = NULL;
    if (LC.first != NULL) {
        if (LC.first->next == NULL) {
            c = LC.first;
            LC.first = NULL;
        } else {
            adrChild q = LC.first;
            while (q->next->next != NULL) {
                q = q->next;
            }
            c = q->next;
            q->next = NULL;
        }
    }
}

void deleteAfterChild(ListChild &LC, adrChild prec, adrChild &c) {
    c = NULL;
    if (LC.first != NULL && prec != NULL && prec->next != NULL) {
        c = prec->next;
        prec->next = c->next;
        c->next = NULL;
    }
}

void deleteFirstRelasi(adrParent p, adrRelasi &r) {
    r = NULL;
    if (p != NULL && p->firstRelasi != NULL) {
        r = p->firstRelasi;
        p->firstRelasi = r->next;
        r->next = NULL;
    }
}

void deleteLastRelasi(adrParent p, adrRelasi &r) {
    r = NULL;
    if (p != NULL && p->firstRelasi != NULL) {
        if (p->firstRelasi->next == NULL) {
            r = p->firstRelasi;
            p->firstRelasi = NULL;
        } else {
            adrRelasi q = p->firstRelasi;
            while (q->next->next != NULL) {
                q = q->next;
            }
            r = q->next;
            q->next = NULL;
        }
    }
}

void deleteAfterRelasi(adrParent p, adrRelasi prec, adrRelasi &r) {
    r = NULL;
    if (p != NULL && p->firstRelasi != NULL && prec != NULL && prec->next != NULL) {
        r = prec->next;
        prec->next = r->next;
        r->next = NULL;
    }
}

void deleteAllRelasi(adrParent p) {
    if (p != NULL) {
        adrRelasi r = NULL;
        while (p->firstRelasi != NULL) {
            deleteFirstRelasi(p, r);
            delete r;
        }
    }
}

bool deleteRelasi(adrParent p, adrChild c) {
    bool sukses = false;
    if (p != NULL && c != NULL && p->firstRelasi != NULL) {
        adrRelasi r = p->firstRelasi;
        adrRelasi prec = NULL;
        bool found = false;

        while (r != NULL && !found) {
            if (r->lagu == c) {
                found = true;
            } else {
                prec = r;
                r = r->next;
            }
        }

        if (found) {
            adrRelasi del = NULL;
            if (prec == NULL) {
                deleteFirstRelasi(p, del);
            } else if (r->next == NULL) {
                deleteLastRelasi(p, del);
            } else {
                deleteAfterRelasi(p, prec, del);
            }
            delete del;
            sukses = true;
        }
    }
    return sukses;
}

bool deleteParentByUsername(ListParent &LP, string username) {
    bool sukses = false;
    string target = toLowerStr(username);
    adrParent p = LP.first;
    adrParent prec = NULL;
    bool found = false;

    while (p != NULL && !found) {
        if (toLowerStr(p->info.username) == target) {
            found = true;
        } else {
            prec = p;
            p = p->next;
        }
    }

    if (found) {
        deleteAllRelasi(p);
        adrParent del = NULL;
        if (prec == NULL) {
            deleteFirstParent(LP, del);
        } else if (p->next == NULL) {
            deleteLastParent(LP, del);
        } else {
            deleteAfterParent(LP, prec, del);
        }
        delete del;
        sukses = true;
    }

    return sukses;
}

bool deleteChildById(ListParent &LP, ListChild &LC, int id) {
    bool sukses = false;
    adrChild c = LC.first;
    adrChild prec = NULL;
    bool found = false;

    while (c != NULL && !found) {
        if (c->info.id == id) {
            found = true;
        } else {
            prec = c;
            c = c->next;
        }
    }

    if (found) {
        adrParent p = LP.first;
        while (p != NULL) {
            deleteRelasi(p, c);
            p = p->next;
        }

        adrChild del = NULL;
        if (prec == NULL) {
            deleteFirstChild(LC, del);
        } else if (c->next == NULL) {
            deleteLastChild(LC, del);
        } else {
            deleteAfterChild(LC, prec, del);
        }
        delete del;
        sukses = true;
    }

    return sukses;
}

adrParent searchParent(ListParent LP, string username) {
    string target = toLowerStr(username);
    adrParent p = LP.first;
    bool found = false;
    while (p != NULL && !found) {
        if (toLowerStr(p->info.username) == target) {
            found = true;
        } else {
            p = p->next;
        }
    }
    return p;
}

adrChild searchChild(ListChild LC, int id) {
    adrChild c = LC.first;
    bool found = false;
    while (c != NULL && !found) {
        if (c->info.id == id) {
            found = true;
        } else {
            c = c->next;
        }
    }
    return c;
}

bool isRelated(adrParent p, adrChild c) {
    bool found = false;
    if (p != NULL && c != NULL) {
        adrRelasi r = p->firstRelasi;
        while (r != NULL && !found) {
            if (r->lagu == c) {
                found = true;
            } else {
                r = r->next;
            }
        }
    }
    return found;
}

void printAllParent(ListParent LP) {
    if (isEmptyParent(LP)) {
        cout << "Daftar pengguna masih kosong." << endl;
    } else {
        cout << "\n-- Daftar Pengguna --" << endl;
        cout << left << setw(4) << "No"
             << setw(15) << "Username"
             << setw(20) << "Nama"
             << setw(12) << "Tipe Akun"
             << right << setw(8) << "Lagu" << left << endl;
        cout << "-----------------------------------------------------------" << endl;

        adrParent p = LP.first;
        int no = 1;
        while (p != NULL) {
            cout << left << setw(4) << no
                 << setw(15) << p->info.username
                 << setw(20) << p->info.nama
                 << setw(12) << p->info.tipe_akun
                 << right << setw(8) << countChildOfParent(p) << left << endl;
            p = p->next;
            no++;
        }
    }
}

void printAllChild(ListChild LC) {
    if (isEmptyChild(LC)) {
        cout << "Daftar lagu masih kosong." << endl;
    } else {
        cout << "\n-- Katalog Lagu --" << endl;
        cout << left << setw(6) << "ID"
             << setw(25) << "Judul"
             << setw(18) << "Penyanyi"
             << setw(12) << "Genre"
             << setw(8) << "Durasi" << endl;
        cout << "---------------------------------------------------------------------" << endl;

        adrChild c = LC.first;
        while (c != NULL) {
            cout << left << setw(6) << c->info.id
                 << setw(25) << c->info.judul
                 << setw(18) << c->info.penyanyi
                 << setw(12) << c->info.genre
                 << setw(8) << formatDuration(c->info.durasi) << endl;
            c = c->next;
        }
    }
}

void printPlaylist(adrParent p) {
    if (p == NULL) {
        cout << "Pengguna tidak ditemukan." << endl;
    } else {
        cout << "\nPlaylist @" << p->info.username << " (" << p->info.nama
             << " - " << p->info.tipe_akun << ")" << endl;

        if (isEmptyRelasi(p)) {
            cout << "Playlist masih kosong." << endl;
        } else {
            cout << left << setw(6) << "ID"
                 << setw(25) << "Judul"
                 << setw(18) << "Penyanyi"
                 << setw(12) << "Genre"
                 << setw(8) << "Durasi" << endl;
            cout << "---------------------------------------------------------------------" << endl;

            adrRelasi r = p->firstRelasi;
            while (r != NULL) {
                if (r->lagu != NULL) {
                    cout << left << setw(6) << r->lagu->info.id
                         << setw(25) << r->lagu->info.judul
                         << setw(18) << r->lagu->info.penyanyi
                         << setw(12) << r->lagu->info.genre
                         << setw(8) << formatDuration(r->lagu->info.durasi) << endl;
                }
                r = r->next;
            }
            cout << "Total lagu: " << countChildOfParent(p)
                 << " | Total durasi: " << formatDuration(totalPlaylistDuration(p)) << endl;
        }
    }
}

void printAllParentWithChild(ListParent LP) {
    if (isEmptyParent(LP)) {
        cout << "Daftar pengguna masih kosong." << endl;
    } else {
        cout << "\n-- Pengguna beserta Playlist --" << endl;
        adrParent p = LP.first;
        int no = 1;
        while (p != NULL) {
            cout << no << ". @" << p->info.username << " (" << p->info.nama
                 << ", " << p->info.tipe_akun << ")" << endl;
            if (isEmptyRelasi(p)) {
                cout << "   (playlist kosong)" << endl;
            } else {
                adrRelasi r = p->firstRelasi;
                while (r != NULL) {
                    if (r->lagu != NULL) {
                        cout << "   - [" << r->lagu->info.id << "] "
                             << r->lagu->info.judul << " - " << r->lagu->info.penyanyi
                             << " (" << r->lagu->info.genre << ", "
                             << formatDuration(r->lagu->info.durasi) << ")" << endl;
                    }
                    r = r->next;
                }
            }
            p = p->next;
            no++;
        }
    }
}

void printAllChildWithParent(ListParent LP, ListChild LC) {
    if (isEmptyChild(LC)) {
        cout << "Daftar lagu masih kosong." << endl;
    } else {
        cout << "\n-- Lagu beserta Pengguna Penyimpannya --" << endl;
        adrChild c = LC.first;
        int no = 1;
        while (c != NULL) {
            int jml = countParentOfChild(LP, c);
            cout << no << ". [" << c->info.id << "] "
                 << c->info.judul << " - " << c->info.penyanyi
                 << " (" << jml << " pengguna)" << endl;

            if (jml == 0) {
                cout << "   (belum disimpan pengguna)" << endl;
            } else {
                adrParent p = LP.first;
                while (p != NULL) {
                    if (isRelated(p, c)) {
                        cout << "   - @" << p->info.username << " (" << p->info.nama << ")" << endl;
                    }
                    p = p->next;
                }
            }
            c = c->next;
            no++;
        }
    }
}

int countChildOfParent(adrParent p) {
    int total = 0;
    if (p != NULL) {
        adrRelasi r = p->firstRelasi;
        while (r != NULL) {
            total++;
            r = r->next;
        }
    }
    return total;
}

int countParentOfChild(ListParent LP, adrChild c) {
    int total = 0;
    if (c != NULL) {
        adrParent p = LP.first;
        while (p != NULL) {
            if (isRelated(p, c)) {
                total++;
            }
            p = p->next;
        }
    }
    return total;
}

void printMostSavedSongs(ListParent LP, ListChild LC) {
    if (isEmptyChild(LC)) {
        cout << "Katalog lagu masih kosong." << endl;
    } else {
        int maks = 0;
        adrChild c = LC.first;
        while (c != NULL) {
            int jml = countParentOfChild(LP, c);
            if (jml > maks) {
                maks = jml;
            }
            c = c->next;
        }

        if (maks == 0) {
            cout << "Belum ada lagu yang disimpan pengguna." << endl;
        } else {
            cout << "\n-- Lagu Paling Populer (" << maks << " pengguna) --" << endl;
            cout << left << setw(6) << "ID"
                 << setw(25) << "Judul"
                 << setw(18) << "Penyanyi"
                 << setw(12) << "Genre"
                 << right << setw(10) << "Disimpan" << left << endl;
            cout << "-----------------------------------------------------------------------" << endl;

            c = LC.first;
            while (c != NULL) {
                int jml = countParentOfChild(LP, c);
                if (jml == maks) {
                    cout << left << setw(6) << c->info.id
                         << setw(25) << c->info.judul
                         << setw(18) << c->info.penyanyi
                         << setw(12) << c->info.genre
                         << right << setw(10) << jml << left << endl;
                }
                c = c->next;
            }
        }
    }
}

void printRecommendations(adrParent p, ListChild LC) {
    if (p == NULL) {
        cout << "Pengguna tidak ditemukan." << endl;
    } else if (isEmptyRelasi(p)) {
        cout << "Playlist @" << p->info.username << " masih kosong." << endl;
    } else {
        int cap = countChildOfParent(p);
        string *genreAsli = new string[cap];
        string *genreKey = new string[cap];
        int *hitung = new int[cap];
        int banyakGenre = 0;

        adrRelasi r = p->firstRelasi;
        while (r != NULL) {
            if (r->lagu != NULL) {
                string key = toLowerStr(r->lagu->info.genre);
                int idx = 0;
                bool ada = false;
                while (idx < banyakGenre && !ada) {
                    if (genreKey[idx] == key) {
                        ada = true;
                    } else {
                        idx++;
                    }
                }
                if (ada) {
                    hitung[idx]++;
                } else if (banyakGenre < cap) {
                    genreAsli[banyakGenre] = r->lagu->info.genre;
                    genreKey[banyakGenre] = key;
                    hitung[banyakGenre] = 1;
                    banyakGenre++;
                }
            }
            r = r->next;
        }

        int maks = 0;
        for (int i = 0; i < banyakGenre; i++) {
            if (hitung[i] > maks) {
                maks = hitung[i];
            }
        }

        if (maks == 0) {
            cout << "Playlist @" << p->info.username << " tidak memiliki lagu valid." << endl;
        } else {
            cout << "\n-- Rekomendasi untuk @" << p->info.username << " --" << endl;
            cout << "Genre dominan (" << maks << " lagu): ";
            bool pertama = true;
            for (int i = 0; i < banyakGenre; i++) {
                if (hitung[i] == maks) {
                    if (!pertama) {
                        cout << ", ";
                    }
                    cout << genreAsli[i];
                    pertama = false;
                }
            }
            cout << endl;

            int ketemu = 0;
            adrChild c = LC.first;
            while (c != NULL) {
                if (!isRelated(p, c)) {
                    string keyLagu = toLowerStr(c->info.genre);
                    int k = 0;
                    bool cocok = false;
                    while (k < banyakGenre && !cocok) {
                        if (hitung[k] == maks && genreKey[k] == keyLagu) {
                            cocok = true;
                        } else {
                            k++;
                        }
                    }
                    if (cocok) {
                        if (ketemu == 0) {
                            cout << left << setw(6) << "ID"
                                 << setw(25) << "Judul"
                                 << setw(18) << "Penyanyi"
                                 << setw(12) << "Genre"
                                 << setw(8) << "Durasi" << endl;
                            cout << "---------------------------------------------------------------------" << endl;
                        }
                        cout << left << setw(6) << c->info.id
                             << setw(25) << c->info.judul
                             << setw(18) << c->info.penyanyi
                             << setw(12) << c->info.genre
                             << setw(8) << formatDuration(c->info.durasi) << endl;
                        ketemu++;
                    }
                }
                c = c->next;
            }

            if (ketemu == 0) {
                cout << "Semua lagu dengan genre dominan tersebut sudah ada di playlist." << endl;
            }
        }

        delete[] genreAsli;
        delete[] genreKey;
        delete[] hitung;
    }
}

int totalPlaylistDuration(adrParent p) {
    int total = 0;
    if (p != NULL) {
        adrRelasi r = p->firstRelasi;
        while (r != NULL) {
            if (r->lagu != NULL) {
                total += r->lagu->info.durasi;
            }
            r = r->next;
        }
    }
    return total;
}

void printCommonSongs(adrParent p1, adrParent p2) {
    if (p1 == NULL || p2 == NULL) {
        cout << "Pengguna tidak ditemukan." << endl;
    } else if (p1 == p2) {
        cout << "Masukkan dua username yang berbeda." << endl;
    } else {
        cout << "\n-- Lagu yang Sama (@" << p1->info.username << " & @" << p2->info.username << ") --" << endl;
        int ketemu = 0;
        adrRelasi r = p1->firstRelasi;
        while (r != NULL) {
            if (r->lagu != NULL && isRelated(p2, r->lagu)) {
                if (ketemu == 0) {
                    cout << left << setw(6) << "ID"
                         << setw(25) << "Judul"
                         << setw(18) << "Penyanyi"
                         << setw(12) << "Genre"
                         << setw(8) << "Durasi" << endl;
                    cout << "---------------------------------------------------------------------" << endl;
                }
                cout << left << setw(6) << r->lagu->info.id
                     << setw(25) << r->lagu->info.judul
                     << setw(18) << r->lagu->info.penyanyi
                     << setw(12) << r->lagu->info.genre
                     << setw(8) << formatDuration(r->lagu->info.durasi) << endl;
                ketemu++;
            }
            r = r->next;
        }

        if (ketemu == 0) {
            cout << "Tidak ada lagu yang sama di antara keduanya." << endl;
        }
    }
}

string formatDuration(int detik) {
    if (detik < 0) {
        detik = 0;
    }
    int menit = detik / 60;
    int sisa = detik % 60;
    string hasil = to_string(menit) + ":";
    if (sisa < 10) {
        hasil += "0";
    }
    hasil += to_string(sisa);
    return hasil;
}

string toLowerStr(string teks) {
    string hasil = teks;
    for (int i = 0; i < (int)hasil.length(); i++) {
        if (hasil[i] >= 'A' && hasil[i] <= 'Z') {
            hasil[i] = (char)(hasil[i] - 'A' + 'a');
        }
    }
    return hasil;
}

void clearListParent(ListParent &LP) {
    adrParent p = NULL;
    while (LP.first != NULL) {
        deleteFirstParent(LP, p);
        deleteAllRelasi(p);
        delete p;
    }
}

void clearListChild(ListChild &LC) {
    adrChild c = NULL;
    while (LC.first != NULL) {
        deleteFirstChild(LC, c);
        delete c;
    }
}
