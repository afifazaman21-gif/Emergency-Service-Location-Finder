//#ifndef TREE_H
#define TREE_H

#include "Facility.h"

class TreeNode {
public:
    Facility data;
    TreeNode* left;
    TreeNode* right;
    TreeNode(const Facility& f) { data = f; left = NULL; right = NULL; }
};

class FacilityBST {
private:
    TreeNode* root;
    int count;

    // every helper below is RECURSIVE
    TreeNode* insertHelper(TreeNode* node, const Facility& f) {
        if (node == NULL) { count++; return new TreeNode(f); }      // base case
        string a = toLower(f.name), b = toLower(node->data.name);
        if (a < b) node->left = insertHelper(node->left, f);
        else if (a > b) node->right = insertHelper(node->right, f);
        return node;                                                 // equal names ignored
    }

    void inorderHelper(TreeNode* node) const {       // Left, Root, Right  -> A to Z
        if (node == NULL) return;
        inorderHelper(node->left);
        node->data.display(false);
        inorderHelper(node->right);
    }
    void preorderHelper(TreeNode* node) const {      // Root, Left, Right
        if (node == NULL) return;
        node->data.display(false);
        preorderHelper(node->left);
        preorderHelper(node->right);
    }
    void postorderHelper(TreeNode* node) const {     // Left, Right, Root
        if (node == NULL) return;
        postorderHelper(node->left);
        postorderHelper(node->right);
        node->data.display(false);
    }
};