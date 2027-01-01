#ifndef BS_TREE_H
#define BS_TREE_H

#include "Models.h"
#include <string>
#include <vector>

struct NodeBST {
    Sach data;
    NodeBST* left;
    NodeBST* right;
    explicit NodeBST(const Sach& s) : data(s), left(nullptr), right(nullptr) {}
};

// Cây nhị phân tìm kiếm (BST): Duyệt và in danh mục sách theo TÊN (in-order)
class BSTree {
private:
    NodeBST* root;

    NodeBST* insertNode(NodeBST* node, const Sach& s);
    void collectInOrder(NodeBST* node, std::vector<Sach>& out) const;
    void searchPrefixNode(NodeBST* node, const std::string& lowerPrefix, std::vector<Sach>& out, int& visited) const;
    void clearNode(NodeBST* node);
    int getHeight(NodeBST* node) const;
    int countNodes(NodeBST* node) const;

public:
    BSTree();
    ~BSTree();
    BSTree(const BSTree&) = delete;
    BSTree& operator=(const BSTree&) = delete;

    void insert(const Sach& s);
    void clear();
    void rebuildFromList(const std::vector<Sach>& books);

    std::vector<Sach> getAllInOrder() const;
    std::vector<Sach> searchByPrefix(const std::string& prefix, int* outVisited = nullptr) const;
    void printInOrderByName() const;
    int height() const;
    int size() const;
};

#endif
