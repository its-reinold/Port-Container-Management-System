#ifndef BST_HPP
#define BST_HPP

#include "models.hpp"

NodeBST* createNodeBST(const InfoBST& info);
bool insertNodeBST(NodeBST*& root, const InfoBST& info);
NodeBST* findNodeBST(NodeBST* root, const std::string& key);
const NodeBST* findNodeBST(const NodeBST* root, const std::string& key);
bool deleteNodeBST(NodeBST*& root, const std::string& key);
const NodeBST* minNodeBST(const NodeBST* root);
const NodeBST* maxNodeBST(const NodeBST* root);
int tinggiPohonBST(const NodeBST* root);
int jumlahNodeBST(const NodeBST* root);
int jumlahNodeTidakSeimbang(const NodeBST* root);
int faktorKeseimbangan(const NodeBST* node);
bool validasiUrutanBST(const NodeBST* root, const std::string* lowerBound, const std::string* upperBound);
void inorderBST(const NodeBST* root);
void preorderBST(const NodeBST* root);
void postorderBST(const NodeBST* root);
struct BstDiagnostics {
    int nodeCount;
    int height;
    int unbalancedNodeCount;
};

// Renders the existing sideways diagram and returns all diagnostics from one post-order pass.
BstDiagnostics bstPrintSidewaysWithAnalysis(const NodeBST* root, int depth = 0);
void tampilkanBSTMenyamping(const NodeBST* root, int depth = 0);
void clearBST(NodeBST*& root);

#endif
