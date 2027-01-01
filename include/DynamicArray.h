#ifndef DYNAMIC_ARRAY_H
#define DYNAMIC_ARRAY_H

#include "Models.h"
#include <string>

// Danh sách đặc (mảng động tự mở rộng): Lưu lịch sử giao dịch mượn / trả
class DynamicArray {
private:
    PhieuMuon* data;
    int capacity;
    int size_;

    void grow();

public:
    explicit DynamicArray(int initialCapacity = 16);
    DynamicArray(const DynamicArray& other);
    DynamicArray& operator=(const DynamicArray& other);
    ~DynamicArray();

    void push_back(const PhieuMuon& p);
    void clear();
    int size() const { return size_; }
    int getCapacity() const { return capacity; }
    const PhieuMuon& at(int index) const;
    PhieuMuon& at(int index);

    void printHistory(int limit = 20) const;
    bool saveBinary(const std::string& path) const;
    bool loadBinary(const std::string& path);
};

#endif
