#include "BorrowList.h"
#include "Utils.h"
#include <iomanip>
#include <iostream>

BorrowList::BorrowList() : head(nullptr), tail(nullptr), count(0) {}

BorrowList::~BorrowList() {
    clear();
}

void BorrowList::clear() {
    NodePhieuMuon* cur = head;
    while (cur) {
        NodePhieuMuon* next = cur->next;
        delete cur;
        cur = next;
    }
    head = tail = nullptr;
    count = 0;
}

void BorrowList::append(const PhieuMuon& p) {
    NodePhieuMuon* node = new NodePhieuMuon(p);
    if (!head) {
        head = tail = node;
    } else {
        tail->next = node;
        tail = node;
    }
    ++count;
}

PhieuMuon* BorrowList::findById(const std::string& maPhieu) const {
    NodePhieuMuon* cur = head;
    while (cur) {
        if (cur->data.maPhieu == maPhieu) return &cur->data;
        cur = cur->next;
    }
    return nullptr;
}

int BorrowList::countActiveByReader(const std::string& cmnd) const {
    int c = 0;
    NodePhieuMuon* cur = head;
    while (cur) {
        if (cur->data.cmnd == cmnd && !cur->data.daTra) ++c;
        cur = cur->next;
    }
    return c;
}

bool BorrowList::hasOverdueByReader(const std::string& cmnd, const std::string& currentDate) const {
    if (!isValidDate(currentDate)) return false;
    long long today = dateToDays(currentDate);
    NodePhieuMuon* cur = head;
    while (cur) {
        if (cur->data.cmnd == cmnd && !cur->data.daTra && isValidDate(cur->data.ngayHenTra)) {
            if (today > dateToDays(cur->data.ngayHenTra)) return true;
        }
        cur = cur->next;
    }
    return false;
}

bool BorrowList::hasActiveLoanForBook(const std::string& isbn) const {
    NodePhieuMuon* cur = head;
    while (cur) {
        if (cur->data.isbn == isbn && !cur->data.daTra) return true;
        cur = cur->next;
    }
    return false;
}

bool BorrowList::hasActiveLoanForReader(const std::string& cmnd) const {
    return countActiveByReader(cmnd) > 0;
}

bool BorrowList::returnBook(const std::string& maPhieu, const std::string& ngayTraThucTe, long long& outFine) {
    PhieuMuon* p = findById(maPhieu);
    if (!p || p->daTra) return false;
    p->ngayTraThucTe = ngayTraThucTe;
    p->daTra = true;
    p->tienPhat = tinhTienPhat(p->ngayHenTra, ngayTraThucTe);
    outFine = p->tienPhat;
    return true;
}

void BorrowList::printActive() const {
    bool found = false;
    std::string today = getCurrentDate();
    std::cout << Color::BOLD
              << std::left << std::setw(10) << "Ma phieu"
              << std::setw(14) << "CMND"
              << std::setw(14) << "ISBN"
              << std::setw(12) << "Ngay muon"
              << std::setw(12) << "Han tra"
              << std::setw(12) << "Trang thai"
              << Color::RESET << "\n";
    std::cout << std::string(74, '-') << "\n";
    NodePhieuMuon* cur = head;
    while (cur) {
        if (!cur->data.daTra) {
            found = true;
            bool overdue = isValidDate(cur->data.ngayHenTra) && dateToDays(today) > dateToDays(cur->data.ngayHenTra);
            std::cout << std::left << std::setw(10) << cur->data.maPhieu
                      << std::setw(14) << cur->data.cmnd
                      << std::setw(14) << cur->data.isbn
                      << std::setw(12) << cur->data.ngayMuon
                      << std::setw(12) << cur->data.ngayHenTra;
            if (overdue) std::cout << Color::RED << "QUA HAN" << Color::RESET << "\n";
            else std::cout << Color::GREEN << "Dang muon" << Color::RESET << "\n";
        }
        cur = cur->next;
    }
    if (!found) printWarning("Khong co phieu nao dang muon!");
}

void BorrowList::printReturned() const {
    bool found = false;
    std::cout << Color::BOLD
              << std::left << std::setw(10) << "Ma phieu"
              << std::setw(14) << "CMND"
              << std::setw(14) << "ISBN"
              << std::setw(12) << "Ngay muon"
              << std::setw(12) << "Ngay tra"
              << std::right << std::setw(14) << "Tien phat"
              << Color::RESET << "\n";
    std::cout << std::string(76, '-') << "\n";
    NodePhieuMuon* cur = head;
    while (cur) {
        if (cur->data.daTra) {
            found = true;
            std::cout << std::left << std::setw(10) << cur->data.maPhieu
                      << std::setw(14) << cur->data.cmnd
                      << std::setw(14) << cur->data.isbn
                      << std::setw(12) << cur->data.ngayMuon
                      << std::setw(12) << cur->data.ngayTraThucTe
                      << std::right << std::setw(14) << formatCurrencyVND(cur->data.tienPhat) << "\n";
        }
        cur = cur->next;
    }
    if (!found) printWarning("Chua co phieu nao duoc tra!");
}

std::vector<PhieuMuon> BorrowList::getAll() const {
    std::vector<PhieuMuon> out;
    out.reserve(count);
    NodePhieuMuon* cur = head;
    while (cur) {
        out.push_back(cur->data);
        cur = cur->next;
    }
    return out;
}
