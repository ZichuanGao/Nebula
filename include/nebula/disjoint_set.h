#pragma once

#include <cstddef>
#include <vector>

namespace nebula {

class DisjointSet {
public:
    explicit DisjointSet(std::size_t size = 0);

    std::size_t make_set();
    std::size_t find(std::size_t x);
    bool unite(std::size_t a, std::size_t b);

    std::size_t size() const { return parent_.size(); }
    std::size_t components() const { return components_; }

private:
    std::vector<std::size_t> parent_;
    std::vector<std::size_t> rank_;
    std::size_t components_{0};
};

} // namespace nebula
