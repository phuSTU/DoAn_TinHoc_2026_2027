#ifndef BOOK_GRAPH_H
#define BOOK_GRAPH_H

#include "Models.h"
#include <string>
#include <vector>

// Đồ thị vô hướng biểu diễn bằng danh sách kề: Gợi ý sách cùng thể loại (BFS / DFS)
class BookGraph {
private:
    std::vector<std::vector<int>> adj;
    std::vector<Sach> vertices;

    void dfsHelper(int u, int sourceIdx, std::vector<bool>& visited, std::vector<Sach>& out, int maxItems) const;

public:
    BookGraph() = default;
    void buildFromBooks(const std::vector<Sach>& books);
    int findIndexByISBN(const std::string& isbn) const;

    std::vector<Sach> recommendBFS(const std::string& isbn, int maxItems = 10) const;
    std::vector<Sach> recommendDFS(const std::string& isbn, int maxItems = 10) const;
    void printRecommendations(const std::string& isbn, bool useDFS = false, int maxItems = 10) const;

    int vertexCount() const { return static_cast<int>(vertices.size()); }
    int edgeCount() const;
};

#endif
