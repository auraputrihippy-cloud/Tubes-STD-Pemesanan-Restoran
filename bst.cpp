#include "pemesanan.h"
#include <iomanip>

// I.S.: Root BST tersedia. F.S.: Root bernilai NULL.
void createBST(adrBST &root) {
    root = NULL;
}

// I.S.: Data Order tersedia. F.S.: Alamat node BST baru dikembalikan.
adrBST allocateBST(infotypeOrder data) {
    adrBST node = new NodeBST;
    node->info = data;
    node->left = NULL;
    node->right = NULL;
    return node;
}

// I.S.: BST dan data Order tersedia. F.S.: Node disisipkan menurut nomor Order.
void insertBST(adrBST &root, infotypeOrder data) {
    if (root == NULL) {
        root = allocateBST(data);
    } else if (data.nomorOrder < root->info.nomorOrder) {
        insertBST(root->left, data);
    } else if (data.nomorOrder > root->info.nomorOrder) {
        insertBST(root->right, data);
    }
}

// I.S.: BST dan key tersedia. F.S.: Node yang cocok atau NULL dikembalikan.
adrBST searchBST(adrBST root, int nomorOrder) {
    adrBST curr = root;
    adrBST hasil = NULL;
    while (curr != NULL && hasil == NULL) {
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

// I.S.: Root BST tersedia. F.S.: Node ber-key minimum atau NULL dikembalikan.
adrBST findMinBST(adrBST root) {
    adrBST curr = root;
    while (curr != NULL && curr->left != NULL) {
        curr = curr->left;
    }
    return curr;
}

// I.S.: Root BST tersedia. F.S.: Node ber-key maksimum atau NULL dikembalikan.
adrBST findMaxBST(adrBST root) {
    adrBST curr = root;
    while (curr != NULL && curr->right != NULL) {
        curr = curr->right;
    }
    return curr;
}

// I.S.: BST dan key tersedia. F.S.: Node dengan key tersebut dihapus jika ada.
void deleteBST(adrBST &root, int nomorOrder) {
    if (root != NULL) {
        if (nomorOrder < root->info.nomorOrder) {
            deleteBST(root->left, nomorOrder);
        } else if (nomorOrder > root->info.nomorOrder) {
            deleteBST(root->right, nomorOrder);
        } else {
            if (root->left == NULL && root->right == NULL) {
                delete root;
                root = NULL;
            }
            else if (root->left == NULL) {
                adrBST temp = root;
                root = root->right;
                delete temp;
            }
            else if (root->right == NULL) {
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
    cout << left << setw(10) << node->info.nomorOrder
         << setw(16) << node->info.idPelanggan
         << setw(14) << node->info.waktuPesan
         << setw(16) << node->info.statusPesanan << endl;
}

// I.S.: Root BST terdefinisi. F.S.: Isi BST dicetak secara in-order.
void inOrderBST(adrBST root) {
    if (root != NULL) {
        inOrderBST(root->left);
        cetakDataBST(root);
        inOrderBST(root->right);
    }
}

// I.S.: Root BST terdefinisi. F.S.: Isi BST dicetak secara pre-order.
void preOrderBST(adrBST root) {
    if (root != NULL) {
        cetakDataBST(root);
        preOrderBST(root->left);
        preOrderBST(root->right);
    }
}

// I.S.: Root BST terdefinisi. F.S.: Isi BST dicetak secara post-order.
void postOrderBST(adrBST root) {
    if (root != NULL) {
        postOrderBST(root->left);
        postOrderBST(root->right);
        cetakDataBST(root);
    }
}

// I.S.: Root BST terdefinisi. F.S.: Tinggi BST dikembalikan.
int heightBST(adrBST root) {
    int hasil = 0;
    if (root != NULL) {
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
    if (root != NULL) {
        hasil = 1 + countNodesBST(root->left) + countNodesBST(root->right);
    }
    return hasil;
}

// I.S.: BST terdefinisi. F.S.: Statistik BST ditampilkan.
void showStatistikBST(adrBST root) {
    cout << "\n================ STATISTIK BST RIWAYAT ORDER ================" << endl;
    if (root == NULL) {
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
