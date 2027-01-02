#include "BookGraph.h"
#include "Trie.h"
#include <iostream>
#include <set>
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

int main() {
    std::cout << "=== TEST MODULE: BOOK GRAPH (BFS/DFS) & TRIE (PREFIX TREE) ===\n";

    // --- 1. BookGraph ---
    std::vector<Sach> books = {
        {"ISBN-1", "Lap trinh C++", "CNTT", "A", 2022, 5},
        {"ISBN-2", "Cau truc du lieu", "CNTT", "B", 2023, 5},
        {"ISBN-3", "Mang may tinh", "CNTT", "C", 2021, 5},
        {"ISBN-4", "Toan roi rac", "Khoa hoc", "D", 2020, 5},
        {"ISBN-5", "Vat ly dai cuong", "Khoa hoc", "E", 2019, 5},
        {"ISBN-6", "Tieu thuyet le", "Van hoc", "F", 2022, 5}
    };

    BookGraph graph;
    graph.buildFromBooks(books);
    check(graph.vertexCount() == 6, "BookGraph tao du 6 dinh");
    // CNTT: K3 = 3 canh; Khoa hoc: K2 = 1 canh; Van hoc: 0 canh => tong = 4 canh
    check(graph.edgeCount() == 4, "BookGraph tao dung 4 canh vo huong giua sach cung the loai");
    check(graph.findIndexByISBN("ISBN-2") == 1, "BookGraph tim dung index ISBN-2");
    check(graph.findIndexByISBN("ISBN-999") == -1, "BookGraph tra -1 voi ISBN khong ton tai");

    auto bfs = graph.recommendBFS("ISBN-1", 10);
    auto dfs = graph.recommendDFS("ISBN-1", 10);
    check(bfs.size() == 2 && dfs.size() == 2, "BFS va DFS goi y dung 2 sach cung the loai CNTT");

    std::set<std::string> bfsIsbn;
    for (const auto& s : bfs) bfsIsbn.insert(s.isbn);
    check(bfsIsbn.count("ISBN-1") == 0 && bfsIsbn.size() == 2, "BFS khong chua sach goc va khong lap");

    check(graph.recommendBFS("ISBN-6", 10).empty(), "Sach co lap (khong co sach cung the loai) tra rong");
    check(graph.recommendBFS("ISBN-KHONGCO", 10).empty(), "ISBN khong ton tai tra danh sach goi y rong");
    check(graph.recommendBFS("ISBN-1", 1).size() == 1, "BFS ton trong gioi han maxItems = 1");

    // --- 2. Trie ---
    Trie trie;
    for (const auto& s : books) trie.insert(s);
    trie.insert({"ISBN-7", "Lap trinh Python", "CNTT", "G", 2024, 3});
    // Them sach trung ten khac ISBN
    trie.insert({"ISBN-8", "Lap trinh C++", "CNTT", "H", 2025, 2});

    check(trie.getWordCount() == 8, "Trie dem dung 8 dau sach da chen");
    check(trie.getNodeCount() > 10, "Trie khoi tao du so nut ky tu");
    check(trie.startsWith("lap"), "Trie startsWith('lap') khong phan biet hoa thuong");
    check(trie.startsWith("LAP TRINH"), "Trie startsWith('LAP TRINH') voi chu hoa");
    check(!trie.startsWith("xyz"), "Trie startsWith('xyz') tra false");

    int visited = 0;
    auto acLap = trie.autocomplete("Lap", 20, &visited);
    check(acLap.size() == 3 && visited > 0, "Trie autocomplete 'Lap' tra du 3 sach (ke ca trung ten)");
    check(trie.autocomplete("Lap", 2).size() == 2, "Trie autocomplete ton trong tham so limit = 2");
    check(trie.autocomplete("KhongTonTai").empty(), "Trie autocomplete tien to khong co tra rong");

    // Xoa 1 sach trong 2 sach cung ten, sach con lai & tien to chung van giu nguyen
    check(trie.remove("Lap trinh C++", "ISBN-1"), "Trie xoa dung ISBN-1 trung ten");
    check(!trie.remove("Lap trinh C++", "ISBN-1"), "Trie xoa lai ISBN-1 tra false");
    check(trie.autocomplete("Lap", 20).size() == 2, "Sau khi xoa ISBN-1, Trie 'Lap' con 2 ket qua");
    check(trie.startsWith("Lap trinh C++"), "Van giu nhanh dung chung cho ISBN-8");

    trie.clear();
    check(trie.getWordCount() == 0 && trie.autocomplete("Lap").empty(), "Trie clear dua ve trang thai rong");

    std::cout << "========================================\n";
    std::cout << "KET QUA test_graph_trie: " << g_pass << " PASS | " << g_fail << " FAIL\n";
    return g_fail == 0 ? 0 : 1;
}
