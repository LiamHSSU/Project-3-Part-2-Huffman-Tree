
#include "PriorityQueue.h"
#include "cassert"

PriorityQueue::PriorityQueue(std::vector<TreeNode *> nodes) {
    std::size_t i =0;
    while (i < nodes.size()) {
        insert(nodes.at(i));
        i++;
    }
}

std::size_t PriorityQueue::size() const noexcept {
    return items_.size();
}

bool PriorityQueue::empty() const noexcept {
    return items_.empty();
}

TreeNode *PriorityQueue::findMin() const noexcept {
    if (items_.empty()) {
        return nullptr;
    }
    return items_.back();
}

TreeNode *PriorityQueue::extractMin() noexcept {
    if (items_.empty()){
        return nullptr;
    }
    TreeNode* m = items_.back();
    items_.pop_back();
    return m;
}

void PriorityQueue::deleteMin() noexcept {
    if (!items_.empty()){
        items_.pop_back();
    }
}

void PriorityQueue::insert(TreeNode *node) {
    std::vector<TreeNode *>::iterator it = items_.begin();
    std::vector<TreeNode *>::iterator end = items_.end();

    while (it != end) {
        if (higherPriority(node, *it)) {
            break;
        }
        ++it;
    }
    items_.insert(it, node);
}

// Not used yet
void PriorityQueue::print(std::ostream &os) const {
    os << "[Queue size=" << items_.size() << "; sorted=";
    if (isSorted()) os << "yes"; else os << "no";
    os << "]\n";

    std::size_t i = 0;
    while (i < items_.size()) {
        const TreeNode* n = items_.at(i);
        os << "  (" << n->freq << ", " << n->word << ")\n";
        i++;
    }
}


bool PriorityQueue::higherPriority(const TreeNode *a, const TreeNode *b) noexcept {
    if (a->freq != b->freq) {
        return a->freq > b->freq;
    }
    return a->word < b->word;
}

bool PriorityQueue::isSorted() const {
    // kept getting unsigned comparison errors
    std::size_t compare = 2;
    if (items_.size() < compare) {
        return true;
    }
    std::size_t  i = 1;
    while ( i <items_.size()) {
        if(!higherPriority(items_.at(i - 1), items_.at(i))) {
            return false;
        }
        i++;
    }
    return true;
}
