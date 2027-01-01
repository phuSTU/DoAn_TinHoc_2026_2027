#ifndef HASH_TABLE_H
#define HASH_TABLE_H

#include "Models.h"
#include <string>
#include <vector>

const int DEFAULT_TABLE_SIZE = 101; // Số nguyên tố giúp phân tán hash đều hơn

struct HashNode {
    DocGia data;
    HashNode* next;
    explicit HashNode(const DocGia& d) : data(d), next(nullptr) {}
};

struct HashStats {
    int tableSize = 0;
    int itemCount = 0;
    int occupiedBuckets = 0;
    int maxBucketLength = 0;
    int collisionCount = 0;
    double loadFactor = 0.0;
};

// Bảng băm xử lý va chạm bằng separate chaining: Quản lý độc giả theo CMND
class HashTable {
private:
    HashNode** table;
    int tableSize;
    int count;

    unsigned int hashFunc(const std::string& cmnd) const;

public:
    explicit HashTable(int size = DEFAULT_TABLE_SIZE);
    ~HashTable();
    HashTable(const HashTable&) = delete;
    HashTable& operator=(const HashTable&) = delete;

    void insertOrUpdate(const DocGia& d);
    DocGia* search(const std::string& cmnd, int* outProbes = nullptr) const;
    bool remove(const std::string& cmnd);
    void clear();

    std::vector<DocGia> getAll() const;
    void printAll() const;
    HashStats getStats() const;
    int size() const { return count; }
};

#endif
