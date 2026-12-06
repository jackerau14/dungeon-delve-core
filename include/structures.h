#ifndef DD_BUILD06_STRUCTURES_H
#define DD_BUILD06_STRUCTURES_H

#include "dungeon_delve.h"
#include <cstddef>
#include <functional>
#include <memory>
#include <optional>
#include <stdexcept>
#include <string>
#include <utility>

namespace dd {

// Singly linked, move-only inventory. Every next link owns the following node.
class InventoryList {
    struct Node {
        std::string item;
        std::unique_ptr<Node> next;
        Node(std::string value, std::unique_ptr<Node> tail)
            : item(std::move(value)), next(std::move(tail)) {}
    };
    std::unique_ptr<Node> head_;
    std::size_t size_ = 0;
public:
    InventoryList() = default;
    InventoryList(const InventoryList&) = delete;
    InventoryList& operator=(const InventoryList&) = delete;
    ~InventoryList() { clear(); }
    void clear() noexcept {
        while (head_) {
            auto node = std::move(head_);
            head_ = std::move(node->next);
        }
        size_ = 0;
    }
    void insert(std::string item) {
        head_ = std::make_unique<Node>(std::move(item), std::move(head_));
        ++size_;
    }
    bool remove(const std::string& item) {
        auto* link = &head_;
        while (*link) {
            if ((*link)->item == item) {
                auto removed = std::move(*link);
                *link = std::move(removed->next);
                --size_;
                return true;
            }
            link = &((*link)->next);
        }
        return false;
    }
    bool find(const std::string& item) const noexcept {
        for (auto* node = head_.get(); node; node = node->next.get())
            if (node->item == item) return true;
        return false;
    }
    template<class Visit> void traverse(Visit visit) const {
        for (auto* node = head_.get(); node; node = node->next.get()) visit(node->item);
    }
    std::size_t size() const noexcept { return size_; }
};

// An action remembers its target and the previous combat values. Target must outlive undo.
struct CombatAction {
    Hero* target = nullptr; // non-owning; game owns its hero
    int previous_hp = 0;
    int previous_gold = 0;
    std::string description;
    void undo() const noexcept {
        if (target) { target->hp = previous_hp; target->gold = previous_gold; }
    }
};

class ActionStack {
    struct Node {
        CombatAction action;
        std::unique_ptr<Node> next;
        Node(CombatAction value, std::unique_ptr<Node> tail)
            : action(std::move(value)), next(std::move(tail)) {}
    };
    std::unique_ptr<Node> top_;
    std::size_t size_ = 0;
public:
    ActionStack() = default;
    ActionStack(const ActionStack&) = delete;
    ActionStack& operator=(const ActionStack&) = delete;
    ~ActionStack() { clear(); }
    void clear() noexcept {
        while (top_) {
            auto node = std::move(top_);
            top_ = std::move(node->next);
        }
        size_ = 0;
    }
    void push(CombatAction action) {
        top_ = std::make_unique<Node>(std::move(action), std::move(top_));
        ++size_;
    }
    const CombatAction* peek() const noexcept { return top_ ? &top_->action : nullptr; }
    std::optional<CombatAction> pop() {
        if (!top_) return std::nullopt;
        CombatAction result = top_->action;
        auto node = std::move(top_);
        top_ = std::move(node->next);
        --size_;
        return result;
    }
    bool undo_last() {
        auto action = pop();
        if (!action) return false;
        action->undo();
        return true;
    }
    std::size_t undo_last_n(std::size_t n) {
        std::size_t undone = 0;
        while (undone < n && undo_last()) ++undone;
        return undone;
    }
    std::size_t size() const noexcept { return size_; }
};

struct Turn {
    std::string actor;
    int initiative = 0;
};

// FIFO queue: ownership flows from head through next; tail is an observer.
class TurnQueue {
    struct Node {
        Turn turn;
        std::unique_ptr<Node> next;
        explicit Node(Turn value) : turn(std::move(value)) {}
    };
    std::unique_ptr<Node> head_;
    Node* tail_ = nullptr;
    std::size_t size_ = 0;
public:
    TurnQueue() = default;
    TurnQueue(const TurnQueue&) = delete;
    TurnQueue& operator=(const TurnQueue&) = delete;
    ~TurnQueue() { clear(); }
    void clear() noexcept {
        while (head_) {
            auto node = std::move(head_);
            head_ = std::move(node->next);
        }
        tail_ = nullptr;
        size_ = 0;
    }
    void enqueue(Turn value) {
        auto node = std::make_unique<Node>(std::move(value));
        Node* raw = node.get();
        if (tail_) tail_->next = std::move(node);
        else head_ = std::move(node);
        tail_ = raw;
        ++size_;
    }
    const Turn* front() const noexcept { return head_ ? &head_->turn : nullptr; }
    std::optional<Turn> dequeue() {
        if (!head_) return std::nullopt;
        Turn value = head_->turn;
        auto node = std::move(head_);
        head_ = std::move(node->next);
        if (!head_) tail_ = nullptr;
        --size_;
        return value;
    }
    std::size_t size() const noexcept { return size_; }
};

// Unbalanced BST, deliberately hand-written. Duplicate skill names are rejected.
class SkillTree {
    struct Node {
        std::string name;
        std::unique_ptr<Node> left;
        std::unique_ptr<Node> right;
        Node* parent = nullptr; // observing only: never owns parent
        explicit Node(std::string name_, Node* parent_ = nullptr)
            : name(std::move(name_)), parent(parent_) {}
    };
    std::unique_ptr<Node> root_;
    std::size_t size_ = 0;
public:
    SkillTree() = default;
    SkillTree(const SkillTree&) = delete;
    SkillTree& operator=(const SkillTree&) = delete;
    ~SkillTree() { clear(); }
    void clear() noexcept; // iterative postorder: no deep recursive destruction
    bool insert(std::string name);
    bool find(const std::string& name) const noexcept;
    template<class Visit> void traverse_recursive(Visit visit) const {
        auto walk = [&](const auto& self, const Node* node) -> void {
            if (!node) return;
            self(self, node->left.get());
            visit(node->name);
            self(self, node->right.get());
        };
        walk(walk, root_.get());
    }
    template<class Visit> void traverse_iterative(Visit visit) const {
        // A custom hand-written stack; no std::stack/vector/list in the traversal.
        struct Frame { const Node* node; std::unique_ptr<Frame> next; };
        std::unique_ptr<Frame> stack;
        auto push = [&](const Node* p) {
            stack = std::make_unique<Frame>(Frame{p, std::move(stack)});
        };
        auto pop = [&]() {
            const Node* p = stack->node;
            stack = std::move(stack->next);
            return p;
        };
        const Node* current = root_.get();
        while (current || stack) {
            while (current) { push(current); current = current->left.get(); }
            current = pop();
            visit(current->name);
            current = current->right.get();
        }
    }
    std::size_t size() const noexcept { return size_; }
};
} // namespace dd
#endif
