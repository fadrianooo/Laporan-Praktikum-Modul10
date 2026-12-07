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