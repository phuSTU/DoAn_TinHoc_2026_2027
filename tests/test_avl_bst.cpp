#include "AVLTree.h"
#include "BSTree.h"
#include <cmath>
#include <iostream>
#include <string>
#include <vector>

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

static Sach makeBook(const std::string& isbn, const std::string& title, const std::string& cat = "CNTT") {
    return Sach{isbn, title, cat, "Tac Gia", 2024, 5};
}

int main() {
    std::cout << "=== TEST MODULE: AVL TREE & BSTREE ===\n";

    // --- 1. AVL: 4 truong hop quay (LL, RR, LR, RL) ---
    {
        AVLTree tLL;
        tLL.insert(makeBook("30", "S30"));
        tLL.insert(makeBook("20", "S20"));
        tLL.insert(makeBook("10", "S10"));
        check(tLL.isBalanced() && tLL.height() == 2, "AVL quay LL (30,20,10) -> cao 2, can bang");
    }
    {
        AVLTree tRR;
        tRR.insert(makeBook("10", "S10"));
        tRR.insert(makeBook("20", "S20"));
        tRR.insert(makeBook("30", "S30"));
        check(tRR.isBalanced() && tRR.height() == 2, "AVL quay RR (10,20,30) -> cao 2, can bang");
    }
    {
        AVLTree tLR;
        tLR.insert(makeBook("30", "S30"));
        tLR.insert(makeBook("10", "S10"));
        tLR.insert(makeBook("20", "S20"));
        check(tLR.isBalanced() && tLR.height() == 2, "AVL quay LR (30,10,20) -> cao 2, can bang");
    }
    {
        AVLTree tRL;
        tRL.insert(makeBook("10", "S10"));
        tRL.insert(makeBook("30", "S30"));
        tRL.insert(makeBook("20", "S20"));
        check(tRL.isBalanced() && tRL.height() == 2, "AVL quay RL (10,30,20) -> cao 2, can bang");
    }

    // --- 2. AVL: Trung khoa, tim kiem, cap nhat ---
    AVLTree avl;
    check(avl.insert(makeBook("978-604-0001", "Lap trinh C++")), "AVL chen sach moi thanh cong");
    check(!avl.insert(makeBook("978-604-0001", "Ban trung")), "AVL tu choi ISBN trung");
    check(avl.size() == 1, "AVL giu nguyen kich thuoc khi chen trung");
    Sach* found = avl.search("978-604-0001");
    check(found != nullptr && found->tenSach == "Lap trinh C++", "AVL tim thay ISBN vua chen");
    check(avl.search("978-999-9999") == nullptr, "AVL tra nullptr khi ISBN khong ton tai");

    // --- 3. AVL: Stress test 200 sach tang dan (kiem tra chieu cao <= 1.44*log2(N+2)) ---
    avl.clear();
    for (int i = 1; i <= 200; ++i) {
        std::string num = std::to_string(1000 + i);
        avl.insert(makeBook("ISBN-" + num, "Sach " + num));
    }
    int maxAllowedHeight = static_cast<int>(std::ceil(1.44 * std::log2(202.0)));
    check(avl.size() == 200, "AVL chen du 200 sach tang dan");
    check(avl.isBalanced(), "AVL van can bang sau 200 lan chen tang dan");
    check(avl.height() <= maxAllowedHeight, "AVL chieu cao <= 1.44 * log2(N+2)");

    // Kiem tra thu tu in-order tang dan
    auto allBooks = avl.getAllInOrder();
    bool sorted = true;
    for (size_t i = 1; i < allBooks.size(); ++i) {
        if (allBooks[i - 1].isbn >= allBooks[i].isbn) {
            sorted = false;
            break;
        }
    }
    check(sorted, "AVL duyet in-order tang dan dung 200 phan tu");

    // --- 4. AVL: Xoa (khong ton tai, la, 1 con, 2 con, nhieu nut lien tiep) ---
    check(!avl.remove("ISBN-KHONGCO"), "AVL xoa ISBN khong ton tai tra false");
    bool removeOk = true;
    for (int i = 1; i <= 100; ++i) {
        std::string num = std::to_string(1000 + i * 2);
        if (!avl.remove("ISBN-" + num)) {
            removeOk = false;
            break;
        }
    }
    check(removeOk && avl.size() == 100, "AVL xoa 100 sach chan thanh cong");
    check(avl.isBalanced(), "AVL van can bang sau khi xoa 100 nut");
    check(avl.search("ISBN-1002") == nullptr, "AVL khong tim thay sach da xoa");
    check(avl.search("ISBN-1001") != nullptr, "AVL van giu nguyen sach chua xoa");

    // --- 5. BST: Chen, suy bien, duyet theo ten, tim tien to ---
    BSTree bst;
    bst.insert(makeBook("1", "Cau truc du lieu"));
    bst.insert(makeBook("2", "Lap trinh C++ co ban"));
    bst.insert(makeBook("3", "Lap trinh Python"));
    bst.insert(makeBook("4", "Data Science"));
    check(bst.size() == 4, "BST chen 4 sach thanh cong");

    auto bstSorted = bst.getAllInOrder();
    bool nameSorted = true;
    for (size_t i = 1; i < bstSorted.size(); ++i) {
        if (bstSorted[i - 1].tenSach > bstSorted[i].tenSach) {
            nameSorted = false;
            break;
        }
    }
    check(nameSorted, "BST duyet in-order theo ten dung thu tu");

    int visited = 0;
    auto prefixRes = bst.searchByPrefix("LAP", &visited);
    check(prefixRes.size() == 2 && visited > 0, "BST tim tien to 'LAP' khong phan biet hoa thuong");
    check(bst.searchByPrefix("XYZ").empty(), "BST tra rong khi khong khop tien to");

    // Kiem tra BST suy bien khi chen tang dan
    std::vector<Sach> ordered;
    for (int i = 1; i <= 50; ++i) {
        std::string idx = (i < 10 ? "0" : "") + std::to_string(i);
        ordered.push_back(makeBook("I" + idx, "Ten " + idx));
    }
    bst.rebuildFromList(ordered);
    check(bst.height() == 50, "BST suy bien dung chieu cao = 50 khi chen tang dan");

    std::cout << "========================================\n";
    std::cout << "KET QUA test_avl_bst: " << g_pass << " PASS | " << g_fail << " FAIL\n";
    return g_fail == 0 ? 0 : 1;
}
