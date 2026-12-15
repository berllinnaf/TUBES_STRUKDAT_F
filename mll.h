#ifndef MLL_H
#define MLL_H

#include <iostream>
#include <string>

using namespace std;

struct Pengguna {
    string username;
    string nama;
    string tipe_akun;
};

struct Lagu {
    int id;
    string judul;
    string penyanyi;
    string genre;
    int durasi;
};

typedef Pengguna infotypeParent;
typedef Lagu infotypeChild;

typedef struct elmParent *adrParent;
typedef struct elmChild *adrChild;
typedef struct elmRelasi *adrRelasi;

struct elmRelasi {
    adrChild lagu;
    adrRelasi next;
};

struct elmParent {
    infotypeParent info;
    adrParent next;
    adrRelasi firstRelasi;
};

struct elmChild {
    infotypeChild info;
    adrChild next;
};

struct ListParent {
    adrParent first;
};

struct ListChild {
    adrChild first;
};

void createListParent(ListParent &LP);
void createListChild(ListChild &LC);
bool isEmptyParent(ListParent LP);
bool isEmptyChild(ListChild LC);
bool isEmptyRelasi(adrParent p);
adrParent allocateParent(infotypeParent x);
adrChild allocateChild(infotypeChild x);
adrRelasi allocateRelasi(adrChild c);
void insertFirstParent(ListParent &LP, adrParent p);
void insertLastChild(ListChild &LC, adrChild c);
void insertFirstRelasi(adrParent p, adrRelasi r);
void deleteFirstParent(ListParent &LP, adrParent &p);
void deleteLastParent(ListParent &LP, adrParent &p);
void deleteAfterParent(ListParent &LP, adrParent prec, adrParent &p);
void deleteFirstChild(ListChild &LC, adrChild &c);
void deleteLastChild(ListChild &LC, adrChild &c);
void deleteAfterChild(ListChild &LC, adrChild prec, adrChild &c);
void deleteFirstRelasi(adrParent p, adrRelasi &r);
void deleteLastRelasi(adrParent p, adrRelasi &r);
void deleteAfterRelasi(adrParent p, adrRelasi prec, adrRelasi &r);
void deleteAllRelasi(adrParent p);
bool deleteRelasi(adrParent p, adrChild c);
bool deleteParentByUsername(ListParent &LP, string username);
bool deleteChildById(ListParent &LP, ListChild &LC, int id);
adrParent searchParent(ListParent LP, string username);
adrChild searchChild(ListChild LC, int id);
bool isRelated(adrParent p, adrChild c);
void printAllParent(ListParent LP);
void printAllChild(ListChild LC);
void printPlaylist(adrParent p);
void printAllParentWithChild(ListParent LP);
void printAllChildWithParent(ListParent LP, ListChild LC);
int countChildOfParent(adrParent p);
int countParentOfChild(ListParent LP, adrChild c);
void printMostSavedSongs(ListParent LP, ListChild LC);
void printRecommendations(adrParent p, ListChild LC);
int totalPlaylistDuration(adrParent p);
void printCommonSongs(adrParent p1, adrParent p2);
string formatDuration(int detik);
string toLowerStr(string teks);
void clearListParent(ListParent &LP);
void clearListChild(ListChild &LC);

#endif
