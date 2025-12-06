#pragma once

#include <optional>
#include <vector>

namespace nebula {

struct TreeNode {
    int val{};
    TreeNode* left{nullptr};
    TreeNode* right{nullptr};

    TreeNode() = default;
    explicit TreeNode(int value, TreeNode* l = nullptr, TreeNode* r = nullptr)
        : val(value), left(l), right(r) {}
};

class BinaryTree {
public:
    BinaryTree() = default;
    explicit BinaryTree(const std::vector<std::optional<int>>& level_order);
    explicit BinaryTree(TreeNode* root);

    BinaryTree(const BinaryTree&) = delete;
    BinaryTree& operator=(const BinaryTree&) = delete;

    BinaryTree(BinaryTree&& other) noexcept;
    BinaryTree& operator=(BinaryTree&& other) noexcept;

    ~BinaryTree();

    TreeNode* root() const { return root_; }
    TreeNode* release();

    std::vector<std::optional<int>> level_order() const;

private:
    TreeNode* root_{nullptr};

    void clear(TreeNode* node);
};

TreeNode* clone_tree(const TreeNode* root);

} // namespace nebula
