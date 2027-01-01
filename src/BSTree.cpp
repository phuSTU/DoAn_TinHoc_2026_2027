#include "BSTree.h"
#include "Utils.h"
#include <algorithm>
#include <iomanip>
#include <iostream>

BSTree::BSTree() : root(nullptr) {}

BSTree::~BSTree() {
    clear();
}

void BSTree::clearNode(NodeBST* node) {
    if (!node) return;
    clearNode(node->left);
    clearNode(node->right);
    delete node;
}

void BSTree::clear() {
    clearNode(root);
    root = nullptr;
}

NodeBST* BSTree::insertNode(NodeBST* node, const Sach& s) {
    if (!node) return new NodeBST(s);
    std::string keyNew = toLowerAscii(s.tenSach);
    std::string keyCur = toLowerAscii(node->data.tenSach);
    if (keyNew < keyCur || (keyNew == keyCur && s.isbn < node->data.isbn)) {
        node->left = insertNode(node->left, s);
    } else {
        node->right = insertNode(node->right, s);
    }
    return node;
}

void BSTree::insert(const Sach& s) {
    root = insertNode(root, s);
}

void BSTree::rebuildFromList(const std::vector<Sach>& books) {
    clear(); // Giải phóng bộ nhớ cũ trước khi xây dựng lại
    for (const auto& s : books) {
        insert(s);
    }
}

void BSTree::collectInOrder(NodeBST* node, std::vector<Sach>& out) const {
    if (!node) return;
    collectInOrder(node->left, out);
    out.push_back(node->data);
    collectInOrder(node->right, out);
}

std::vector<Sach> BSTree::getAllInOrder() const {
    std::vector<Sach> out;
    collectInOrder(root, out);
    return out;
}

void BSTree::searchPrefixNode(NodeBST* node, const std::string& lowerPrefix, std::vector<Sach>& out, int& visited) const {
    if (!node) return;
    ++visited;
    std::string cur = toLowerAscii(node->data.tenSach);
    // Tận dụng thứ tự BST để cắt tỉa nhánh không thể chứa tiền tố
    if (lowerPrefix <= cur || cur.compare(0, lowerPrefix.size(), lowerPrefix) == 0) {
        searchPrefixNode(node->left, lowerPrefix, out, visited);
    }
    if (cur.compare(0, lowerPrefix.size(), lowerPrefix) == 0) {
        out.push_back(node->data);
    }
    if (cur <= lowerPrefix || cur.compare(0, lowerPrefix.size(), lowerPrefix) == 0) {
        searchPrefixNode(node->right, lowerPrefix, out, visited);
    }
}

std::vector<Sach> BSTree::searchByPrefix(const std::string& prefix, int* outVisited) const {
    std::vector<Sach> out;
    int visited = 0;
    searchPrefixNode(root, toLowerAscii(prefix), out, visited);
    if (outVisited) *outVisited = visited;
    return out;
}

void BSTree::printInOrderByName() const {
    std::vector<Sach> list = getAllInOrder();
    if (list.empty()) {
        printWarning("Danh muc sach dang trong!");
        return;
    }
    std::cout << Color::BOLD
              << std::left << std::setw(30) << "Ten sach"
              << std::setw(14) << "ISBN"
              << std::setw(18) << "Tac gia"
              << std::setw(16) << "The loai"
              << std::setw(6) << "Nam"
              << std::right << std::setw(4) << "SL"
              << Color::RESET << "\n";
    std::cout << std::string(88, '-') << "\n";
    for (const auto& s : list) {
        std::cout << std::left << std::setw(30) << truncateText(s.tenSach, 29)
                  << std::setw(14) << truncateText(s.isbn, 13)
                  << std::setw(18) << truncateText(s.tacGia, 17)
                  << std::setw(16) << truncateText(s.theLoai, 15)
                  << std::setw(6) << s.namXuatBan
                  << std::right << std::setw(4) << s.soLuong << "\n";
    }
    std::cout << Color::DIM << "Tong cong: " << list.size() << " dau sach | Chieu cao cay BST: "
              << height() << Color::RESET << "\n";
}

int BSTree::getHeight(NodeBST* node) const {
    if (!node) return 0;
    return 1 + std::max(getHeight(node->left), getHeight(node->right));
}

int BSTree::height() const {
    return getHeight(root);
}

int BSTree::countNodes(NodeBST* node) const {
    if (!node) return 0;
    return 1 + countNodes(node->left) + countNodes(node->right);
}

int BSTree::size() const {
    return countNodes(root);
}
