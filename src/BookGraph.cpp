#include "BookGraph.h"
#include "Utils.h"
#include <iomanip>
#include <iostream>
#include <queue>

void BookGraph::buildFromBooks(const std::vector<Sach>& books) {
    vertices = books;
    adj.assign(vertices.size(), {});
    // Nối cạnh vô hướng giữa các sách cùng thể loại
    for (size_t i = 0; i < vertices.size(); ++i) {
        std::string catI = toLowerAscii(vertices[i].theLoai);
        for (size_t j = i + 1; j < vertices.size(); ++j) {
            if (catI == toLowerAscii(vertices[j].theLoai)) {
                adj[i].push_back(static_cast<int>(j));
                adj[j].push_back(static_cast<int>(i));
            }
        }
    }
}

int BookGraph::findIndexByISBN(const std::string& isbn) const {
    for (size_t i = 0; i < vertices.size(); ++i) {
        if (vertices[i].isbn == isbn) return static_cast<int>(i);
    }
    return -1;
}

int BookGraph::edgeCount() const {
    int sum = 0;
    for (const auto& lst : adj) sum += static_cast<int>(lst.size());
    return sum / 2;
}

std::vector<Sach> BookGraph::recommendBFS(const std::string& isbn, int maxItems) const {
    std::vector<Sach> result;
    int src = findIndexByISBN(isbn);
    if (src == -1) return result;

    std::vector<bool> visited(vertices.size(), false);
    std::queue<int> q;
    visited[src] = true;
    q.push(src);

    while (!q.empty() && static_cast<int>(result.size()) < maxItems) {
        int u = q.front();
        q.pop();
        if (u != src) {
            result.push_back(vertices[u]);
            if (static_cast<int>(result.size()) >= maxItems) break;
        }
        for (int v : adj[u]) {
            if (!visited[v]) {
                visited[v] = true;
                q.push(v);
            }
        }
    }
    return result;
}

void BookGraph::dfsHelper(int u, int sourceIdx, std::vector<bool>& visited, std::vector<Sach>& out, int maxItems) const {
    if (static_cast<int>(out.size()) >= maxItems) return;
    visited[u] = true;
    if (u != sourceIdx) {
        out.push_back(vertices[u]);
        if (static_cast<int>(out.size()) >= maxItems) return;
    }
    for (int v : adj[u]) {
        if (!visited[v]) {
            dfsHelper(v, sourceIdx, visited, out, maxItems);
            if (static_cast<int>(out.size()) >= maxItems) return;
        }
    }
}

std::vector<Sach> BookGraph::recommendDFS(const std::string& isbn, int maxItems) const {
    std::vector<Sach> result;
    int src = findIndexByISBN(isbn);
    if (src == -1) return result;
    std::vector<bool> visited(vertices.size(), false);
    dfsHelper(src, src, visited, result, maxItems);
    return result;
}

void BookGraph::printRecommendations(const std::string& isbn, bool useDFS, int maxItems) const {
    int src = findIndexByISBN(isbn);
    if (src == -1) {
        printError("Khong tim thay sach co ISBN '" + isbn + "' trong do thi!");
        return;
    }
    std::vector<Sach> recs = useDFS ? recommendDFS(isbn, maxItems) : recommendBFS(isbn, maxItems);
    printInfo("Sach goc: " + vertices[src].tenSach + " (The loai: " + vertices[src].theLoai
              + ") | Thuat toan: " + (useDFS ? "DFS" : "BFS"));
    if (recs.empty()) {
        printWarning("Khong co sach nao khac cung the loai!");
        return;
    }
    std::cout << Color::BOLD
              << std::left << std::setw(14) << "ISBN"
              << std::setw(32) << "Ten sach goi y"
              << std::setw(20) << "Tac gia"
              << std::right << std::setw(4) << "SL"
              << Color::RESET << "\n";
    std::cout << std::string(70, '-') << "\n";
    for (const auto& s : recs) {
        std::cout << std::left << std::setw(14) << s.isbn
                  << std::setw(32) << truncateText(s.tenSach, 31)
                  << std::setw(20) << truncateText(s.tacGia, 19)
                  << std::right << std::setw(4) << s.soLuong << "\n";
    }
}
