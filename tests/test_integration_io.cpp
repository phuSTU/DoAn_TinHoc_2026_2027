#include "LibraryManager.h"
#include <fstream>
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

static bool hasMagic(const std::string& path, const std::string& expected) {
    std::ifstream in(path, std::ios::binary);
    if (!in) return false;
    char buf[4] = {0, 0, 0, 0};
    in.read(buf, 4);
    return std::string(buf, 4) == expected;
}

int main() {
    std::cout << "=== TEST MODULE: INTEGRATION & BINARY I/O (DATA/*.DAT) ===\n";

    // 1. Kiem tra magic bytes cua 3 file nhi phan chinh
    check(hasMagic("data/sach.dat", "SAC1"), "data/sach.dat dung magic bytes SAC1");
    check(hasMagic("data/docgia.dat", "DGI1"), "data/docgia.dat dung magic bytes DGI1");
    check(hasMagic("data/phieumuon.dat", "PMU1"), "data/phieumuon.dat dung magic bytes PMU1");

    // 2. Nap toan bo du lieu mau bang LibraryManager
    LibraryManager lm("data");
    check(lm.loadData(), "LibraryManager::loadData() nap du lieu thanh cong");

    // 3. Kiem tra so luong toi thieu theo yeu cau de bai
    check(lm.getAVL().size() >= 50, "So luong sach >= 50 (yeu cau de bai)");
    check(lm.getHash().size() >= 20, "So luong doc gia >= 20 (yeu cau de bai)");
    check(lm.getBorrowList().size() >= 30, "So luong phieu muon >= 30 (yeu cau de bai)");
    check(lm.getHistory().size() >= 30, "Lich su giao dich duoc nap >= 30 ban ghi");

    // 4. Dong bo giua cac chi muc AVL, BST, Trie, Graph
    check(lm.getAVL().size() == lm.getBST().size(), "AVL va BST dong bo cung so luong sach");
    check(lm.getAVL().size() == lm.getTrie().getWordCount(), "AVL va Trie dong bo cung so luong sach");
    check(lm.getAVL().size() == lm.getGraph().vertexCount(), "AVL va BookGraph dong bo cung so dinh");
    check(lm.getAVL().isBalanced(), "Cay AVL nap tu data/sach.dat van can bang");

    // 5. Kiem tra so lieu thuc te Demo Menu 5 (Lap, Cau, Data)
    int vLap = 0, vCau = 0, vData = 0;
    auto rLap = lm.getTrie().autocomplete("Lap", 20, &vLap);
    auto rCau = lm.getTrie().autocomplete("Cau", 20, &vCau);
    auto rData = lm.getTrie().autocomplete("Data", 20, &vData);
    check(rLap.size() == 5, "Trie 'Lap' tren du lieu mau tra dung 5 sach");
    check(rCau.size() == 2, "Trie 'Cau' tren du lieu mau tra dung 2 sach");
    check(rData.size() == 2, "Trie 'Data' tren du lieu mau tra dung 2 sach");
    check(lm.getTrie().getNodeCount() == 1158, "Tong so nut Trie tren 60 sach = 1158");

    // 6. Kiem tra an toan voi thu muc du lieu hong (sai magic bytes)
    const std::string badDir = "tests/tmp_bad_data";
    {
        std::ofstream f(badDir + "/sach.dat", std::ios::binary);
        f << "XXXX_CORRUPTED";
    }
    LibraryManager badLm(badDir);
    badLm.loadData();
    check(badLm.getAVL().size() == 0, "Khong nap du lieu sai magic bytes (tranh crash)");

    std::cout << "========================================\n";
    std::cout << "KET QUA test_integration_io: " << g_pass << " PASS | " << g_fail << " FAIL\n";
    return g_fail == 0 ? 0 : 1;
}
