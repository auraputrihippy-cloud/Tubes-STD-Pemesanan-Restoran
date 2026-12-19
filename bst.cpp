#include "bst.h"

// I.S.: Root BST tersedia. F.S.: Root bernilai Nil.
void createBST(adrBST &root) {
    root = Nil;
}

// I.S.: Data Order tersedia. F.S.: Alamat node BST baru dikembalikan.
adrBST allocateBST(infotypeOrder data) {
    adrBST node = new NodeBST;
    node->info = data;
    node->left = Nil;
    node->right = Nil;
    return node;
}

// I.S.: BST dan data Order tersedia. F.S.: Node disisipkan menurut nomor Order.
void insertBST(adrBST &root, infotypeOrder data) {
    if (root == Nil) {
        root = allocateBST(data);
    } else if (data.nomorOrder < root->info.nomorOrder) {
        insertBST(root->left, data);
    } else if (data.nomorOrder > root->info.nomorOrder) {
        insertBST(root->right, data);
    }
}

// I.S.: BST dan key tersedia. F.S.: Node yang cocok atau Nil dikembalikan.
adrBST searchBST(adrBST root, int nomorOrder) {
    adrBST curr = root;
    adrBST hasil = Nil;
    while (curr != Nil && hasil == Nil) {
        if (nomorOrder == curr->info.nomorOrder) {
            hasil = curr;
        } else if (nomorOrder < curr->info.nomorOrder) {
            curr = curr->left;
        } else {
            curr = curr->right;
        }
    }
    return hasil;
}

// I.S.: Root BST tersedia. F.S.: Node ber-key minimum atau Nil dikembalikan.
adrBST findMinBST(adrBST root) {
    adrBST curr = root;
    while (curr != Nil && curr->left != Nil) {
        curr = curr->left;
    }
    return curr;
}

// I.S.: Root BST tersedia. F.S.: Node ber-key maksimum atau Nil dikembalikan.
adrBST findMaxBST(adrBST root) {
    adrBST curr = root;
    while (curr != Nil && curr->right != Nil) {
        curr = curr->right;
    }
    return curr;
}

// I.S.: BST dan key tersedia. F.S.: Node dengan key tersebut dihapus jika ada.
void deleteBST(adrBST &root, int nomorOrder) {
    if (root != Nil) {
        if (nomorOrder < root->info.nomorOrder) {
            deleteBST(root->left, nomorOrder);
        } else if (nomorOrder > root->info.nomorOrder) {
            deleteBST(root->right, nomorOrder);
        } else {
            if (root->left == Nil && root->right == Nil) {
                delete root;
                root = Nil;
            }
            else if (root->left == Nil) {
                adrBST temp = root;
                root = root->right;
                delete temp;
            }
            else if (root->right == Nil) {
                adrBST temp = root;
                root = root->left;
                delete temp;
            }
            else {
                adrBST succ = findMinBST(root->right);
                root->info = succ->info;
                deleteBST(root->right, succ->info.nomorOrder);
            }
        }
    }
}

// I.S.: Node BST tersedia. F.S.: Kolom data node dicetak.
void cetakDataBST(adrBST node) {
    cout << node->info.nomorOrder << " | " << node->info.idPelanggan
         << " | " << node->info.waktuPesan << " | " << node->info.statusPesanan << "\n";
}

// I.S.: Root BST terdefinisi. F.S.: Isi BST dicetak secara in-order.
void inOrderBST(adrBST root) {
    if (root != Nil) {
        inOrderBST(root->left);
        cetakDataBST(root);
        inOrderBST(root->right);
    }
}

// I.S.: Root BST terdefinisi. F.S.: Isi BST dicetak secara pre-order.
void preOrderBST(adrBST root) {
    if (root != Nil) {
        cetakDataBST(root);
        preOrderBST(root->left);
        preOrderBST(root->right);
    }
}

// I.S.: Root BST terdefinisi. F.S.: Isi BST dicetak secara post-order.
void postOrderBST(adrBST root) {
    if (root != Nil) {
        postOrderBST(root->left);
        postOrderBST(root->right);
        cetakDataBST(root);
    }
}

// I.S.: Root BST terdefinisi. F.S.: Tinggi BST dikembalikan.
int heightBST(adrBST root) {
    int hasil = 0;
    if (root != Nil) {
        int kiri = heightBST(root->left);
        int kanan = heightBST(root->right);
        if (kiri > kanan) {
            hasil = 1 + kiri;
        } else {
            hasil = 1 + kanan;
        }
    }
    return hasil;
}

// I.S.: Root BST terdefinisi. F.S.: Jumlah node BST dikembalikan.
int countNodesBST(adrBST root) {
    int hasil = 0;
    if (root != Nil) {
        hasil = 1 + countNodesBST(root->left) + countNodesBST(root->right);
    }
    return hasil;
}

// I.S.: BST terdefinisi. F.S.: Statistik BST ditampilkan.
void showStatistikBST(adrBST root) {
    cout << "\n================ STATISTIK BST RIWAYAT ORDER ================" << endl;
    if (root == Nil) {
        cout << "BST masih kosong." << endl;
    } else {
        adrBST minNode = findMinBST(root);
        adrBST maxNode = findMaxBST(root);
        cout << "Nomor Order Minimum : #" << minNode->info.nomorOrder
             << " (Pelanggan: " << minNode->info.idPelanggan
             << ", Status: " << minNode->info.statusPesanan << ")" << endl;
        cout << "Nomor Order Maksimum: #" << maxNode->info.nomorOrder
             << " (Pelanggan: " << maxNode->info.idPelanggan
             << ", Status: " << maxNode->info.statusPesanan << ")" << endl;
        cout << "Tinggi Pohon (Height): " << heightBST(root) << endl;
        cout << "Jumlah Total Node    : " << countNodesBST(root) << endl;
    }
    cout << "=============================================================" << endl;
}

// I.S.: Root BST terdefinisi. F.S.: Semua node dilepas dan root menjadi Nil.
void deleteAllBST(adrBST &root) {
    if (root != Nil) {
        deleteAllBST(root->left);
        deleteAllBST(root->right);
        delete root;
        root = Nil;
    }
}
