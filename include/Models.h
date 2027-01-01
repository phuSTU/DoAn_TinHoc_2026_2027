#ifndef MODELS_H
#define MODELS_H

#include <cstdint>
#include <fstream>
#include <string>

struct Sach {
    std::string isbn;
    std::string tenSach;
    std::string theLoai;
    std::string tacGia;
    int namXuatBan = 0;
    int soLuong = 0;
};

struct DocGia {
    std::string cmnd;
    std::string hoTen;
    std::string email;
    std::string sdt;
    std::string loaiThe;
};

struct PhieuMuon {
    std::string maPhieu;
    std::string cmnd;
    std::string isbn;
    std::string ngayMuon;       // YYYY-MM-DD
    std::string ngayHenTra;     // YYYY-MM-DD
    std::string ngayTraThucTe;  // YYYY-MM-DD hoặc "" nếu chưa trả
    bool daTra = false;
    long long tienPhat = 0;
};

enum class UserRole {
    ADMIN,
    THU_THU,
    DOC_GIA
};

// ===== Hàm hỗ trợ ghi/đọc chuỗi an toàn cho file nhị phân (.dat) =====
inline bool writeStringBin(std::ofstream& out, const std::string& s) {
    uint32_t len = static_cast<uint32_t>(s.size());
    out.write(reinterpret_cast<const char*>(&len), sizeof(len));
    if (len > 0) {
        out.write(s.data(), len);
    }
    return static_cast<bool>(out);
}

inline bool readStringBin(std::ifstream& in, std::string& s) {
    uint32_t len = 0;
    if (!in.read(reinterpret_cast<char*>(&len), sizeof(len))) {
        return false;
    }
    if (len > 10 * 1024 * 1024) { // Bảo vệ chống file hỏng / tràn bộ nhớ
        return false;
    }
    s.resize(len);
    if (len > 0 && !in.read(&s[0], len)) {
        return false;
    }
    return true;
}

#endif
