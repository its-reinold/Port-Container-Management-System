#include "bst.hpp"

#include <iostream>
#include <new>
#include <unordered_map>

namespace {

struct BstMetrics {
    int height;
    int nodeCount;
    int unbalancedNodeCount;
};

using BstHeightCache = std::unordered_map<const NodeBST*, int>;

BstMetrics collectBstDiagnostics(const NodeBST* root, BstHeightCache* heightCache = nullptr) {
    if (root == nullptr) {
        return {0, 0, 0};
    }

    const BstMetrics left = collectBstDiagnostics(root->left, heightCache);
    const BstMetrics right = collectBstDiagnostics(root->right, heightCache);
    const int balance = left.height - right.height;
    const int height = 1 + ((left.height > right.height) ? left.height : right.height);
    const int unbalanced = left.unbalancedNodeCount + right.unbalancedNodeCount +
                           ((balance > 1 || balance < -1) ? 1 : 0);

    if (heightCache != nullptr) {
        heightCache->emplace(root, height);
    }

    return {height, 1 + left.nodeCount + right.nodeCount, unbalanced};
}

struct CachedBstDiagnostics {
    const NodeBST* root = nullptr;
    BstMetrics metrics{0, 0, 0};
    bool valid = false;
};

thread_local CachedBstDiagnostics lastBstDiagnostics;

void invalidateBstDiagnostics() {
    lastBstDiagnostics.valid = false;
    lastBstDiagnostics.root = nullptr;
}

BstMetrics getOrComputeBstDiagnostics(const NodeBST* root) {
    if (lastBstDiagnostics.valid && lastBstDiagnostics.root == root) {
        return lastBstDiagnostics.metrics;
    }

    const BstMetrics diagnostics = collectBstDiagnostics(root);
    lastBstDiagnostics = {root, diagnostics, true};
    return diagnostics;
}

int tinggiTersimpan(const NodeBST* node, const BstHeightCache& heightCache) {
    if (node == nullptr) {
        return 0;
    }
    const auto found = heightCache.find(node);
    return (found == heightCache.end()) ? 0 : found->second;
}

void tampilkanMenyampingDenganCache(const NodeBST* root,
                                    int depth,
                                    const BstHeightCache& heightCache) {
    if (root == nullptr) {
        return;
    }

    tampilkanMenyampingDenganCache(root->right, depth + 1, heightCache);
    for (int index = 0; index < depth; ++index) {
        std::cout << "    ";
    }

    const int balance = tinggiTersimpan(root->left, heightCache) -
                        tinggiTersimpan(root->right, heightCache);
    std::cout << root->info.nomorKontainer << " (BF=" << balance << ")\n";
    tampilkanMenyampingDenganCache(root->left, depth + 1, heightCache);
}

} // namespace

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
            invalidateBstDiagnostics();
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
    if (deleted) invalidateBstDiagnostics();
    return deleted;
}

int tinggiPohonBST(const NodeBST* root) {
    return getOrComputeBstDiagnostics(root).height;
}

int jumlahNodeBST(const NodeBST* root) {
    return getOrComputeBstDiagnostics(root).nodeCount;
}

int faktorKeseimbangan(const NodeBST* node) {
    if (node == nullptr) {
        return 0;
    }
    return collectBstDiagnostics(node->left).height - collectBstDiagnostics(node->right).height;
}

int jumlahNodeTidakSeimbang(const NodeBST* root) {
    return getOrComputeBstDiagnostics(root).unbalancedNodeCount;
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

BstDiagnostics bstPrintSidewaysWithAnalysis(const NodeBST* root, int depth) {
    BstHeightCache heightCache;
    const BstMetrics metrics = collectBstDiagnostics(root, &heightCache);
    lastBstDiagnostics = {root, metrics, true};
    tampilkanMenyampingDenganCache(root, depth, heightCache);
    return {metrics.nodeCount, metrics.height, metrics.unbalancedNodeCount};
}

void tampilkanBSTMenyamping(const NodeBST* root, int depth) {
    (void)bstPrintSidewaysWithAnalysis(root, depth);
}

void clearBST(NodeBST*& root) {
    if (root != nullptr) {
        invalidateBstDiagnostics();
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
