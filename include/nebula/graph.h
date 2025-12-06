#pragma once

#include <cstddef>
#include <initializer_list>
#include <utility>
#include <vector>

namespace nebula {

struct Edge {
    std::size_t u{};
    std::size_t v{};
    int weight{1};
};

class Graph {
public:
    Graph() = default;
    Graph(std::size_t nodes, bool directed = false);
    Graph(std::size_t nodes, std::initializer_list<Edge> edges, bool directed = false);

    void resize(std::size_t nodes);
    std::size_t size() const { return adj_.size(); }
    bool directed() const { return directed_; }

    void add_edge(std::size_t u, std::size_t v, int weight = 1);
    const std::vector<std::pair<std::size_t, int>>& neighbors(std::size_t u) const;

    std::vector<std::size_t> bfs(std::size_t start) const;
    std::vector<std::size_t> dfs(std::size_t start) const;
    std::vector<int> shortest_unweighted(std::size_t start) const;

private:
    std::vector<std::vector<std::pair<std::size_t, int>>> adj_;
    bool directed_{false};
};

Graph make_graph(std::size_t nodes, const std::vector<Edge>& edges, bool directed = false);

} // namespace nebula
