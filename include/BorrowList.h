#ifndef BORROW_LIST_H
#define BORROW_LIST_H

#include "Models.h"
#include <string>
#include <vector>

struct NodePhieuMuon {
    PhieuMuon data;
    NodePhieuMuon* next;
    explicit NodePhieuMuon(const PhieuMuon& p) : data(p), next(nullptr) {}
};

// Danh sách liên kết đơn: Quản lý toàn bộ danh sách phiếu mượn
class BorrowList {
private:
    NodePhieuMuon* head;
    NodePhieuMuon* tail;
    int count;

public:
    BorrowList();
    ~BorrowList();
    BorrowList(const BorrowList&) = delete;
    BorrowList& operator=(const BorrowList&) = delete;

    void append(const PhieuMuon& p);
    PhieuMuon* findById(const std::string& maPhieu) const;
    int countActiveByReader(const std::string& cmnd) const;
    bool hasOverdueByReader(const std::string& cmnd, const std::string& currentDate) const;
    bool hasActiveLoanForBook(const std::string& isbn) const;
    bool hasActiveLoanForReader(const std::string& cmnd) const;
    bool returnBook(const std::string& maPhieu, const std::string& ngayTraThucTe, long long& outFine);
    void clear();

    void printActive() const;
    void printReturned() const;
    std::vector<PhieuMuon> getAll() const;
    int size() const { return count; }
};

#endif
