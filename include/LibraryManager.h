#ifndef LIBRARY_MANAGER_H
#define LIBRARY_MANAGER_H

#include "AVLTree.h"
#include "BSTree.h"
#include "BookGraph.h"
#include "BorrowList.h"
#include "DynamicArray.h"
#include "HashTable.h"
#include "Logger.h"
#include "Trie.h"
#include <string>

class LibraryManager {
private:
    AVLTree avlSach;
    BSTree bstSach;
    Trie trieSach;
    HashTable hashDocGia;
    BorrowList dsPhieuMuon;
    DynamicArray lichSuGiaoDich;
    BookGraph graphSach;
    Logger logger;

    std::string dataDir = "data";
    std::string fileSach = "data/sach.dat";
    std::string fileDocGia = "data/docgia.dat";
    std::string filePhieuMuon = "data/phieumuon.dat";
    std::string fileLichSu = "data/lichsu.dat";

    UserRole currentRole = UserRole::ADMIN;
    std::string currentUser = "admin";
    bool dirty = false;

    void syncBookIndexes();
    void autoSaveIfDirty();

public:
    explicit LibraryManager(const std::string& baseDataDir = "data");

    // Đăng nhập & phân quyền
    bool login();
    void run();

    // Menu chính & menu con
    void menuQuanLySach();
    void menuQuanLyDocGia();
    void menuMuonTraSach();
    void menuThongKe();
    void menuDemoTrie();

    // Nghiệp vụ Sách
    void themSach();
    void suaSach();
    void xoaSach();
    void timSachTheoISBN() const;
    void timSachTheoTienToTrie() const;
    void importBooksFromText(const std::string& path);
    void exportBooksToText(const std::string& path) const;

    // Nghiệp vụ Độc giả
    void themDocGia();
    void suaDocGia();
    void xoaDocGia();
    void timDocGiaTheoCMND() const;
    void thongKeDocGiaTheoLoaiThe() const;

    // Nghiệp vụ Mượn - Trả
    void lapPhieuMuon();
    void traSach();

    // Thống kê & Gợi ý
    void thongKeTopSach() const;
    void thongKeTopDocGia() const;
    void thongKeTheoThang() const;
    void thongKeTheoTheLoai() const;
    void thongKeTheoDocGia() const;
    void goiYSachTheoTheLoai() const;
    void goiYSachTheoLichSu() const;
    void xuatBaoCaoTXT(const std::string& path = "data/baocao.txt") const;
    void xuatBaoCaoCSV(const std::string& path = "data/baocao.csv") const;

    // Lưu trữ nhị phân & sao lưu
    bool saveData();
    bool loadData();
    bool backupData() const;

    // Cho unit test
    AVLTree& getAVL() { return avlSach; }
    BSTree& getBST() { return bstSach; }
    Trie& getTrie() { return trieSach; }
    HashTable& getHash() { return hashDocGia; }
    BorrowList& getBorrowList() { return dsPhieuMuon; }
    DynamicArray& getHistory() { return lichSuGiaoDich; }
    BookGraph& getGraph() { return graphSach; }
};

#endif
