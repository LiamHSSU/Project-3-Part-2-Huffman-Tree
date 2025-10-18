
#ifndef IMPLEMENTATION_TREENODE_H
#define IMPLEMENTATION_TREENODE_H
#include <string>
#include <cstddef>

struct TreeNode
{
    std::string word;
    std::size_t freq;
    TreeNode* left;
    TreeNode* right;


    // destroy would not work with this, had to look it up
    explicit TreeNode(const std::string& w)
    {
        word  = w;
        freq  = 1;
        left  = nullptr;
        right = nullptr;
    }


    TreeNode(const std::string & w, std::size_t f) {
        word  = w;
        freq  = 1;
        left  = nullptr;
        right = nullptr;
    }
};
#endif //IMPLEMENTATION_TREENODE_H
