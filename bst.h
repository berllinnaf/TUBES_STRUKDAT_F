#ifndef BST_H
#define BST_H

#include <iostream>
#include <string>

using namespace std;

struct InfoLaguBST {
    int id;
    string judul;
    string penyanyi;
    string genre;
    int durasi;
    int jumlah_diputar;
};

typedef InfoLaguBST infotypeBST;
typedef struct nodeBST *adrNode;

struct nodeBST {
    infotypeBST info;
    adrNode left;
    adrNode right;
};

void createTree(adrNode &root);
bool isEmptyTree(adrNode root);
adrNode allocateNode(infotypeBST x);
bool insertNode(adrNode &root, adrNode p);
adrNode searchNode(adrNode root, int id);
adrNode findMin(adrNode root);
adrNode findMax(adrNode root);
void deleteNode(adrNode &root, int id, bool &deleted);
void printInOrder(adrNode root);
void printPreOrder(adrNode root);
void printPostOrder(adrNode root);
void printTraversal(adrNode root, int mode);
int treeHeight(adrNode root);
int countNodes(adrNode root);
bool playSong(adrNode root, int id);
void collectNodes(adrNode root, infotypeBST arr[], int &n, int maxCap);
void printTrending(adrNode root, int limit);
void clearTree(adrNode &root);
string formatDurationBST(int detik);

#endif
