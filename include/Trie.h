#ifndef TRIE_H
#define TRIE_H

#include "Models.h"
#include <string>
#include <vector>

// CTDL TỰ TÌM HIỂU (Mục 5): Cây Trie (Prefix Tree) cài đặt từ đầu (from scratch)
// Phục vụ tìm kiếm sách theo tiền tố tên (Autocomplete) không phân biệt hoa/thường
// Hỗ trợ đầy đủ ký tự ASCII & UTF-8 tiếng Việt thông qua danh sách cạnh động.
struct TrieEdge {
    unsigned char ch;
    struct TrieNode* child;
};

struct TrieNode {
    std::vector<TrieEdge> edges;
    bool isEndOfWord = false;
    std::vector<Sach> books; // Hỗ trợ nhiều sách trùng tên (phân biệt bằng ISBN)

    TrieNode* findChild(unsigned char c) const;
    TrieNode* addChild(unsigned char c);
};

class Trie {
private:
    TrieNode* root;
    int nodeCount;
    int wordCount;

    void clearNode(TrieNode* node);
    void collectBooks(TrieNode* node, std::vector<Sach>& out, int limit, int& visited) const;
    bool removeHelper(TrieNode* node, const std::string& key, size_t depth, const std::string& isbn, bool& removed);

public:
    Trie();
    ~Trie();
    Trie(const Trie&) = delete;
    Trie& operator=(const Trie&) = delete;

    void insert(const Sach& s);
    bool remove(const std::string& title, const std::string& isbn);
    void clear();
    void rebuildFromList(const std::vector<Sach>& books);

    bool startsWith(const std::string& prefix) const;
    std::vector<Sach> autocomplete(const std::string& prefix, int limit = 20, int* outVisitedNodes = nullptr) const;
    void printAutocomplete(const std::string& prefix, int limit = 20) const;

    int getNodeCount() const { return nodeCount; }
    int getWordCount() const { return wordCount; }
};

#endif
