#include "nebula/disjoint_set.h"

#include <stdexcept>
#include <utility>

namespace nebula {

DisjointSet::DisjointSet(std::size_t size) : parent_(size), rank_(size, 0), components_(size) {
    for (std::size_t i = 0; i < size; ++i)
        parent_[i] = i;
}

std::size_t DisjointSet::make_set() {
    std::size_t id = parent_.size();
    parent_.push_back(id);
    rank_.push_back(0);
    ++components_;
    return id;
}

std::size_t DisjointSet::find(std::size_t x) {
    if (x >= parent_.size())
        throw std::out_of_range("DisjointSet::find out of range");
    std::size_t root = x;
    while (parent_[root] != root)
        root = parent_[root];
    while (parent_[x] != x) {
        std::size_t parent = parent_[x];
        parent_[x] = root;
        x = parent;
    }
    return root;
}

bool DisjointSet::unite(std::size_t a, std::size_t b) {
    std::size_t root_a = find(a);
    std::size_t root_b = find(b);
    if (root_a == root_b)
        return false;
    if (rank_[root_a] < rank_[root_b])
        std::swap(root_a, root_b);
    parent_[root_b] = root_a;
    if (rank_[root_a] == rank_[root_b])
        ++rank_[root_a];
    --components_;
    return true;
}

} // namespace nebula
