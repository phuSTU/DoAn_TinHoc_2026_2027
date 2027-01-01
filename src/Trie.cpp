#include "Trie.h"
#include "Utils.h"
#include <iomanip>
#include <iostream>

TrieNode* TrieNode::findChild(unsigned char c) const {
    for (const auto& edge : edges) {
        if (edge.ch == c) return edge.child;
    }
    return nullptr;
}

TrieNode* TrieNode::addChild(unsigned char c) {
    TrieNode* existing = findChild(c);
    if (existing) return existing;
    TrieNode* created = new TrieNode();
    edges.push_back({c, created});
    return created;
}

Trie::Trie() : root(new TrieNode()), nodeCount(1), wordCount(0) {}

Trie::~Trie() {
    clearNode(root);
}

void Trie::clearNode(TrieNode* node) {
    if (!node) return;
    for (const auto& edge : node->edges) {
        clearNode(edge.child);
    }
    delete node;
}

void Trie::clear() {
    clearNode(root);
    root = new TrieNode();
    nodeCount = 1;
    wordCount = 0;
}

void Trie::insert(const Sach& s) {
    std::string key = toLowerAscii(s.tenSach);
    TrieNode* cur = root;
    for (char ch : key) {
        unsigned char uc = static_cast<unsigned char>(ch);
        TrieNode* next = cur->findChild(uc);
        if (!next) {
            next = cur->addChild(uc);
            ++nodeCount;
        }
        cur = next;
    }
    // Tránh thêm trùng ISBN vào cùng một node lá
    for (auto& existing : cur->books) {
        if (existing.isbn == s.isbn) {
            existing = s;
            return;
        }
    }
    if (!cur->isEndOfWord) {
        cur->isEndOfWord = true;
    }
    cur->books.push_back(s);
    ++wordCount;
}

bool Trie::removeHelper(TrieNode* node, const std::string& key, size_t depth, const std::string& isbn, bool& removed) {
    if (!node) return false;
    if (depth == key.size()) {
        for (size_t i = 0; i < node->books.size(); ++i) {
            if (node->books[i].isbn == isbn) {
                node->books.erase(node->books.begin() + static_cast<long>(i));
                removed = true;
                --wordCount;
                break;
            }
        }
        if (node->books.empty()) node->isEndOfWord = false;
        return !node->isEndOfWord && node->edges.empty();
    }

    unsigned char uc = static_cast<unsigned char>(key[depth]);
    for (size_t i = 0; i < node->edges.size(); ++i) {
        if (node->edges[i].ch == uc) {
            bool shouldDeleteChild = removeHelper(node->edges[i].child, key, depth + 1, isbn, removed);
            if (shouldDeleteChild) {
                delete node->edges[i].child;
                node->edges.erase(node->edges.begin() + static_cast<long>(i));
                --nodeCount;
            }
            break;
        }
    }
    return !node->isEndOfWord && node->edges.empty();
}

bool Trie::remove(const std::string& title, const std::string& isbn) {
    bool removed = false;
    std::string key = toLowerAscii(title);
    removeHelper(root, key, 0, isbn, removed);
    return removed;
}

void Trie::rebuildFromList(const std::vector<Sach>& books) {
    clear();
    for (const auto& s : books) insert(s);
}

bool Trie::startsWith(const std::string& prefix) const {
    std::string key = toLowerAscii(prefix);
    TrieNode* cur = root;
    for (char ch : key) {
        cur = cur->findChild(static_cast<unsigned char>(ch));
        if (!cur) return false;
    }
    return true;
}

void Trie::collectBooks(TrieNode* node, std::vector<Sach>& out, int limit, int& visited) const {
    if (!node || (limit > 0 && static_cast<int>(out.size()) >= limit)) return;
    ++visited;
    if (node->isEndOfWord) {
        for (const auto& s : node->books) {
            out.push_back(s);
            if (limit > 0 && static_cast<int>(out.size()) >= limit) return;
        }
    }
    for (const auto& edge : node->edges) {
        collectBooks(edge.child, out, limit, visited);
        if (limit > 0 && static_cast<int>(out.size()) >= limit) return;
    }
}

std::vector<Sach> Trie::autocomplete(const std::string& prefix, int limit, int* outVisitedNodes) const {
    std::vector<Sach> results;
    int visited = 0;
    std::string key = toLowerAscii(prefix);
    TrieNode* cur = root;
    for (char ch : key) {
        ++visited;
        cur = cur->findChild(static_cast<unsigned char>(ch));
        if (!cur) {
            if (outVisitedNodes) *outVisitedNodes = visited;
            return results;
        }
    }
    collectBooks(cur, results, limit, visited);
    if (outVisitedNodes) *outVisitedNodes = visited;
    return results;
}

void Trie::printAutocomplete(const std::string& prefix, int limit) const {
    int visited = 0;
    std::vector<Sach> results = autocomplete(prefix, limit, &visited);
    if (results.empty()) {
        printWarning("Khong tim thay sach nao bat dau bang '" + prefix + "' (so nut Trie da duyet: " + std::to_string(visited) + ").");
        return;
    }
    std::cout << Color::BOLD
              << std::left << std::setw(32) << "Ten sach (goi y Trie)"
              << std::setw(14) << "ISBN"
              << std::setw(18) << "Tac gia"
              << std::setw(16) << "The loai"
              << std::right << std::setw(4) << "SL"
              << Color::RESET << "\n";
    std::cout << std::string(84, '-') << "\n";
    for (const auto& s : results) {
        std::cout << std::left << std::setw(32) << truncateText(s.tenSach, 31)
                  << std::setw(14) << s.isbn
                  << std::setw(18) << truncateText(s.tacGia, 17)
                  << std::setw(16) << truncateText(s.theLoai, 15)
                  << std::right << std::setw(4) << s.soLuong << "\n";
    }
    std::cout << Color::DIM << "Tim thay " << results.size() << " ket qua | So nut Trie da duyet: "
              << visited << "/" << nodeCount << Color::RESET << "\n";
}
