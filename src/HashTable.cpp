#include "HashTable.h"
#include "Utils.h"
#include <algorithm>
#include <iomanip>
#include <iostream>

HashTable::HashTable(int size) : tableSize(size > 0 ? size : DEFAULT_TABLE_SIZE), count(0) {
    table = new HashNode*[tableSize];
    for (int i = 0; i < tableSize; ++i) table[i] = nullptr;
}

HashTable::~HashTable() {
    clear();
    delete[] table;
}

void HashTable::clear() {
    for (int i = 0; i < tableSize; ++i) {
        HashNode* cur = table[i];
        while (cur) {
            HashNode* next = cur->next;
            delete cur;
            cur = next;
        }
        table[i] = nullptr;
    }
    count = 0;
}

// Dùng unsigned long long để tuyệt đối tránh tràn số âm khi CMND dài
unsigned int HashTable::hashFunc(const std::string& cmnd) const {
    unsigned long long hash = 0;
    for (char c : cmnd) {
        hash = (hash * 31ULL + static_cast<unsigned char>(c)) % static_cast<unsigned long long>(tableSize);
    }
    return static_cast<unsigned int>(hash);
}

void HashTable::insertOrUpdate(const DocGia& d) {
    unsigned int idx = hashFunc(d.cmnd);
    HashNode* cur = table[idx];
    while (cur) {
        if (cur->data.cmnd == d.cmnd) {
            cur->data = d;
            return;
        }
        cur = cur->next;
    }
    HashNode* newNode = new HashNode(d);
    newNode->next = table[idx];
    table[idx] = newNode;
    ++count;
}

DocGia* HashTable::search(const std::string& cmnd, int* outProbes) const {
    unsigned int idx = hashFunc(cmnd);
    HashNode* cur = table[idx];
    int probes = 0;
    while (cur) {
        ++probes;
        if (cur->data.cmnd == cmnd) {
            if (outProbes) *outProbes = probes;
            return &cur->data;
        }
        cur = cur->next;
    }
    if (outProbes) *outProbes = probes;
    return nullptr;
}

bool HashTable::remove(const std::string& cmnd) {
    unsigned int idx = hashFunc(cmnd);
    HashNode* cur = table[idx];
    HashNode* prev = nullptr;
    while (cur) {
        if (cur->data.cmnd == cmnd) {
            if (prev) prev->next = cur->next;
            else table[idx] = cur->next;
            delete cur;
            --count;
            return true;
        }
        prev = cur;
        cur = cur->next;
    }
    return false;
}

std::vector<DocGia> HashTable::getAll() const {
    std::vector<DocGia> ds;
    ds.reserve(count);
    for (int i = 0; i < tableSize; ++i) {
        HashNode* cur = table[i];
        while (cur) {
            ds.push_back(cur->data);
            cur = cur->next;
        }
    }
    return ds;
}

HashStats HashTable::getStats() const {
    HashStats st;
    st.tableSize = tableSize;
    st.itemCount = count;
    for (int i = 0; i < tableSize; ++i) {
        int len = 0;
        HashNode* cur = table[i];
        while (cur) {
            ++len;
            cur = cur->next;
        }
        if (len > 0) {
            ++st.occupiedBuckets;
            if (len > 1) st.collisionCount += (len - 1);
            st.maxBucketLength = std::max(st.maxBucketLength, len);
        }
    }
    st.loadFactor = tableSize > 0 ? static_cast<double>(count) / tableSize : 0.0;
    return st;
}

void HashTable::printAll() const {
    std::vector<DocGia> list = getAll();
    if (list.empty()) {
        printWarning("Danh sach doc gia dang trong!");
        return;
    }
    std::cout << Color::BOLD
              << std::left << std::setw(14) << "CMND"
              << std::setw(24) << "Ho ten"
              << std::setw(26) << "Email"
              << std::setw(13) << "SDT"
              << std::setw(12) << "Loai the"
              << Color::RESET << "\n";
    std::cout << std::string(89, '-') << "\n";
    for (const auto& d : list) {
        std::cout << std::left << std::setw(14) << truncateText(d.cmnd, 13)
                  << std::setw(24) << truncateText(d.hoTen, 23)
                  << std::setw(26) << truncateText(d.email, 25)
                  << std::setw(13) << d.sdt
                  << std::setw(12) << truncateText(d.loaiThe, 11) << "\n";
    }
    HashStats st = getStats();
    std::cout << Color::DIM << "Tong: " << st.itemCount << " doc gia | Load factor: "
              << std::fixed << std::setprecision(2) << st.loadFactor
              << " | Bucket su dung: " << st.occupiedBuckets << "/" << st.tableSize
              << " | Va cham: " << st.collisionCount
              << " | Chuoi dai nhat: " << st.maxBucketLength << Color::RESET << "\n";
}
