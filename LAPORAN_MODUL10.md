# <h1 align="center">Laporan Praktikum Modul 10 Struktur Data </h1>
<p align="center">Fadriano Bumindra Abiyyu - 109082500170</p>

## Dasar Teori
### A. Rekursif <br/>
Rekursif adalah proses pengulangan dengan cara fungsi memanggil dirinya sendiri[2][3]. Sub program rekursif harus memiliki dua bagian yaitu kondisi khusus(base case) yang menghentikan pemanggilan dan pemanggilan diri sendiri(recursive case)[3].
#### 1. Base Case
Base case adalah kondisi yang membuat pemanggilan fungsi berhenti[3].
#### 2. Recursive Case
Recursive case adalah bagian ketika fungsi memanggil dirinya sendiri dengan parameter yang sesuai[3].
### B. Tree <br/>
Binary Search Tree (BST) adalah binary tree yang terurut, yaitu anak kiri lebih kecil dari parent dan anak kanan lebih besar dari parent[1][3].
#### 1. Binary Search Tree
Queue disusun dari elemen yang saling terhubung lewat pointer next, dengan pointer Head dan Tail sebagai penanda, sehingga ukurannya dapat berubah[3].
#### 2. Traversal
Traversal adalah cara mengunjungi seluruh node pada tree, yaitu pre-order (root, kiri, kanan), in-order (kiri, root, kanan), dan post-order (kiri, kanan, root)[2][3].

## Guided 1

### rekursif.h

```C++
#ifndef REKURSIF_H
#define REKURSIF_H

// Deklarasi fungsi rekursif pangkat 2.
int pangkat_2(int x);

#endif
```
Kode tersebut berisi deklarasi fungsi rekursif pangkat_2 yang menerima satu parameter bertipe integer. File ini memakai #ifndef agar header tidak terbaca dua kali.

### rekursif.cpp

```C++
#include "rekursif.h"

//Implementasi fungsi rekursif pangkat 2.
int pangkat_2(int x) {
    // Kondisi khusus (base case)
    if (x == 0) {
        return 1;
    }
    // Pemanggilan fungsi itu sendiri (recursive case)
    else {
        return 2 * pangkat_2(x - 1);
    }
}
```
Kode tersebut berisi implementasi fungsi pangkat_2 secara rekursif. Jika x bernilai 0 fungsi mengembalikan 1 (base case), jika tidak fungsi mengembalikan 2 dikali pangkat_2(x - 1) (recursive case).

### main.cpp 

```C++
#include <iostream>
#include "rekursif.h"

using namespace std;

int main() {
  int x;

  cout << "Menghitung pangkat 2 secara rekursif" << endl;
  cout << "Masukkan nilai x: ";
  cin >> x;

  if (x < 0) {
    cout << "Nilai x harus lebih besar atau sama dengan 0." << endl;
  } else {
    cout << "2" << x << " = " << pangkat_2(x) << endl;
  }

  return 0;
}
```
Kode tersebut berisi program utama yang meminta nilai x dari pengguna. Jika x kurang dari 0 program menampilkan pesan kesalahan, jika tidak program memanggil pangkat_2 dan menampilkan hasilnya.

## Guided 2

### bst.h

```C++
#ifndef BST_H
#define BST_H
#define Nil NULL

#include <iostream>
using namespace std;

typedef struct BST *node;

struct BST
{
  int angka;
  node left, right;
};

typedef node BinTree;

bool IsEmpty(BinTree tree);
void createTree(BinTree &tree);
node alokasi(int angka);
void dealokasi(node nodeHapus);

void insertNode(BinTree &tree, node nodeBaru);
void searchByData(BinTree tree, int angka);
void preOrder(BinTree tree);
void inOrder(BinTree tree);
void postOrder(BinTree tree);

bool deleteNode(BinTree &tree, int angka);
node mostRight(BinTree tree);
node mostLeft(BinTree tree);
void deleteTree(BinTree &tree);
int size(BinTree tree);
int height(BinTree tree);
#endif
```
Kode tersebut berisi deklarasi struct BST yang memiliki data angka serta pointer left dan right. File ini juga memuat prototype fungsi seperti insertNode, searchByData, traversal, deleteNode, mostLeft, mostRight, size, dan height.

### bst.cpp

```C++
#include "bst.h"
#include <iostream>

using namespace std;
// NOTE : parameter tree disini maksudnya merujuk ke node; baik itu node root atau node lain dari tree

bool isEmpty(BinTree tree)
{
    if (tree == Nil)
    {
        return true;
    }
    else
    {
        return false;
    }
}

void createTree(BinTree &tree)
{
    tree = Nil;
}

node alokasi(int angkaInput)
{
    node nodeBaru = new BST;
    nodeBaru->angka = angkaInput;
    nodeBaru->left = Nil;
    nodeBaru->right = Nil;
    return nodeBaru;
}

void dealokasi(node nodeHapus)
{
    delete nodeHapus;
}

void insertNode(BinTree &tree, node nodeBaru)
{
    if (tree == Nil)
    {
        tree = nodeBaru;
        cout << "Node " << nodeBaru->angka << " berhasil ditambahkan ke dalam tree!" << endl;
        return;
    }
    else if (nodeBaru->angka < tree->angka)
    {
        insertNode(tree->left, nodeBaru);
    }
    else if (nodeBaru->angka > tree->angka)
    {
        insertNode(tree->right, nodeBaru);
    }
}

void searchByData(BinTree tree, int angkaCari)
{
    if (isEmpty(tree) == true)
    {
        cout << "Tree kosong!" << endl;
    }
    else
    {
        node nodeBantu = tree;
        node parent = Nil;
        bool ketemu = false;
        while (nodeBantu != Nil)
        {
            if (angkaCari < nodeBantu->angka)
            {
                parent = nodeBantu;
                nodeBantu = nodeBantu->left;
            }
            else if (angkaCari > nodeBantu->angka)
            {
                parent = nodeBantu;
                nodeBantu = nodeBantu->right;
            }
            else if (angkaCari == nodeBantu->angka)
            {
                ketemu = true;
                break;
            }
        }
        if (ketemu == false)
        {
            cout << "Data tidak ditemukan" << endl;
        }
        else if (ketemu == true)
        {
            cout << "Data ditemukan didalam tree!" << endl;
            cout << "Data Angka : " << nodeBantu->angka << endl;

            // menampilkan parentnya & pengecekan sibling
            node sibling = Nil;
            if (parent != Nil)
            {
                cout << "Parent : " << parent->angka << endl;
                if (parent->left == nodeBantu)
                {
                    sibling = parent->right;
                }
                else if (parent->right == nodeBantu)
                {
                    sibling = parent->left;
                }
            }
            else
            {
                cout << "Parent : - (node root)" << endl;
            }

            // menampilkan siblingnya
            if (sibling != Nil)
            {
                cout << "Sibling : " << sibling->angka << endl;
            }
            else
            {
                cout << "Sibling : - " << endl;
            }

            // menampilkan childnya
            if (nodeBantu->left != Nil)
            {
                cout << "Child kiri : " << nodeBantu->left->angka << endl;
            }
            else if (nodeBantu->left == Nil)
            {
                cout << "Child kiri : -" << endl;
            }
            if (nodeBantu->right != Nil)
            {
                cout << "Child kanan : " << nodeBantu->right->angka << endl;
            }
            else if (nodeBantu->right == Nil)
            {
                cout << "Child kanan : -" << endl;
            }
        }
    }
}

void preOrder(BinTree tree)
{ // tengah - kiri - kanan atau root - child kiri - child kanan
    if (tree == Nil)
    {
        return;
    }
    cout << tree->angka << " - ";
    preOrder(tree->left);
    preOrder(tree->right);
}

void inOrder(BinTree tree)
{ // kiri - tengah - kanan atau child kiri - root - child kanan
    if (tree == Nil)
    {
        return;
    }
    inOrder(tree->left);
    cout << tree->angka << " - ";
    inOrder(tree->right);
}

void postOrder(BinTree tree)
{ // kiri - kanan - tengah atau child kiri - child kanan - root
    if (tree == Nil)
    {
        return;
    }
    postOrder(tree->left);
    postOrder(tree->right);
    cout << tree->angka << " - ";
}

bool deleteNode(BinTree &tree, int angka)
{
    if (tree == Nil)
    {
        return false; // data tidak ditemukan di subtree ini
    }
    else
    {
        if (angka < tree->angka)
        {
            return deleteNode(tree->left, angka);
        }
        else if (angka > tree->angka)
        {
            return deleteNode(tree->right, angka);
        }
        else
        {
            // jika node yang mau dihapus ditemukan
            // Case 1 : node yang mau dihapus adalah leaf
            if (tree->left == Nil && tree->right == Nil)
            {
                node tmp = tree;
                tree = Nil;
                dealokasi(tmp);
            }
            // Case 2 : node yang mau dihapus hanya punya right child
            else if (tree->left == Nil)
            {
                node tmp = tree;
                tree = tree->right;
                dealokasi(tmp);
            }
            // Case 3 : node yang mau dihapus hanya punya left child
            else if (tree->right == Nil)
            {
                node tmp = tree;
                tree = tree->left;
                dealokasi(tmp);
            }
            // Case 4 : jika node yang mau dihapus punya dua child, maka ambil mostleft dari subtree kanan untuk menggantikan node yang mau dihapus
            else
            {
                // mostleft dari subtree kanan = node successor (node penerus)
                node successor = mostLeft(tree->right);
                // salin data successor ke node saat ini
                tree->angka = successor->angka;
                // hapus successor pada subtree kanan
                return deleteNode(tree->right, successor->angka);
            }
            return true; // berhasil dihapus
        }
    }
}

node mostRight(BinTree tree)
{
    while (tree->right != Nil)
    {
        tree = tree->right;
    }
    return tree;
}

node mostLeft(BinTree tree)
{
    while (tree->left != Nil)
    {
        tree = tree->left;
    }
    return tree;
}

void deleteTree(BinTree &tree)
{
    if (tree == Nil)
    {
        return;
    }
    else
    {
        deleteTree(tree->left);
        deleteTree(tree->right);
        dealokasi(tree);
        tree = Nil;
    }
}

int size(BinTree tree)
{ // mengembalikan jumlah semua node
    if (isEmpty(tree) == true)
    {
        return 0;
    }
    else
    {
        return 1 + size(tree->left) + size(tree->right);
    }
    cout << endl;
}

int height(BinTree tree)
{ // mengembalikan jumlah level tree
    if (isEmpty(tree) == true)
    {
        return -1; // tree kosong jika height = -1
    }
    else
    {
        int hl = height(tree->left);
        int hr = height(tree->right);
        int maxHeight;
        if (hl > hr)
        {
            maxHeight = hl;
        }
        else
        {
            maxHeight = hr;
        }
        return 1 + maxHeight;
    }
    cout << endl;
}
```
Kode tersebut berisi implementasi seluruh fungsi pada Binary Search Tree secara rekursif. Fungsi insertNode memasukkan node sesuai aturan BST, deleteNode menangani empat kasus penghapusan, sedangkan preOrder, inOrder, dan postOrder menampilkan isi tree.

### main.cpp 

```C++
#include <iostream>
#include "bst.h"

using namespace std;

int main()
{
    BinTree tree;
    createTree(tree);

    int pilih, angka;

    do
    {
        cout << "========= MENU BST =========" << endl;
        cout << "1. Insert Node" << endl;
        cout << "2. Delete Node" << endl;
        cout << "3. Search Data" << endl;
        cout << "4. Tampilkan PreOrder" << endl;
        cout << "5. Tampilkan InOrder" << endl;
        cout << "6. Tampilkan PostOrder" << endl;
        cout << "7. Size Tree (jumlah node)" << endl;
        cout << "8. Height Tree (tinggi level)" << endl;
        cout << "9. Tampilkan mostright" << endl;
        cout << "10. Tampilkan mostleft" << endl;
        cout << "11. Delete Seluruh Tree" << endl;
        cout << "0. Keluar" << endl;
        cout << "pilihan anda : ";
        cin >> pilih;
        cout << endl;

        switch (pilih)
        {
        case 1:
            cout << "Masukkan angka: ";
            cin >> angka;
            insertNode(tree, alokasi(angka));
            cout << endl;
            break;

        case 2:
            if (tree == nullptr)
            {
                cout << "Tree kosong!" << endl;
            }
            else
            {
                cout << "Masukkan angka yang ingin dihapus: ";
                cin >> angka;
                if (deleteNode(tree, angka))
                {
                    cout << "Data " << angka << " berhasil dihapus!" << endl;
                }
                else
                {
                    cout << "Data " << angka << " tidak ditemukan!" << endl;
                }
            }
            cout << endl;
            break;

        case 3:
            if (tree == nullptr)
            {
                cout << "Tree kosong!" << endl;
            }
            else
            {
                cout << "Masukkan angka yang ingin dicari: ";
                cin >> angka;
                searchByData(tree, angka);
            }
            cout << endl;
            break;

        case 4:
            if (tree == nullptr)
            {
                cout << "Tree kosong!" << endl;
            }
            else
            {
                cout << "PreOrder : ";
                preOrder(tree);
                cout << endl;
            }
            cout << endl;
            break;

        case 5:
            if (tree == nullptr)
            {
                cout << "Tree kosong!" << endl;
            }
            else
            {
                cout << "InOrder : ";
                inOrder(tree);
                cout << endl;
            }
            cout << endl;
            break;

        case 6:
            if (tree == nullptr)
            {
                cout << "Tree kosong!" << endl;
            }
            else
            {
                cout << "PostOrder : ";
                postOrder(tree);
                cout << endl;
            }
            cout << endl;
            break;

        case 7:
            cout << "Size Tree = " << size(tree) << endl;
            cout << endl;
            break;

        case 8:
            cout << "Height Tree = " << height(tree) << endl;
            cout << endl;
            break;

        case 9:
            if (tree == nullptr)
            {
                cout << "Tree kosong!" << endl;
                cout << endl;
            }
            else
            {
                cout << "Mostright : " << mostRight(tree)->angka << endl;
                cout << endl;
            }
            break;

        case 10:
            if (tree == nullptr)
            {
                cout << "Tree kosong!" << endl;
                cout << endl;
            }
            else
            {
                cout << "Mostleft : " << mostLeft(tree)->angka << endl;
                cout << endl;
            }
            break;

        case 11:
            if (tree == nullptr)
            {
                cout << "Tree kosong!" << endl;
            }
            else
            {
                deleteTree(tree);
                cout << "Seluruh tree berhasil dihapus!" << endl;
            }
            cout << endl;
            break;

        case 0:
            cout << "Keluar dari program..." << endl;
            break;

        default:
            cout << "Pilihan tidak valid!" << endl;
            break;
        }

    } while (pilih != 0);

    return 0;
}
```
Kode tersebut berisi program utama berupa menu yang berulang sampai pengguna memilih 0. Setiap pilihan menu memanggil fungsi pada bst.cpp, seperti insert, delete, search, traversal, size, dan height.

## Unguided 

### 1. Buatlah ADT Binary Search Tree menggunakan Linked list sebagai berikut di dalam file “bstree.h”. Buatlah implementasi ADT Binary Search Tree pada file “bstree.cpp” dan cobalah hasil implementasi ADT pada file “main.cpp”.

### bstree.h

```C++
#ifndef BSTREE_H
#define BSTREE_H
#define Nil NULL

#include <iostream>
using namespace std;

typedef int infotype;
typedef struct Node *address;

struct Node {
    infotype info;
    address left, right;
};

address alokasi(infotype x);
void insertNode(address &root, infotype x);
address findNode(infotype x, address root);
void printInorder(address root);
#endif
```
### bstree.cpp

```C++
#include "bstree.h"

address alokasi(infotype x) {
    address P = new Node;
    P->info = x;
    P->left = Nil;
    P->right = Nil;
    return P;
}

void insertNode(address &root, infotype x) {
    if (root == Nil) {
        root = alokasi(x);
    } else if (x < root->info) {
        insertNode(root->left, x);
    } else if (x > root->info) {
        insertNode(root->right, x);
    }
}

address findNode(infotype x, address root) {
    if (root == Nil || root->info == x) {
        return root;
    } else if (x < root->info) {
        return findNode(x, root->left);
    } else {
        return findNode(x, root->right);
    }
}

void printInorder(address root) {
    if (root != Nil) {
        printInorder(root->left);
        cout << root->info << " - ";
        printInorder(root->right);
    }
}
```
### main.cpp

```C++
#include <iostream>
#include "bstree.h"

using namespace std;

int main() {
    cout << "Hello World" << endl;
    address root = Nil;
    insertNode(root, 1);
    insertNode(root, 2);
    insertNode(root, 6);
    insertNode(root, 4);
    insertNode(root, 5);
    insertNode(root, 3);
    insertNode(root, 6);
    insertNode(root, 7);
    printInorder(root);
    cout << endl;

    // pengujian findNode
    address P = findNode(5, root);
    if (P != Nil) {
        cout << "findNode(5) : ditemukan, info = " << P->info << endl;
    } else {
        cout << "findNode(5) : tidak ditemukan" << endl;
    }
    P = findNode(9, root);
    if (P != Nil) {
        cout << "findNode(9) : ditemukan, info = " << P->info << endl;
    } else {
        cout << "findNode(9) : tidak ditemukan" << endl;
    }
    return 0;
}
```

##### Output
![Screenshot Output Unguided 1](https://github.com/fadrianooo/Laporan-Praktikum-Modul10/blob/main/Output-Unguided/Output-Unguided1.png)

File bstree.h berisi deklarasi ADT Binary Search Tree. Struct Node menyimpan data info bertipe integer serta pointer left dan right untuk anak kiri dan anak kanan. File ini juga memuat prototype fungsi alokasi, insertNode, findNode, dan printInorder, serta Nil yang didefinisikan sebagai NULL.

File bstree.cpp berisi implementasi fungsi-fungsi pada ADT. Fungsi alokasi membuat node baru dengan left dan right bernilai Nil. Fungsi insertNode bekerja secara rekursif: jika root kosong maka node dibuat, jika x lebih kecil maka dimasukkan ke subtree kiri, jika lebih besar maka ke subtree kanan, dan data yang sama diabaikan. Fungsi findNode mencari nilai secara rekursif dengan aturan yang sama dan mengembalikan alamat node atau Nil jika tidak ditemukan. Fungsi printInorder menampilkan anak kiri, root, lalu anak kanan sehingga data tampil terurut dari yang terkecil.

File main.cpp berisi program utama yang membuat root bernilai Nil, lalu memasukkan data 1, 2, 6, 4, 5, 3, 6, dan 7. Angka 6 yang kedua tidak dimasukkan karena sudah ada, sehingga tree hanya berisi 7 node. Setelah itu printInorder menampilkan data terurut 1 sampai 7. Terakhir findNode digunakan untuk mencari angka 5 yang ditemukan dan angka 9 yang tidak ditemukan.

### 2. Buatlah fungsi untuk menghitung jumlah node dengan fungsi berikut: fungsi hitungJumlahNode( root:address ) : integer /* fungsi mengembalikan integer banyak node yang ada di dalam BST*/, fungsi hitungTotalInfo( root:address, start:integer ) : integer /* fungsi mengembalikan jumlah (total) info dari node-node yang ada di dalam BST*/, fungsi hitungKedalaman( root:address, start:integer ) : integer /* fungsi rekursif mengembalikan integer kedalaman maksimal dari binary tree */.

### bstree.h

```C++
#ifndef BSTREE_H
#define BSTREE_H
#define Nil NULL

#include <iostream>
using namespace std;

typedef int infotype;
typedef struct Node *address;

struct Node {
    infotype info;
    address left, right;
};

address alokasi(infotype x);
void insertNode(address &root, infotype x);
address findNode(infotype x, address root);
void printInorder(address root);
int hitungJumlahNode(address root);
int hitungTotalInfo(address root, int start);
int hitungKedalaman(address root, int start);
#endif
```
### bstree.cpp

```C++
#include "bstree.h"

address alokasi(infotype x) {
    address P = new Node;
    P->info = x;
    P->left = Nil;
    P->right = Nil;
    return P;
}

void insertNode(address &root, infotype x) {
    if (root == Nil) {
        root = alokasi(x);
    } else if (x < root->info) {
        insertNode(root->left, x);
    } else if (x > root->info) {
        insertNode(root->right, x);
    }
}

address findNode(infotype x, address root) {
    if (root == Nil || root->info == x) {
        return root;
    } else if (x < root->info) {
        return findNode(x, root->left);
    } else {
        return findNode(x, root->right);
    }
}

void printInorder(address root) {
    if (root != Nil) {
        printInorder(root->left);
        cout << root->info << " - ";
        printInorder(root->right);
    }
}

int hitungJumlahNode(address root) {
    if (root == Nil) {
        return 0;
    }
    return 1 + hitungJumlahNode(root->left) + hitungJumlahNode(root->right);
}

int hitungTotalInfo(address root, int start) {
    if (root == Nil) {
        return start;
    }
    start = start + root->info;
    start = hitungTotalInfo(root->left, start);
    return hitungTotalInfo(root->right, start);
}

int hitungKedalaman(address root, int start) {
    if (root == Nil) {
        return start;
    }
    int kiri = hitungKedalaman(root->left, start + 1);
    int kanan = hitungKedalaman(root->right, start + 1);
    if (kiri > kanan) {
        return kiri;
    }
    return kanan;
}
```
### main.cpp

```C++
#include <iostream>
#include "bstree.h"

using namespace std;

int main() {
    cout << "Hello World" << endl;
    address root = Nil;
    insertNode(root, 1);
    insertNode(root, 2);
    insertNode(root, 6);
    insertNode(root, 4);
    insertNode(root, 5);
    insertNode(root, 3);
    insertNode(root, 6);
    insertNode(root, 7);
    printInorder(root);
    cout << "\n";
    cout << "kedalaman : " << hitungKedalaman(root, 0) << endl;
    cout << "jumlah node : " << hitungJumlahNode(root) << endl;
    cout << "total : " << hitungTotalInfo(root, 0) << endl;
    return 0;
}
```

##### Output
![Screenshot Output Unguided 2](https://github.com/fadrianooo/Laporan-Praktikum-Modul10/blob/main/Output-Unguided/Output-Unguided2.png)

File bstree.h berisi deklarasi yang sama seperti pada Unguided 1 dengan tambahan prototype fungsi hitungJumlahNode, hitungTotalInfo, dan hitungKedalaman.

File bstree.cpp berisi implementasi ADT sebelumnya dengan tambahan tiga fungsi rekursif. Fungsi hitungJumlahNode mengembalikan 0 jika root kosong, jika tidak maka hasilnya 1 ditambah jumlah node di subtree kiri dan kanan. Fungsi hitungTotalInfo memakai parameter start sebagai penampung jumlah: info setiap node ditambahkan ke start, lalu dilanjutkan ke subtree kiri dan kanan. Fungsi hitungKedalaman memakai start sebagai penanda level: setiap turun satu anak, start bertambah 1, dan nilai terbesar antara sisi kiri dan kanan yang dikembalikan.

File main.cpp berisi program utama yang membentuk tree dengan data yang sama seperti Unguided 1, lalu menampilkan hasil ketiga fungsi. Kedalaman bernilai 5 karena jalur terpanjang adalah 1, 2, 6, 4, dan 5. Jumlah node bernilai 7, dan total info bernilai 28 yang berasal dari 1 + 2 + 3 + 4 + 5 + 6 + 7.

### 3. Print tree secara pre-order dan post-order.

### bstree.h

```C++
#ifndef BSTREE_H
#define BSTREE_H
#define Nil NULL

#include <iostream>
using namespace std;

typedef int infotype;
typedef struct Node *address;

struct Node {
    infotype info;
    address left, right;
};

address alokasi(infotype x);
void insertNode(address &root, infotype x);
address findNode(infotype x, address root);
void printInorder(address root);
int hitungJumlahNode(address root);
int hitungTotalInfo(address root, int start);
int hitungKedalaman(address root, int start);
void printPreorder(address root);
void printPostorder(address root);
#endif
```

### bstree.cpp

```C++
#include "bstree.h"

address alokasi(infotype x) {
    address P = new Node;
    P->info = x;
    P->left = Nil;
    P->right = Nil;
    return P;
}

void insertNode(address &root, infotype x) {
    if (root == Nil) {
        root = alokasi(x);
    } else if (x < root->info) {
        insertNode(root->left, x);
    } else if (x > root->info) {
        insertNode(root->right, x);
    }
}

address findNode(infotype x, address root) {
    if (root == Nil || root->info == x) {
        return root;
    } else if (x < root->info) {
        return findNode(x, root->left);
    } else {
        return findNode(x, root->right);
    }
}

void printInorder(address root) {
    if (root != Nil) {
        printInorder(root->left);
        cout << root->info << " - ";
        printInorder(root->right);
    }
}

int hitungJumlahNode(address root) {
    if (root == Nil) {
        return 0;
    }
    return 1 + hitungJumlahNode(root->left) + hitungJumlahNode(root->right);
}

int hitungTotalInfo(address root, int start) {
    if (root == Nil) {
        return start;
    }
    start = start + root->info;
    start = hitungTotalInfo(root->left, start);
    return hitungTotalInfo(root->right, start);
}

int hitungKedalaman(address root, int start) {
    if (root == Nil) {
        return start;
    }
    int kiri = hitungKedalaman(root->left, start + 1);
    int kanan = hitungKedalaman(root->right, start + 1);
    if (kiri > kanan) {
        return kiri;
    }
    return kanan;
}

void printPreorder(address root) {
    if (root != Nil) {
        cout << root->info << " - ";
        printPreorder(root->left);
        printPreorder(root->right);
    }
}

void printPostorder(address root) {
    if (root != Nil) {
        printPostorder(root->left);
        printPostorder(root->right);
        cout << root->info << " - ";
    }
}
```
### main.cpp

```C++
#include <iostream>
#include "bstree.h"

using namespace std;

int main() {
    address root = Nil;
    insertNode(root, 6);
    insertNode(root, 4);
    insertNode(root, 7);
    insertNode(root, 2);
    insertNode(root, 5);
    insertNode(root, 1);
    insertNode(root, 3);

    cout << "Pre-order  : ";
    printPreorder(root);
    cout << endl;
    cout << "Post-order : ";
    printPostorder(root);
    cout << endl;
    return 0;
}
```

##### Output
![Screenshot Output Unguided 3](https://github.com/fadrianooo/Laporan-Praktikum-Modul10/blob/main/Output-Unguided/Output-Unguided3.png)

FIle bstree.h berisi deklarasi yang sama seperti pada Unguided 2 dengan tambahan prototype fungsi printPreorder dan printPostorder.

File bstree.cpp berisi implementasi ADT sebelumnya dengan tambahan dua fungsi traversal rekursif. Fungsi printPreorder menampilkan root terlebih dahulu, lalu subtree kiri, kemudian subtree kanan. Fungsi printPostorder menampilkan subtree kiri, subtree kanan, dan terakhir root.

File main.cpp berisi program utama yang membentuk tree sesuai Gambar 10-18 dengan memasukkan data 6, 4, 7, 2, 5, 1, dan 3. Dengan urutan tersebut, 6 menjadi root, 4 dan 7 menjadi anaknya, serta 2 dan 5 menjadi anak dari 4, dan 1 dan 3 menjadi anak dari 2. Hasil pre-order adalah 6, 4, 2, 1, 3, 5, 7 dan hasil post-order adalah 1, 3, 2, 5, 4, 7, 6.

## Kesimpulan
Rekursif adalah fungsi yang memanggil dirinya sendiri dan harus memiliki base case agar pemanggilan berhenti. Tree adalah struktur data non-linier, dan Binary Search Tree menyusun data dengan anak kiri lebih kecil serta anak kanan lebih besar dari parent. Pada praktikum ini dibuat operasi insert, search, hitung node, total info, kedalaman, dan traversal pre-order, in-order, serta post-order secara rekursif. Hasil percobaan menunjukkan bahwa rekursif membuat kode operasi tree menjadi lebih singkat dan mudah dibaca.

## Referensi
[1] Rachman, M. M., Wati, L., & Wardani, M. K. (2025). "Pemanfaatan Teknologi AI ChatGPT untuk Mendukung Pemahaman Dasar Pemrograman". CITIZEN: Jurnal Ilmiah Multidisiplin Indonesia, Vol. 5, No. 4, hlm. 1055-1063. DOI: https://doi.org/10.53866/jimi.v5i4.948. Diakses pada 7 Desember 2026 melalui https://pdfs.semanticscholar.org/3047/4bb7bf806fa2b9b6368241f5be0962d083d9.pdf. <br>
[2] Li, H. (2016). "Binary Tree's Recursion Traversal Algorithm and Its Improvement". Journal of Computer and Communications, Vol. 4, No. 7, hlm. 42-47. DOI: https://doi.org/10.4236/jcc.2016.47006. Diakses pada 7 Desember 2026 melalui https://www.scirp.org/journal/paperinformation?paperid=66739. <br>
[3] Fakultas Informatika, Telkom University. (n.d.). "Modul 10: Tree (Bagian Pertama)". Modul Praktikum Struktur Data. Informatics Lab.