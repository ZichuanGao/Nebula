#include "nebula/tree.h"

#include <queue>
#include <vector>

namespace nebula {

BinaryTree::BinaryTree(const std::vector<std::optional<int>>& level_order) {
    if (level_order.empty() || !level_order.front())
        return;
    root_ = new TreeNode(level_order.front().value());
    std::queue<TreeNode*> q;
    q.push(root_);
    std::size_t index = 1;
    while (!q.empty() && index < level_order.size()) {
        TreeNode* node = q.front();
        q.pop();

        if (index < level_order.size() && level_order[index].has_value()) {
            node->left = new TreeNode(level_order[index].value());
            q.push(node->left);
        }
        ++index;

        if (index < level_order.size() && level_order[index].has_value()) {
            node->right = new TreeNode(level_order[index].value());
            q.push(node->right);
        }
        ++index;
    }
}

BinaryTree::BinaryTree(TreeNode* root) : root_(root) {}

BinaryTree::BinaryTree(BinaryTree&& other) noexcept { *this = std::move(other); }

BinaryTree& BinaryTree::operator=(BinaryTree&& other) noexcept {
    if (this == &other)
        return *this;
    clear(root_);
    root_ = other.root_;
    other.root_ = nullptr;
    return *this;
}

BinaryTree::~BinaryTree() { clear(root_); }

TreeNode* BinaryTree::release() {
    TreeNode* raw = root_;
    root_ = nullptr;
    return raw;
}

std::vector<std::optional<int>> BinaryTree::level_order() const {
    std::vector<std::optional<int>> result;
    if (!root_)
        return result;
    std::queue<const TreeNode*> q;
    q.push(root_);
    while (!q.empty()) {
        const TreeNode* node = q.front();
        q.pop();
        if (!node) {
            result.push_back(std::nullopt);
            continue;
        }
        result.push_back(node->val);
        q.push(node->left);
        q.push(node->right);
    }
    while (!result.empty() && !result.back().has_value())
        result.pop_back();
    return result;
}

void BinaryTree::clear(TreeNode* node) {
    if (!node)
        return;
    std::vector<TreeNode*> stack;
    stack.push_back(node);
    while (!stack.empty()) {
        TreeNode* cur = stack.back();
        stack.pop_back();
        if (cur->left)
            stack.push_back(cur->left);
        if (cur->right)
            stack.push_back(cur->right);
        delete cur;
    }
}

TreeNode* clone_tree(const TreeNode* root) {
    if (!root)
        return nullptr;
    auto* copy = new TreeNode(root->val);
    copy->left = clone_tree(root->left);
    copy->right = clone_tree(root->right);
    return copy;
}

} // namespace nebula
