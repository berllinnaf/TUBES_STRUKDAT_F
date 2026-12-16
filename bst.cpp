#include "bst.h"
#include <iomanip>

void printRowBST(infotypeBST x) {
    cout << left << setw(6) << x.id
         << setw(25) << x.judul
         << setw(18) << x.penyanyi
         << setw(12) << x.genre
         << setw(8) << formatDurationBST(x.durasi)
         << right << setw(8) << x.jumlah_diputar << left << endl;
}

void createTree(adrNode &root) {
    root = NULL;
}

bool isEmptyTree(adrNode root) {
    return root == NULL;
}

adrNode allocateNode(infotypeBST x) {
    adrNode p = new nodeBST;
    p->info = x;
    p->left = NULL;
    p->right = NULL;
    return p;
}

bool insertNode(adrNode &root, adrNode p) {
    bool sukses = false;
    if (p != NULL) {
        if (root == NULL) {
            root = p;
            sukses = true;
        } else if (p->info.id < root->info.id) {
            sukses = insertNode(root->left, p);
        } else if (p->info.id > root->info.id) {
            sukses = insertNode(root->right, p);
        }
    }
    return sukses;
}

adrNode searchNode(adrNode root, int id) {
    adrNode p = root;
    bool found = false;
    while (p != NULL && !found) {
        if (id == p->info.id) {
            found = true;
        } else if (id < p->info.id) {
            p = p->left;
        } else {
            p = p->right;
        }
    }
    return p;
}

adrNode findMin(adrNode root) {
    adrNode p = root;
    if (p != NULL) {
        while (p->left != NULL) {
            p = p->left;
        }
    }
    return p;
}

adrNode findMax(adrNode root) {
    adrNode p = root;
    if (p != NULL) {
        while (p->right != NULL) {
            p = p->right;
        }
    }
    return p;
}

void deleteNode(adrNode &root, int id, bool &deleted) {
    if (root == NULL) {
        deleted = false;
    } else if (id < root->info.id) {
        deleteNode(root->left, id, deleted);
    } else if (id > root->info.id) {
        deleteNode(root->right, id, deleted);
    } else {
        deleted = true;
        if (root->left == NULL && root->right == NULL) {
            delete root;
            root = NULL;
        } else if (root->left == NULL) {
            adrNode temp = root;
            root = root->right;
            delete temp;
        } else if (root->right == NULL) {
            adrNode temp = root;
            root = root->left;
            delete temp;
        } else {
            adrNode succ = findMin(root->right);
            root->info = succ->info;
            bool dummy = false;
            deleteNode(root->right, succ->info.id, dummy);
        }
    }
}

void printInOrder(adrNode root) {
    if (root != NULL) {
        printInOrder(root->left);
        printRowBST(root->info);
        printInOrder(root->right);
    }
}

void printPreOrder(adrNode root) {
    if (root != NULL) {
        printRowBST(root->info);
        printPreOrder(root->left);
        printPreOrder(root->right);
    }
}

void printPostOrder(adrNode root) {
    if (root != NULL) {
        printPostOrder(root->left);
        printPostOrder(root->right);
        printRowBST(root->info);
    }
}

void printTraversal(adrNode root, int mode) {
    if (isEmptyTree(root)) {
        cout << "Katalog BST masih kosong." << endl;
    } else if (mode < 1 || mode > 3) {
        cout << "Mode traversal tidak valid." << endl;
    } else {
        if (mode == 1) {
            cout << "\n-- Traversal In-Order --" << endl;
        } else if (mode == 2) {
            cout << "\n-- Traversal Pre-Order --" << endl;
        } else {
            cout << "\n-- Traversal Post-Order --" << endl;
        }

        cout << left << setw(6) << "ID"
             << setw(25) << "Judul"
             << setw(18) << "Penyanyi"
             << setw(12) << "Genre"
             << setw(8) << "Durasi"
             << right << setw(8) << "Diputar" << left << endl;
        cout << "-----------------------------------------------------------------------------" << endl;

        if (mode == 1) {
            printInOrder(root);
        } else if (mode == 2) {
            printPreOrder(root);
        } else {
            printPostOrder(root);
        }
    }
}

int treeHeight(adrNode root) {
    int tinggi = 0;
    if (root != NULL) {
        int kiri = treeHeight(root->left);
        int kanan = treeHeight(root->right);
        if (kiri > kanan) {
            tinggi = 1 + kiri;
        } else {
            tinggi = 1 + kanan;
        }
    }
    return tinggi;
}

int countNodes(adrNode root) {
    int total = 0;
    if (root != NULL) {
        total = 1 + countNodes(root->left) + countNodes(root->right);
    }
    return total;
}

bool playSong(adrNode root, int id) {
    adrNode p = searchNode(root, id);
    bool sukses = false;
    if (p != NULL) {
        p->info.jumlah_diputar++;
        sukses = true;
    }
    return sukses;
}

void collectNodes(adrNode root, infotypeBST arr[], int &n, int maxCap) {
    if (root != NULL && n < maxCap) {
        collectNodes(root->left, arr, n, maxCap);
        if (n < maxCap) {
            arr[n] = root->info;
            n++;
        }
        collectNodes(root->right, arr, n, maxCap);
    }
}

void printTrending(adrNode root, int limit) {
    if (isEmptyTree(root)) {
        cout << "Katalog lagu masih kosong." << endl;
    } else if (limit <= 0) {
        cout << "Batas tampilan tidak valid." << endl;
    } else {
        int total = countNodes(root);
        infotypeBST *arr = new infotypeBST[total];
        int n = 0;
        collectNodes(root, arr, n, total);

        for (int i = 0; i < n - 1; i++) {
            int idxMax = i;
            for (int j = i + 1; j < n; j++) {
                if (arr[j].jumlah_diputar > arr[idxMax].jumlah_diputar ||
                    (arr[j].jumlah_diputar == arr[idxMax].jumlah_diputar && arr[j].id < arr[idxMax].id)) {
                    idxMax = j;
                }
            }
            if (idxMax != i) {
                infotypeBST temp = arr[i];
                arr[i] = arr[idxMax];
                arr[idxMax] = temp;
            }
        }

        int tampil = n;
        if (limit < tampil) {
            tampil = limit;
        }

        cout << "\n-- Top " << tampil << " Lagu Trending --" << endl;
        cout << left << setw(5) << "No"
             << setw(6) << "ID"
             << setw(25) << "Judul"
             << setw(18) << "Penyanyi"
             << setw(12) << "Genre"
             << right << setw(8) << "Diputar" << left << endl;
        cout << "--------------------------------------------------------------------------" << endl;

        for (int i = 0; i < tampil; i++) {
            cout << left << setw(5) << (i + 1)
                 << setw(6) << arr[i].id
                 << setw(25) << arr[i].judul
                 << setw(18) << arr[i].penyanyi
                 << setw(12) << arr[i].genre
                 << right << setw(8) << arr[i].jumlah_diputar << left << endl;
        }

        delete[] arr;
    }
}

void clearTree(adrNode &root) {
    if (root != NULL) {
        clearTree(root->left);
        clearTree(root->right);
        delete root;
        root = NULL;
    }
}

string formatDurationBST(int detik) {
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
