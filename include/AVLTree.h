#ifndef AVL_TREE_H
#define AVL_TREE_H

#include "Models.h"
#include <string>
#include <vector>

struct NodeAVL {
    Sach data;
    NodeAVL* left;
    NodeAVL* right;
    int height;
    explicit NodeAVL(const Sach& s) : data(s), left(nullptr), right(nullptr), height(1) {}
};

// Cây AVL tự cân bằng: Quản lý sách theo Mã ISBN (O(log n))
class AVLTree {
private:
    NodeAVL* root;

    int getHeight(NodeAVL* n) const;
    int getBalance(NodeAVL* n) const;
    NodeAVL* rightRotate(NodeAVL* y);
    NodeAVL* leftRotate(NodeAVL* x);
    NodeAVL* minNode(NodeAVL* node) const;

    NodeAVL* insertNode(NodeAVL* node, const Sach& s, bool& inserted);
    NodeAVL* removeNode(NodeAVL* node, const std::string& isbn, bool& removed);
    NodeAVL* searchNode(NodeAVL* node, const std::string& isbn) const;
    void collectInOrder(NodeAVL* node, std::vector<Sach>& out) const;
    void clearNode(NodeAVL* node);
    bool checkBalanced(NodeAVL* node) const;
    int countNodes(NodeAVL* node) const;

public:
    AVLTree();
    ~AVLTree();
    AVLTree(const AVLTree&) = delete;
    AVLTree& operator=(const AVLTree&) = delete;

    bool insert(const Sach& s);
    bool remove(const std::string& isbn);
    Sach* search(const std::string& isbn) const;
    void clear();

    std::vector<Sach> getAllInOrder() const;
    void printInOrderByISBN() const;
    int height() const;
    int size() const;
    bool isBalanced() const;
};

#endif
