
#include "BST.h"

BinSearchTree::~BinSearchTree() {
    destroy(root_);
}

void BinSearchTree::insert(const std::string &word) {
    root_ = insertHelper(root_, word);

}

void BinSearchTree::bulkInsert(const std::vector<std::string> &words) {
    std::size_t i = 0;
    while (i < words.size()) {
        const std::string& w = words[i];
        root_ = insertHelper(root_, w);
        ++i;
    }
}

bool BinSearchTree::contains(std::string_view word) const noexcept {
    return findNode(root_, word) != nullptr;
}

std::optional<int> BinSearchTree::countOf(std::string_view word) const noexcept {
    const TreeNode* current = root_;

    while (current != nullptr) {
        if (word < current->word)
        {
            current = current->left;
        }
        else if (word > current->word)
        {
            current = current->right;
        }
        else
        {
            //iffy on this
            return std::optional<int>(static_cast<int>(current->freq));
        }
    }
    return std::optional<int>();
}

void BinSearchTree::inorderCollect(std::vector<std::pair<std::string, int>> &out) const {
    out.clear();
    inorderHelper(root_, out);

}

std::size_t BinSearchTree::size() const noexcept {
    return sizeHelper(root_);
}

unsigned BinSearchTree::height() const noexcept {
    return heightHelper(root_);
}

void BinSearchTree::destroy(TreeNode *node) noexcept {
    if (!node) {
        return;
    }
    destroy(node->left);
    destroy(node->right);
    delete node;

}

TreeNode *BinSearchTree::insertHelper(TreeNode *node, const std::string &word) {
    if (node == nullptr) {
        return new TreeNode(word);
    }
    if (word < node->word) {
        node->left = insertHelper(node->left, word);
    } else if (word > node->word) {
        node->right = insertHelper(node->right, word);
    } else {
        ++node->freq;
    }
    return node;
}

const TreeNode *BinSearchTree::findNode(const TreeNode *node, std::string_view word) noexcept {
    while (node != nullptr) {
        if (word < node->word) {
            node = node->left;
        } else if (word > node->word) {
            node = node->right;
        } else {
            return node; // this is the found return
        }
    }
    return nullptr;
}

void BinSearchTree::inorderHelper(const TreeNode *node, std::vector<std::pair<std::string, int>> &out) {
    if (node == nullptr){
        return;
    }
    inorderHelper(node->left, out);
    out.push_back(std::pair<std::string, int>(node->word, static_cast<int>(node->freq)));
    inorderHelper(node->right, out);

}

std::size_t BinSearchTree::sizeHelper(const TreeNode *node) noexcept {
    if (node == nullptr) {
        return 0;
    }
    return  1 + sizeHelper(node->left) + sizeHelper(node->right);
}

unsigned BinSearchTree::heightHelper(const TreeNode *node) noexcept {
    if (node == nullptr) {
        return 0;
    }
    // had to be unsigned to match
    unsigned leftHeight = heightHelper(node->left);
    unsigned  rightHeight = heightHelper(node->right);

    if(leftHeight > rightHeight) {
        return leftHeight + 1;
    } else {
        return rightHeight + 1;
    }
}
