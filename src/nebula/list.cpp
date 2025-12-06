#include "nebula/list.h"

#include <stdexcept>

namespace nebula {

List::List(const std::vector<int>& values) { for (int v : values) push_back(v); }

List::List(std::initializer_list<int> values) { for (int v : values) push_back(v); }

List::List(ListNode* head) : head_(head) {
    tail_ = head_;
    size_ = 0;
    while (tail_) {
        ++size_;
        if (!tail_->next)
            break;
        tail_ = tail_->next;
    }
}

List::List(List&& other) noexcept { *this = std::move(other); }

List& List::operator=(List&& other) noexcept {
    if (this == &other)
        return *this;
    clear();
    head_ = other.head_;
    tail_ = other.tail_;
    size_ = other.size_;
    other.head_ = nullptr;
    other.tail_ = nullptr;
    other.size_ = 0;
    return *this;
}

List::~List() { clear(); }

void List::push_front(int value) {
    auto* node = new ListNode(value, head_);
    head_ = node;
    if (!tail_)
        tail_ = head_;
    ++size_;
}

void List::push_back(int value) { append_node(new ListNode(value)); }

std::vector<int> List::values() const {
    std::vector<int> out;
    out.reserve(size_);
    for (auto* cur = head_; cur; cur = cur->next)
        out.push_back(cur->val);
    return out;
}

ListNode* List::release() {
    auto* raw = head_;
    head_ = nullptr;
    tail_ = nullptr;
    size_ = 0;
    return raw;
}

void List::clear() {
    auto* cur = head_;
    while (cur) {
        auto* nxt = cur->next;
        delete cur;
        cur = nxt;
    }
    head_ = nullptr;
    tail_ = nullptr;
    size_ = 0;
}

void List::append_node(ListNode* node) {
    if (!node)
        throw std::invalid_argument("node must not be null");
    node->next = nullptr;
    if (!head_) {
        head_ = node;
        tail_ = node;
    } else {
        tail_->next = node;
        tail_ = node;
    }
    ++size_;
}

List make_list(const std::vector<int>& values) { return List(values); }

ListNode* clone_list(const ListNode* head) {
    if (!head)
        return nullptr;
    auto* new_head = new ListNode(head->val);
    auto* tail = new_head;
    const ListNode* cur = head->next;
    while (cur) {
        tail->next = new ListNode(cur->val);
        tail = tail->next;
        cur = cur->next;
    }
    return new_head;
}

} // namespace nebula
