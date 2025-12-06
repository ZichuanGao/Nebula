#pragma once

#include <cstddef>
#include <initializer_list>
#include <vector>

namespace nebula {

struct ListNode {
    int val{};
    ListNode* next{nullptr};

    ListNode() = default;
    explicit ListNode(int value, ListNode* next_node = nullptr) : val(value), next(next_node) {}
};

// Minimal RAII helper for the classic LeetCode-style singly linked list.
class List {
public:
    List() = default;
    explicit List(const std::vector<int>& values);
    List(std::initializer_list<int> values);
    explicit List(ListNode* head); // Adopts ownership of an existing chain.

    List(const List&) = delete;
    List& operator=(const List&) = delete;

    List(List&& other) noexcept;
    List& operator=(List&& other) noexcept;

    ~List();

    ListNode* head() const { return head_; }
    std::size_t size() const { return size_; }

    void push_front(int value);
    void push_back(int value);
    std::vector<int> values() const;

    ListNode* release();

private:
    ListNode* head_{nullptr};
    ListNode* tail_{nullptr};
    std::size_t size_{0};

    void clear();
    void append_node(ListNode* node);
};

List make_list(const std::vector<int>& values);
ListNode* clone_list(const ListNode* head);

} // namespace nebula
