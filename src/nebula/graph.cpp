#include "nebula/graph.h"

#include <queue>
#include <stdexcept>

namespace nebula {

Graph::Graph(std::size_t nodes, bool directed) : adj_(nodes), directed_(directed) {}

Graph::Graph(std::size_t nodes, std::initializer_list<Edge> edges, bool directed)
    : Graph(nodes, directed) {
    for (const auto& e : edges)
        add_edge(e.u, e.v, e.weight);
}

void Graph::resize(std::size_t nodes) { adj_.resize(nodes); }

void Graph::add_edge(std::size_t u, std::size_t v, int weight) {
    if (u >= adj_.size() || v >= adj_.size())
        throw std::out_of_range("Graph::add_edge indices out of range");
    adj_[u].push_back({v, weight});
    if (!directed_)
        adj_[v].push_back({u, weight});
}

const std::vector<std::pair<std::size_t, int>>& Graph::neighbors(std::size_t u) const {
    if (u >= adj_.size())
        throw std::out_of_range("Graph::neighbors index out of range");
    return adj_[u];
}

std::vector<std::size_t> Graph::bfs(std::size_t start) const {
    if (start >= adj_.size())
        throw std::out_of_range("Graph::bfs start out of range");
    std::vector<std::size_t> order;
    order.reserve(adj_.size());
    std::vector<char> visited(adj_.size(), 0);
    std::queue<std::size_t> q;
    visited[start] = 1;
    q.push(start);
    while (!q.empty()) {
        auto node = q.front();
        q.pop();
        order.push_back(node);
        for (const auto& edge : adj_[node]) {
            auto next = edge.first;
            if (visited[next])
                continue;
            visited[next] = 1;
            q.push(next);
        }
    }
    return order;
}

std::vector<std::size_t> Graph::dfs(std::size_t start) const {
    if (start >= adj_.size())
        throw std::out_of_range("Graph::dfs start out of range");
    std::vector<std::size_t> order;
    order.reserve(adj_.size());
    std::vector<char> visited(adj_.size(), 0);
    std::vector<std::size_t> stack;
    stack.push_back(start);
    visited[start] = 1;
    while (!stack.empty()) {
        auto node = stack.back();
        stack.pop_back();
        order.push_back(node);
        const auto& edges = adj_[node];
        for (auto it = edges.rbegin(); it != edges.rend(); ++it) {
            auto next = it->first;
            if (visited[next])
                continue;
            visited[next] = 1;
            stack.push_back(next);
        }
    }
    return order;
}

std::vector<int> Graph::shortest_unweighted(std::size_t start) const {
    if (start >= adj_.size())
        throw std::out_of_range("Graph::shortest_unweighted start out of range");
    std::vector<int> dist(adj_.size(), -1);
    std::queue<std::size_t> q;
    dist[start] = 0;
    q.push(start);
    while (!q.empty()) {
        auto node = q.front();
        q.pop();
        for (const auto& edge : adj_[node]) {
            auto next = edge.first;
            if (dist[next] != -1)
                continue;
            dist[next] = dist[node] + 1;
            q.push(next);
        }
    }
    return dist;
}

Graph make_graph(std::size_t nodes, const std::vector<Edge>& edges, bool directed) {
    Graph g(nodes, directed);
    for (const auto& e : edges)
        g.add_edge(e.u, e.v, e.weight);
    return g;
}

} // namespace nebula
