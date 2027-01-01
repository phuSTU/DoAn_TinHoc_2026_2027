#include "AVLTree.h"
#include "BSTree.h"
#include "BookGraph.h"
#include "BorrowList.h"
#include "DynamicArray.h"
#include "HashTable.h"
#include "LibraryManager.h"
#include "Trie.h"
#include "Utils.h"
#include <cassert>
#include <iostream>
#include <vector>

static int g_passed = 0;
static int g_failed = 0;

#define CHECK(cond, name)                                                   \
    do {                                                                    \
        if (cond) {                                                         \
            ++g_passed;                                                     \
            std::cout << "[PASS] " << name << "\n";                         \
        } else {                                                            \
            ++g_failed;                                                     \
            std::cout << "[FAIL] " << name << "\n";                         \
        }                                                                   \
    } while (0)

int main() {
    std::cout << "=== BO UNIT TEST TU DONG - LIBRARY MANAGEMENT ===\n";

    // 1. Test Utils / Date / Fine
    CHECK(isValidDate("2024-02-29"), "Nam nhuan 2024-02-29 hop le");
    CHECK(!isValidDate("2026-02-29"), "Nam khong nhuan 2026-02-29 khong hop le");
    CHECK(!isValidDate("2026-04-31"), "Ngay 2026-04-31 khong hop le");
    CHECK(tinhTienPhat("2026-10-01", "2026-10-05") == 20000, "Tinh phat tre 4 ngay = 20.000 VND");
    CHECK(tinhTienPhat("2026-10-10", "2026-10-08") == 0, "Tra truoc han = 0 VND");
    CHECK(isValidEmail("sv@university.edu.vn"), "Email hop le");
    CHECK(!isValidEmail("abc@"), "Email thieu domain bi tu choi");
    CHECK(isValidPhone("0912345678"), "SDT 10 so hop le");
    CHECK(!isValidPhone("09123"), "SDT thieu so bi tu choi");

    // 2. Test AVL Tree
    AVLTree avl;
    for (int i = 1; i <= 50; ++i) {
        std::string id = "978-0-" + std::to_string(1000 + i);
        avl.insert({id, "Book " + std::to_string(i), "CNTT", "Author A", 2020 + (i % 6), 5});
    }
    CHECK(avl.size() == 50, "AVL chen 50 sach tang dan");
    CHECK(avl.isBalanced(), "AVL van can bang sau 50 phep chen tang dan");
    CHECK(avl.height() <= 6, "Chieu cao AVL voi 50 phan tu <= 6");
    CHECK(!avl.insert({"978-0-1010", "Dup", "CNTT", "Author A", 2022, 1}), "AVL tu choi ISBN trung");
    CHECK(avl.search("978-0-1025") != nullptr, "AVL tim thay ISBN ton tai");
    CHECK(avl.remove("978-0-1025"), "AVL xoa thanh cong");
    CHECK(avl.search("978-0-1025") == nullptr && avl.isBalanced(), "AVL sau khi xoa van can bang");

    // 3. Test BST
    BSTree bst;
    bst.rebuildFromList(avl.getAllInOrder());
    CHECK(bst.size() == 49, "BST dong bo 49 sach");
    auto bPrefix = bst.searchByPrefix("book 1");
    CHECK(!bPrefix.empty(), "BST tim tien to 'book 1' khong phan biet hoa thuong");

    // 4. Test Hash Table
    HashTable ht(17);
    for (int i = 0; i < 40; ++i) {
        ht.insertOrUpdate({"07920000" + std::to_string(1000 + i), "Reader " + std::to_string(i),
                           "r" + std::to_string(i) + "@mail.com", "0901234567", "Sinh vien"});
    }
    CHECK(ht.size() == 40, "HashTable chen 40 doc gia (co separate chaining)");
    CHECK(ht.getStats().collisionCount > 0, "HashTable xu ly nhieu va cham chinh xac");
    CHECK(ht.search("079200001025") != nullptr, "HashTable tim dung doc gia");
    CHECK(ht.remove("079200001025") && ht.search("079200001025") == nullptr, "HashTable xoa dung doc gia");
    // Chống tràn số âm với chuỗi rất dài
    ht.insertOrUpdate({"999999999999999999999999999999", "Long ID", "long@mail.com", "0901234567", "VIP"});
    CHECK(ht.search("999999999999999999999999999999") != nullptr, "HashTable an toan voi khoa dai (khong tran so am)");

    // 5. Test BorrowList
    BorrowList bl;
    bl.append({"PM01", "079200001001", "978-0-1001", "2026-10-01", "2026-10-15", "", false, 0});
    bl.append({"PM02", "079200001001", "978-0-1002", "2026-12-20", "2027-01-05", "", false, 0});
    CHECK(bl.countActiveByReader("079200001001") == 2, "Dem dung so sach dang muon = 2");
    CHECK(bl.hasOverdueByReader("079200001001", "2026-12-29"), "Phat hien doc gia co sach qua han");
    CHECK(bl.hasActiveLoanForBook("978-0-1001"), "Phat hien sach dang duoc muon");
    long long fine = 0;
    CHECK(bl.returnBook("PM01", "2026-10-20", fine) && fine == 25000, "Tra sach PM01 tinh phat tre 5 ngay = 25.000 VND");
    CHECK(!bl.hasOverdueByReader("079200001001", "2026-12-29"), "Sau khi tra sach tre thi het qua han");

    // 6. Test DynamicArray (Rule of 3 + Binary)
    DynamicArray arr(2);
    arr.push_back({"PM01", "01", "I1", "2026-10-01", "2026-10-10", "", false, 0});
    arr.push_back({"PM02", "02", "I2", "2026-10-02", "2026-10-11", "", false, 0});
    arr.push_back({"PM03", "03", "I3", "2026-10-03", "2026-10-12", "2026-10-15", true, 15000});
    DynamicArray copyArr = arr;
    CHECK(copyArr.size() == 3 && copyArr.at(2).tienPhat == 15000, "DynamicArray copy constructor + resize dung");
    CHECK(arr.saveBinary("tests/tmp_history.dat"), "DynamicArray luu nhi phan thanh cong");
    DynamicArray loadedArr;
    CHECK(loadedArr.loadBinary("tests/tmp_history.dat") && loadedArr.size() == 3, "DynamicArray doc nhi phan thanh cong");

    // 7. Test BookGraph (BFS & DFS)
    BookGraph g;
    std::vector<Sach> gBooks = {
        {"I1", "Cpp Basics", "CNTT", "A", 2022, 3},
        {"I2", "Data Structures", "CNTT", "B", 2023, 2},
        {"I3", "Algorithms", "CNTT", "C", 2024, 4},
        {"I4", "World History", "Lich su", "D", 2021, 5}
    };
    g.buildFromBooks(gBooks);
    auto bfs = g.recommendBFS("I1", 10);
    auto dfs = g.recommendDFS("I1", 10);
    CHECK(bfs.size() == 2 && dfs.size() == 2, "BookGraph BFS va DFS goi y dung 2 sach cung the loai");

    // 8. Test Trie (CTDL tự tìm hiểu)
    Trie trie;
    trie.insert({"I1", "Lap trinh C++ co ban", "CNTT", "Nguyen A", 2022, 5});
    trie.insert({"I2", "Lap trinh Python nang cao", "CNTT", "Tran B", 2023, 3});
    trie.insert({"I3", "Cau truc du lieu va giai thuat", "CNTT", "Le C", 2024, 4});
    CHECK(trie.startsWith("lap trinh"), "Trie startsWith khong phan biet hoa thuong");
    CHECK(trie.autocomplete("LAP").size() == 2, "Trie autocomplete 'LAP' tra ve dung 2 ket qua");
    CHECK(trie.remove("Lap trinh C++ co ban", "I1"), "Trie xoa 1 sach thanh cong");
    CHECK(trie.autocomplete("lap").size() == 1, "Sau khi xoa, Trie autocomplete 'lap' con 1 ket qua");

    // 9. Test full binary load/save on sample data dir
    LibraryManager mgr("data");
    CHECK(mgr.loadData(), "LibraryManager tai file nhi phan data/*.dat thanh cong");
    CHECK(mgr.getAVL().size() >= 50, "Du lieu mau co >= 50 sach");
    CHECK(mgr.getHash().size() >= 20, "Du lieu mau co >= 20 doc gia");
    CHECK(mgr.getBorrowList().size() >= 30, "Du lieu mau co >= 30 phieu muon");

    std::cout << "=================================================\n";
    std::cout << "KET QUA: " << g_passed << " PASS | " << g_failed << " FAIL\n";
    return g_failed == 0 ? 0 : 1;
}
