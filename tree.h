#ifndef TREE_H
#define TREE_H

#include <iostream>
#include <queue>
using namespace std;

struct TreeNode {
    int data;
    TreeNode* left;
    TreeNode* right;
};

struct CompleteBinaryTree {
    TreeNode* root;
    int size;
};

// Прототипы функций
void initTree(CompleteBinaryTree& tree);
void freeTree(CompleteBinaryTree& tree);
void deleteTreeRecursive(TreeNode* node);
bool isEmptyTree(const CompleteBinaryTree& tree);
void clearTree(CompleteBinaryTree& tree);
void insertToTree(CompleteBinaryTree& tree, int value);
void deleteFromTree(CompleteBinaryTree& tree, int value); 
bool searchInTree(const CompleteBinaryTree& tree, int value);
void printTree(const CompleteBinaryTree& tree);
bool isCompleteTree(const CompleteBinaryTree& tree);
TreeNode* findParentOfLastNode(CompleteBinaryTree& tree);
TreeNode* findLastNodeAndParent(CompleteBinaryTree& tree, TreeNode** parent);

#endif
