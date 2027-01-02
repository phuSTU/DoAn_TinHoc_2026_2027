#include "BorrowList.h"
#include "DynamicArray.h"
#include "HashTable.h"
#include <cmath>
#include <iostream>
#include <string>

static int g_pass = 0;
static int g_fail = 0;

static void check(bool cond, const std::string& name) {
    if (cond) {
        std::cout << "[PASS] " << name << "\n";
        ++g_pass;
    } else {
        std::cout << "[FAIL] " << name << "\n";
        ++g_fail;
    }
}

static DocGia makeReader(const std::string& cmnd, const std::string& name) {
    return DocGia{cmnd, name, cmnd + "@sv.edu.vn", "0901000001", "Sinh vien"};
}

int main() {
    std::cout << "=== TEST MODULE: HASH TABLE, BORROW LIST & DYNAMIC ARRAY ===\n";

    // --- 1. HashTable: insertOrUpdate, search, remove, stats ---
    HashTable ht(101);
    ht.insertOrUpdate(makeReader("079200001001", "Nguyen Van A"));
    ht.insertOrUpdate(makeReader("079200001002", "Tran Thi B"));
    check(ht.size() == 2, "HashTable chen 2 doc gia");

    // Cap nhat cung CMND khong tang size
    DocGia updated = makeReader("079200001001", "Nguyen Van A Moi");
    ht.insertOrUpdate(updated);
    check(ht.size() == 2, "HashTable cap nhat CMND cu khong tao ban ghi trung");
    DocGia* r = ht.search("079200001001");
    check(r != nullptr && r->hoTen == "Nguyen Van A Moi", "HashTable tra ve ten moi sau khi cap nhat");

    // Xoa
    check(ht.remove("079200001002"), "HashTable xoa doc gia ton tai thanh cong");
    check(!ht.remove("079999999999"), "HashTable xoa CMND khong ton tai tra false");
    check(ht.search("079200001002") == nullptr, "HashTable khong tim thay doc gia da xoa");

    // Stress test va cham (separate chaining) voi bang nho 11 bucket
    HashTable smallHt(11);
    for (int i = 0; i < 60; ++i) {
        smallHt.insertOrUpdate(makeReader("07920000" + std::to_string(1000 + i), "Doc gia " + std::to_string(i)));
    }
    auto st = smallHt.getStats();
    check(st.itemCount == 60, "HashTable nho 11 bucket chua du 60 doc gia");
    check(st.collisionCount > 0, "HashTable nho phat sinh va cham va noi chuoi dung");
    check(std::abs(st.loadFactor - (60.0 / 11.0)) < 0.05, "HashTable tinh loadFactor chinh xac");
    check(smallHt.search("079200001059") != nullptr, "HashTable tim dung phan tu nam sau trong chuoi va cham");

    // Khoa rat dai chong tran so am
    std::string longKey(500, '9');
    smallHt.insertOrUpdate(makeReader(longKey, "Long Key Reader"));
    check(smallHt.search(longKey) != nullptr, "HashTable an toan voi khoa dai 500 ky tu");

    // --- 2. BorrowList: rang buoc 3 cuon, qua han, tra sach, phat, double-return ---
    BorrowList bl;
    bl.append(PhieuMuon{"PM101", "R01", "ISBN-1", "2026-10-01", "2026-10-15", "", false, 0});
    bl.append(PhieuMuon{"PM102", "R01", "ISBN-2", "2026-10-02", "2026-10-16", "", false, 0});
    bl.append(PhieuMuon{"PM103", "R01", "ISBN-3", "2026-10-03", "2026-10-17", "", false, 0});
    bl.append(PhieuMuon{"PM104", "R02", "ISBN-4", "2026-10-01", "2026-10-10", "", false, 0});

    check(bl.size() == 4, "BorrowList them 4 phieu muon");
    check(bl.countActiveByReader("R01") == 3, "BorrowList dem dung R01 dang giu 3 cuon");
    check(bl.hasActiveLoanForBook("ISBN-1"), "BorrowList nhan biet sach ISBN-1 dang duoc muon");
    check(!bl.hasActiveLoanForBook("ISBN-999"), "BorrowList nhan biet sach ISBN-999 chua duoc muon");
    check(bl.hasActiveLoanForReader("R01"), "BorrowList nhan biet R01 dang co phieu chua tra");
    check(bl.hasOverdueByReader("R02", "2026-10-15"), "BorrowList phat hien R02 qua han");
    check(!bl.hasOverdueByReader("R01", "2026-10-10"), "BorrowList R01 chua qua han vao 2026-10-10");

    long long fine = -1;
    check(bl.returnBook("PM104", "2026-10-13", fine) && fine == 15000, "Tra PM104 tre 3 ngay -> phat 15.000 VND");
    check(!bl.hasOverdueByReader("R02", "2026-10-15"), "Sau khi tra het, R02 khong con qua han");
    check(!bl.returnBook("PM104", "2026-10-14", fine), "Tu choi tra lai phieu PM104 da tra");
    check(bl.returnBook("PM101", "2026-10-10", fine) && fine == 0 && bl.countActiveByReader("R01") == 2,
          "Tra som PM101 -> phat 0 VND, giam so sach dang muon xuong 2");
    check(!bl.returnBook("PM-KHONGCO", "2026-10-15", fine), "Tu choi tra ma phieu khong ton tai");

    // --- 3. DynamicArray: Rule of 3, tu mo rong, doc/ghi nhi phan ---
    DynamicArray da(4);
    for (int i = 0; i < 25; ++i) {
        da.push_back(PhieuMuon{"PM" + std::to_string(i), "R01", "ISBN-1", "2026-10-01", "2026-10-10", "2026-10-10", true, 0});
    }
    check(da.size() == 25 && da.getCapacity() >= 25, "DynamicArray tu mo rong dung khi vuot capacity 4");

    DynamicArray copyCtor(da);
    check(copyCtor.size() == 25 && copyCtor.at(24).maPhieu == "PM24", "DynamicArray copy constructor doc lap");
    copyCtor.at(0).maPhieu = "MODIFIED";
    check(da.at(0).maPhieu == "PM0", "DynamicArray copy sau (khong dung chung bo nho)");

    DynamicArray assigned;
    assigned = da;
    assigned = assigned; // self-assignment
    check(assigned.size() == 25 && assigned.at(0).maPhieu == "PM0", "DynamicArray copy assignment + self-assignment an toan");

    const std::string tmpPath = "tests/tmp_dyn_test.dat";
    check(da.saveBinary(tmpPath), "DynamicArray luu nhi phan thanh cong");
    DynamicArray loaded;
    check(loaded.loadBinary(tmpPath) && loaded.size() == 25 && loaded.at(10).maPhieu == "PM10",
          "DynamicArray doc lai nhi phan dung du 25 phan tu");

    std::cout << "========================================\n";
    std::cout << "KET QUA test_hash_borrow_dyn: " << g_pass << " PASS | " << g_fail << " FAIL\n";
    return g_fail == 0 ? 0 : 1;
}
