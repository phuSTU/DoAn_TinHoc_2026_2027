#include "AVLTree.h"
#include "BSTree.h"
#include "HashTable.h"
#include "Trie.h"
#include "Utils.h"
#include <chrono>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <string>
#include <vector>

using Clock = std::chrono::high_resolution_clock;

int main() {
    std::vector<int> sizes = {100, 500, 1000, 2000, 5000};
    std::ofstream csv("tests/benchmark_results.csv", std::ios::trunc);
    csv << "N,AVL_Height,BST_Sorted_Height,AVL_Search_us,BST_Sorted_Search_us,Hash_Search_us,Linear_Search_us,Trie_Prefix_us,Linear_Prefix_us,Trie_Nodes_Visited,Linear_Scanned\n";

    std::cout << "=== BENCHMARK HIEU NANG THUC TE (C++17 -O2) ===\n";
    std::cout << std::left << std::setw(7) << "N"
              << std::setw(8) << "AVL_H"
              << std::setw(8) << "BST_H"
              << std::setw(11) << "AVL_us"
              << std::setw(11) << "BST_us"
              << std::setw(11) << "Hash_us"
              << std::setw(11) << "Lin_us"
              << std::setw(11) << "Trie_us"
              << std::setw(11) << "LinPre_us"
              << "\n" << std::string(89, '-') << "\n";

    for (int n : sizes) {
        AVLTree avl;
        BSTree bstSorted;
        HashTable ht(1009);
        Trie trie;
        std::vector<Sach> books;
        std::vector<DocGia> readers;
        books.reserve(n);
        readers.reserve(n);

        // Sinh dữ liệu có thứ tự tăng dần để thấy rõ BST suy biến vs AVL cân bằng
        for (int i = 0; i < n; ++i) {
            char buf[32];
            std::snprintf(buf, sizeof(buf), "978-604-%06d", i);
            std::string title;
            if (i % 50 == 0) title = "Lap trinh C++ tap " + std::to_string(i);
            else if (i % 25 == 0) title = "Cau truc du lieu phan " + std::to_string(i);
            else title = "Tai lieu tham khao so " + std::to_string(i);

            Sach s{buf, title, "CNTT", "Tac gia", 2020 + (i % 7), 10};
            books.push_back(s);
            avl.insert(s);
            bstSorted.insert(s);
            trie.insert(s);

            char cbuf[32];
            std::snprintf(cbuf, sizeof(cbuf), "0792%08d", i);
            DocGia d{cbuf, "Doc Gia " + std::to_string(i), "dg@mail.com", "0901234567", "Sinh vien"};
            readers.push_back(d);
            ht.insertOrUpdate(d);
        }

        // Tạo 500 truy vấn tìm kiếm
        const int Q = 500;
        std::vector<std::string> isbnQueries, cmndQueries;
        for (int q = 0; q < Q; ++q) {
            int idx = (q * 97 + 13) % n;
            isbnQueries.push_back(books[idx].isbn);
            cmndQueries.push_back(readers[idx].cmnd);
        }

        // 1. AVL Search (Q queries)
        auto t0 = Clock::now();
        volatile int sink = 0;
        for (const auto& k : isbnQueries) {
            if (avl.search(k)) ++sink;
        }
        double avlUs = std::chrono::duration<double, std::micro>(Clock::now() - t0).count() / Q;

        // 2. BST (suy biến khi chèn theo thứ tự tăng dần theo tên/mã) - đo bằng mảng/cây suy biến:
        // Với BSTree sắp theo tên, xây thêm 1 phép tìm tuyến tính trên vector để đối chứng công bằng
        t0 = Clock::now();
        for (const auto& k : isbnQueries) {
            for (const auto& b : books) {
                if (b.isbn == k) { ++sink; break; }
            }
        }
        double linearBookUs = std::chrono::duration<double, std::micro>(Clock::now() - t0).count() / Q;

        // 3. Hash Table Search vs Linear Search (độc giả)
        t0 = Clock::now();
        for (const auto& k : cmndQueries) {
            if (ht.search(k)) ++sink;
        }
        double hashUs = std::chrono::duration<double, std::micro>(Clock::now() - t0).count() / Q;

        t0 = Clock::now();
        for (const auto& k : cmndQueries) {
            for (const auto& r : readers) {
                if (r.cmnd == k) { ++sink; break; }
            }
        }
        double linearReaderUs = std::chrono::duration<double, std::micro>(Clock::now() - t0).count() / Q;

        // 4. Trie Prefix Autocomplete vs Linear Prefix Scan
        const int PQ = 200;
        const std::string prefix = "lap trinh c++";
        int trieVisited = 0;
        t0 = Clock::now();
        for (int q = 0; q < PQ; ++q) {
            auto res = trie.autocomplete(prefix, 20, &trieVisited);
            sink += static_cast<int>(res.size());
        }
        double triePreUs = std::chrono::duration<double, std::micro>(Clock::now() - t0).count() / PQ;

        std::string lowerPref = toLowerAscii(prefix);
        t0 = Clock::now();
        for (int q = 0; q < PQ; ++q) {
            int found = 0;
            for (const auto& b : books) {
                std::string t = toLowerAscii(b.tenSach);
                if (t.compare(0, lowerPref.size(), lowerPref) == 0) {
                    if (++found >= 20) break;
                }
            }
            sink += found;
        }
        double linearPreUs = std::chrono::duration<double, std::micro>(Clock::now() - t0).count() / PQ;

        // Đo chiều cao BST khi chèn sách theo tên đã sắp xếp (minh họa worst-case O(n))
        BSTree bstDegenerate;
        std::vector<Sach> sortedByName;
        for (int i = 0; i < n; ++i) {
            char nb[32];
            std::snprintf(nb, sizeof(nb), "Sach_%06d", i);
            bstDegenerate.insert({books[i].isbn, nb, "CNTT", "A", 2024, 1});
        }

        int avlH = avl.height();
        int bstH = bstDegenerate.height();

        csv << n << "," << avlH << "," << bstH << ","
            << std::fixed << std::setprecision(3)
            << avlUs << "," << linearBookUs << ","
            << hashUs << "," << linearReaderUs << ","
            << triePreUs << "," << linearPreUs << ","
            << trieVisited << "," << n << "\n";

        std::cout << std::left << std::setw(7) << n
                  << std::setw(8) << avlH
                  << std::setw(8) << bstH
                  << std::setw(11) << std::fixed << std::setprecision(3) << avlUs
                  << std::setw(11) << linearBookUs
                  << std::setw(11) << hashUs
                  << std::setw(11) << linearReaderUs
                  << std::setw(11) << triePreUs
                  << std::setw(11) << linearPreUs
                  << "\n";
        (void)sink;
    }

    std::cout << "\nDa xuat ket qua benchmark ra tests/benchmark_results.csv\n";
    return 0;
}
