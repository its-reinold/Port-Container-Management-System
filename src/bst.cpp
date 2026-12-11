#include "bst.hpp"

#include <iostream>
#include <new>

NodeBST* createNodeBST(const InfoBST& info) {
    return new (std::nothrow) NodeBST{info, nullptr, nullptr};
}

bool insertNodeBST(NodeBST*& root, const InfoBST& info) {
    NodeBST* current = root;
    NodeBST* parent = nullptr;
    bool found = false;
    while (current != nullptr && !found) {
        parent = current;
        if (info.nomorKontainer == current->info.nomorKontainer) {
            found = true;
        } else if (info.nomorKontainer < current->info.nomorKontainer) {
            current = current->left;
        } else {
            current = current->right;
        }
    }

    bool inserted = false;
    if (!found) {
        NodeBST* node = createNodeBST(info);
        if (node != nullptr) {
            if (parent == nullptr) {
                root = node;
            } else if (info.nomorKontainer < parent->info.nomorKontainer) {
                parent->left = node;
            } else {
                parent->right = node;
            }
            inserted = true;
        }
    }
    return inserted;
}

NodeBST* findNodeBST(NodeBST* root, const std::string& key) {
    NodeBST* current = root;
    NodeBST* result = nullptr;
    bool found = false;
    while (current != nullptr && !found) {
        if (key == current->info.nomorKontainer) {
            result = current;
            found = true;
        } else if (key < current->info.nomorKontainer) {
            current = current->left;
        } else {
            current = current->right;
        }
    }
    return result;
}

const NodeBST* findNodeBST(const NodeBST* root, const std::string& key) {
    const NodeBST* current = root;
    const NodeBST* result = nullptr;
    bool found = false;
    while (current != nullptr && !found) {
        if (key == current->info.nomorKontainer) {
            result = current;
            found = true;
        } else if (key < current->info.nomorKontainer) {
            current = current->left;
        } else {
            current = current->right;
        }
    }
    return result;
}

const NodeBST* minNodeBST(const NodeBST* root) {
    const NodeBST* current = root;
    if (current != nullptr) {
        while (current->left != nullptr) {
            current = current->left;
        }
    }
    return current;
}

const NodeBST* maxNodeBST(const NodeBST* root) {
    const NodeBST* current = root;
    if (current != nullptr) {
        while (current->right != nullptr) {
            current = current->right;
        }
    }
    return current;
}

static NodeBST* deleteRecursive(NodeBST* node, const std::string& key, bool& deleted) {
    if (node == nullptr) {
        return nullptr;
    }

    if (key < node->info.nomorKontainer) {
        node->left = deleteRecursive(node->left, key, deleted);
        return node;
    }
    if (key > node->info.nomorKontainer) {
        node->right = deleteRecursive(node->right, key, deleted);
        return node;
    }

    deleted = true;
    if (node->left == nullptr) {
        NodeBST* replacement = node->right;
        delete node;
        return replacement;
    }
    if (node->right == nullptr) {
        NodeBST* replacement = node->left;
        delete node;
        return replacement;
    }

    const NodeBST* successor = minNodeBST(node->right);
    if (successor != nullptr) {
        node->info = successor->info;
        bool successorDeleted = false;
        node->right = deleteRecursive(node->right, successor->info.nomorKontainer, successorDeleted);
    }
    return node;
}

bool deleteNodeBST(NodeBST*& root, const std::string& key) {
    bool deleted = false;
    root = deleteRecursive(root, key, deleted);
    return deleted;
}

int tinggiPohonBST(const NodeBST* root) {
    int result = 0;
    if (root != nullptr) {
        const int leftHeight = tinggiPohonBST(root->left);
        const int rightHeight = tinggiPohonBST(root->right);
        result = 1 + ((leftHeight > rightHeight) ? leftHeight : rightHeight);
    }
    return result;
}

int jumlahNodeBST(const NodeBST* root) {
    int result = 0;
    if (root != nullptr) {
        result = 1 + jumlahNodeBST(root->left) + jumlahNodeBST(root->right);
    }
    return result;
}

int faktorKeseimbangan(const NodeBST* node) {
    int result = 0;
    if (node != nullptr) {
        result = tinggiPohonBST(node->left) - tinggiPohonBST(node->right);
    }
    return result;
}

int jumlahNodeTidakSeimbang(const NodeBST* root) {
    int result = 0;
    if (root != nullptr) {
        const int balance = faktorKeseimbangan(root);
        if (balance > 1 || balance < -1) {
            ++result;
        }
        result += jumlahNodeTidakSeimbang(root->left);
        result += jumlahNodeTidakSeimbang(root->right);
    }
    return result;
}

bool validasiUrutanBST(const NodeBST* root, const std::string* lowerBound, const std::string* upperBound) {
    bool valid = true;
    if (root != nullptr) {
        if (lowerBound != nullptr && root->info.nomorKontainer <= *lowerBound) {
            valid = false;
        }
        if (upperBound != nullptr && root->info.nomorKontainer >= *upperBound) {
            valid = false;
        }
        if (valid) {
            valid = validasiUrutanBST(root->left, lowerBound, &root->info.nomorKontainer);
        }
        if (valid) {
            valid = validasiUrutanBST(root->right, &root->info.nomorKontainer, upperBound);
        }
    }
    return valid;
}

void inorderBST(const NodeBST* root) {
    if (root != nullptr) {
        inorderBST(root->left);
        std::cout << root->info.nomorKontainer << " [" << statusToString(root->info.status) << "]  ";
        inorderBST(root->right);
    }
}

void preorderBST(const NodeBST* root) {
    if (root != nullptr) {
        std::cout << root->info.nomorKontainer << " [" << statusToString(root->info.status) << "]  ";
        preorderBST(root->left);
        preorderBST(root->right);
    }
}

void postorderBST(const NodeBST* root) {
    if (root != nullptr) {
        postorderBST(root->left);
        postorderBST(root->right);
        std::cout << root->info.nomorKontainer << " [" << statusToString(root->info.status) << "]  ";
    }
}

void tampilkanBSTMenyamping(const NodeBST* root, int depth) {
    if (root != nullptr) {
        tampilkanBSTMenyamping(root->right, depth + 1);
        for (int index = 0; index < depth; ++index) {
            std::cout << "    ";
        }
        std::cout << root->info.nomorKontainer << " (BF=" << faktorKeseimbangan(root) << ")\n";
        tampilkanBSTMenyamping(root->left, depth + 1);
    }
}

void clearBST(NodeBST*& root) {
    if (root != nullptr) {
        clearBST(root->left);
        clearBST(root->right);
        delete root;
        root = nullptr;
    }
}

std::string statusToString(StatusKontainer status) {
    std::string result = "TIDAK DIKETAHUI";
    if (status == StatusKontainer::TERDAFTAR) {
        result = "TERDAFTAR";
    } else if (status == StatusKontainer::DIMUAT) {
        result = "DIMUAT";
    } else if (status == StatusKontainer::DIBONGKAR) {
        result = "DIBONGKAR";
    }
    return result;
}
