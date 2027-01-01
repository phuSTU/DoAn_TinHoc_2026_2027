#include "AVLTree.h"
#include "Utils.h"
#include <algorithm>
#include <cmath>
#include <iomanip>
#include <iostream>

AVLTree::AVLTree() : root(nullptr) {}

AVLTree::~AVLTree() {
    clear();
}

void AVLTree::clearNode(NodeAVL* node) {
    if (!node) return;
    clearNode(node->left);
    clearNode(node->right);
    delete node;
}

void AVLTree::clear() {
    clearNode(root);
    root = nullptr;
}

int AVLTree::getHeight(NodeAVL* n) const {
    return n ? n->height : 0;
}

int AVLTree::getBalance(NodeAVL* n) const {
    return n ? getHeight(n->left) - getHeight(n->right) : 0;
}

NodeAVL* AVLTree::rightRotate(NodeAVL* y) {
    NodeAVL* x = y->left;
    NodeAVL* T2 = x->right;
    x->right = y;
    y->left = T2;
    y->height = std::max(getHeight(y->left), getHeight(y->right)) + 1;
    x->height = std::max(getHeight(x->left), getHeight(x->right)) + 1;
    return x;
}

NodeAVL* AVLTree::leftRotate(NodeAVL* x) {
    NodeAVL* y = x->right;
    NodeAVL* T2 = y->left;
    y->left = x;
    x->right = T2;
    x->height = std::max(getHeight(x->left), getHeight(x->right)) + 1;
    y->height = std::max(getHeight(y->left), getHeight(y->right)) + 1;
    return y;
}

NodeAVL* AVLTree::insertNode(NodeAVL* node, const Sach& s, bool& inserted) {
    if (!node) {
        inserted = true;
        return new NodeAVL(s);
    }
    if (s.isbn < node->data.isbn) {
        node->left = insertNode(node->left, s, inserted);
    } else if (s.isbn > node->data.isbn) {
        node->right = insertNode(node->right, s, inserted);
    } else {
        inserted = false;
        return node; // Trùng ISBN
    }

    node->height = 1 + std::max(getHeight(node->left), getHeight(node->right));
    int balance = getBalance(node);

    // 4 trường hợp mất cân bằng AVL
    if (balance > 1 && s.isbn < node->left->data.isbn) return rightRotate(node);              // LL
    if (balance < -1 && s.isbn > node->right->data.isbn) return leftRotate(node);             // RR
    if (balance > 1 && s.isbn > node->left->data.isbn) {                                      // LR
        node->left = leftRotate(node->left);
        return rightRotate(node);
    }
    if (balance < -1 && s.isbn < node->right->data.isbn) {                                    // RL
        node->right = rightRotate(node->right);
        return leftRotate(node);
    }
    return node;
}

bool AVLTree::insert(const Sach& s) {
    bool inserted = false;
    root = insertNode(root, s, inserted);
    return inserted;
}

NodeAVL* AVLTree::minNode(NodeAVL* node) const {
    while (node && node->left) node = node->left;
    return node;
}

NodeAVL* AVLTree::removeNode(NodeAVL* node, const std::string& isbn, bool& removed) {
    if (!node) return nullptr;
    if (isbn < node->data.isbn) {
        node->left = removeNode(node->left, isbn, removed);
    } else if (isbn > node->data.isbn) {
        node->right = removeNode(node->right, isbn, removed);
    } else {
        removed = true;
        if (!node->left || !node->right) {
            NodeAVL* tmp = node->left ? node->left : node->right;
            delete node;
            return tmp;
        }
        NodeAVL* successor = minNode(node->right);
        node->data = successor->data;
        bool dummy = false;
        node->right = removeNode(node->right, successor->data.isbn, dummy);
    }

    node->height = 1 + std::max(getHeight(node->left), getHeight(node->right));
    int balance = getBalance(node);

    if (balance > 1 && getBalance(node->left) >= 0) return rightRotate(node);
    if (balance > 1 && getBalance(node->left) < 0) {
        node->left = leftRotate(node->left);
        return rightRotate(node);
    }
    if (balance < -1 && getBalance(node->right) <= 0) return leftRotate(node);
    if (balance < -1 && getBalance(node->right) > 0) {
        node->right = rightRotate(node->right);
        return leftRotate(node);
    }
    return node;
}

bool AVLTree::remove(const std::string& isbn) {
    bool removed = false;
    root = removeNode(root, isbn, removed);
    return removed;
}

NodeAVL* AVLTree::searchNode(NodeAVL* node, const std::string& isbn) const {
    while (node) {
        if (isbn == node->data.isbn) return node;
        node = (isbn < node->data.isbn) ? node->left : node->right;
    }
    return nullptr;
}

Sach* AVLTree::search(const std::string& isbn) const {
    NodeAVL* n = searchNode(root, isbn);
    return n ? &n->data : nullptr;
}

void AVLTree::collectInOrder(NodeAVL* node, std::vector<Sach>& out) const {
    if (!node) return;
    collectInOrder(node->left, out);
    out.push_back(node->data);
    collectInOrder(node->right, out);
}

std::vector<Sach> AVLTree::getAllInOrder() const {
    std::vector<Sach> out;
    collectInOrder(root, out);
    return out;
}

void AVLTree::printInOrderByISBN() const {
    std::vector<Sach> list = getAllInOrder();
    if (list.empty()) {
        printWarning("Danh muc sach dang trong!");
        return;
    }
    std::cout << Color::BOLD
              << std::left << std::setw(14) << "ISBN"
              << std::setw(30) << "Ten sach"
              << std::setw(18) << "Tac gia"
              << std::setw(16) << "The loai"
              << std::setw(6) << "Nam"
              << std::right << std::setw(4) << "SL"
              << Color::RESET << "\n";
    std::cout << std::string(88, '-') << "\n";
    for (const auto& s : list) {
        std::cout << std::left << std::setw(14) << truncateText(s.isbn, 13)
                  << std::setw(30) << truncateText(s.tenSach, 29)
                  << std::setw(18) << truncateText(s.tacGia, 17)
                  << std::setw(16) << truncateText(s.theLoai, 15)
                  << std::setw(6) << s.namXuatBan
                  << std::right << std::setw(4) << s.soLuong << "\n";
    }
    std::cout << Color::DIM << "Tong cong: " << list.size() << " dau sach | Chieu cao cay AVL: "
              << height() << Color::RESET << "\n";
}

int AVLTree::height() const {
    return getHeight(root);
}

int AVLTree::countNodes(NodeAVL* node) const {
    if (!node) return 0;
    return 1 + countNodes(node->left) + countNodes(node->right);
}

int AVLTree::size() const {
    return countNodes(root);
}

bool AVLTree::checkBalanced(NodeAVL* node) const {
    if (!node) return true;
    int bal = getBalance(node);
    if (std::abs(bal) > 1) return false;
    return checkBalanced(node->left) && checkBalanced(node->right);
}

bool AVLTree::isBalanced() const {
    return checkBalanced(root);
}
