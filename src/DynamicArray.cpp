#include "DynamicArray.h"
#include "Utils.h"
#include <cstring>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <stdexcept>

DynamicArray::DynamicArray(int initialCapacity)
    : capacity(initialCapacity > 0 ? initialCapacity : 16), size_(0) {
    data = new PhieuMuon[capacity];
}

DynamicArray::DynamicArray(const DynamicArray& other)
    : capacity(other.capacity), size_(other.size_) {
    data = new PhieuMuon[capacity];
    for (int i = 0; i < size_; ++i) data[i] = other.data[i];
}

DynamicArray& DynamicArray::operator=(const DynamicArray& other) {
    if (this == &other) return *this;
    PhieuMuon* newData = new PhieuMuon[other.capacity];
    for (int i = 0; i < other.size_; ++i) newData[i] = other.data[i];
    delete[] data;
    data = newData;
    capacity = other.capacity;
    size_ = other.size_;
    return *this;
}

DynamicArray::~DynamicArray() {
    delete[] data;
}

void DynamicArray::grow() {
    int newCap = capacity * 2;
    PhieuMuon* newData = new PhieuMuon[newCap];
    for (int i = 0; i < size_; ++i) newData[i] = data[i];
    delete[] data;
    data = newData;
    capacity = newCap;
}

void DynamicArray::push_back(const PhieuMuon& p) {
    if (size_ >= capacity) grow();
    data[size_++] = p;
}

void DynamicArray::clear() {
    size_ = 0;
}

const PhieuMuon& DynamicArray::at(int index) const {
    if (index < 0 || index >= size_) throw std::out_of_range("DynamicArray index out of range");
    return data[index];
}

PhieuMuon& DynamicArray::at(int index) {
    if (index < 0 || index >= size_) throw std::out_of_range("DynamicArray index out of range");
    return data[index];
}

void DynamicArray::printHistory(int limit) const {
    if (size_ == 0) {
        printWarning("Chua co lich su giao dich nao!");
        return;
    }
    int start = (limit > 0 && size_ > limit) ? (size_ - limit) : 0;
    std::cout << Color::BOLD
              << std::left << std::setw(10) << "Ma phieu"
              << std::setw(13) << "CMND"
              << std::setw(14) << "ISBN"
              << std::setw(12) << "Ngay muon"
              << std::setw(11) << "Hanh dong"
              << std::right << std::setw(14) << "Tien phat"
              << Color::RESET << "\n";
    std::cout << std::string(74, '-') << "\n";
    for (int i = size_ - 1; i >= start; --i) {
        const auto& p = data[i];
        std::cout << std::left << std::setw(10) << p.maPhieu
                  << std::setw(13) << p.cmnd
                  << std::setw(14) << p.isbn
                  << std::setw(12) << p.ngayMuon
                  << std::setw(11) << (p.daTra ? "TRA SACH" : "MUON SACH")
                  << std::right << std::setw(14) << formatCurrencyVND(p.tienPhat) << "\n";
    }
    std::cout << Color::DIM << "Hien thi " << (size_ - start) << "/" << size_
              << " giao dich gan nhat (capacity: " << capacity << ")" << Color::RESET << "\n";
}

bool DynamicArray::saveBinary(const std::string& path) const {
    std::ofstream out(path, std::ios::binary | std::ios::trunc);
    if (!out) return false;
    const char magic[4] = {'H', 'I', 'S', '1'};
    out.write(magic, 4);
    uint32_t count = static_cast<uint32_t>(size_);
    out.write(reinterpret_cast<const char*>(&count), sizeof(count));
    for (int i = 0; i < size_; ++i) {
        const auto& p = data[i];
        writeStringBin(out, p.maPhieu);
        writeStringBin(out, p.cmnd);
        writeStringBin(out, p.isbn);
        writeStringBin(out, p.ngayMuon);
        writeStringBin(out, p.ngayHenTra);
        writeStringBin(out, p.ngayTraThucTe);
        uint8_t daTraByte = p.daTra ? 1 : 0;
        out.write(reinterpret_cast<const char*>(&daTraByte), sizeof(daTraByte));
        out.write(reinterpret_cast<const char*>(&p.tienPhat), sizeof(p.tienPhat));
    }
    return static_cast<bool>(out);
}

bool DynamicArray::loadBinary(const std::string& path) {
    std::ifstream in(path, std::ios::binary);
    if (!in) return false;
    char magic[4] = {};
    if (!in.read(magic, 4) || std::memcmp(magic, "HIS1", 4) != 0) return false;
    uint32_t count = 0;
    if (!in.read(reinterpret_cast<char*>(&count), sizeof(count))) return false;
    clear();
    for (uint32_t i = 0; i < count; ++i) {
        PhieuMuon p;
        uint8_t daTraByte = 0;
        if (!readStringBin(in, p.maPhieu) ||
            !readStringBin(in, p.cmnd) ||
            !readStringBin(in, p.isbn) ||
            !readStringBin(in, p.ngayMuon) ||
            !readStringBin(in, p.ngayHenTra) ||
            !readStringBin(in, p.ngayTraThucTe) ||
            !in.read(reinterpret_cast<char*>(&daTraByte), sizeof(daTraByte)) ||
            !in.read(reinterpret_cast<char*>(&p.tienPhat), sizeof(p.tienPhat))) {
            return false;
        }
        p.daTra = (daTraByte != 0);
        push_back(p);
    }
    return true;
}
