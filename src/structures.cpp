#include "structures.h"

namespace dd {
bool SkillTree::insert(std::string value) {
    auto* link = &root_;
    Node* parent = nullptr;
    while (*link) {
        parent = link->get();
        if (value == parent->name) return false;
        link = value < parent->name ? &parent->left : &parent->right;
    }
    *link = std::make_unique<Node>(std::move(value), parent);
    ++size_;
    return true;
}

bool SkillTree::find(const std::string& value) const noexcept {
    auto* node = root_.get();
    while (node) {
        if (value == node->name) return true;
        node = value < node->name ? node->left.get() : node->right.get();
    }
    return false;
}

void SkillTree::clear() noexcept {
    // Rotation-like detach: never recursively destroy a subtree of arbitrary depth.
    while (root_) {
        if (root_->left) {
            auto left = std::move(root_->left);
            root_->left = std::move(left->right);
            if (root_->left) root_->left->parent = root_.get();
            left->right = std::move(root_);
            left->right->parent = left.get();
            left->parent = nullptr;
            root_ = std::move(left);
        } else {
            auto old = std::move(root_);
            root_ = std::move(old->right);
            if (root_) root_->parent = nullptr;
        }
    }
    size_ = 0;
}
} // namespace dd
