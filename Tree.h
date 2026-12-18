#ifndef TREE_H
#define TREE_H

#include "Facility.h"
//Concepts:Binary Search Tree, Nodes, Recursion (insert, search,inorder/preorder/postorder traversal, delete, height)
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

    TreeNode* searchHelper(TreeNode* node, const string& key) const { //this function will not change anything inside the tree object
        if (node == NULL) return NULL;
        string cur = toLower(node->data.name);
        if (key == cur) return node;
        if (key < cur) return searchHelper(node->left, key);
        return searchHelper(node->right, key);
    }

    void inorderHelper(TreeNode* node) const {       // Left, Root, Right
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
    int heightHelper(TreeNode* node) const {
        if (node == NULL) return 0;
        int l = heightHelper(node->left);
        int r = heightHelper(node->right);
        return 1 + (l > r ? l : r);
    }

    TreeNode* findMin(TreeNode* node) const {
        while (node->left != NULL) node = node->left;
        return node;
    }

    TreeNode* deleteHelper(TreeNode* node, const string& key, bool& deleted) {
        if (node == NULL) return NULL;
        string cur = toLower(node->data.name);
        if (key < cur) node->left = deleteHelper(node->left, key, deleted);
        else if (key > cur) node->right = deleteHelper(node->right, key, deleted);
        else {
            deleted = true;
            if (node->left == NULL) { TreeNode* r = node->right; delete node; return r; }
            if (node->right == NULL) { TreeNode* l = node->left; delete node; return l; }
            // two children: copy the smallest node of the right side, then delete that one
            TreeNode* m = findMin(node->right);
            node->data = m->data;
            bool dummy = false;
            node->right = deleteHelper(node->right, toLower(m->data.name), dummy);
        }
        return node;
    }

    void destroy(TreeNode* node) {
        if (node == NULL) return;
        destroy(node->left);
        destroy(node->right);
        delete node;
    }

public:
    FacilityBST() { root = NULL; count = 0; }
    ~FacilityBST() { destroy(root); }

    void insert(const Facility& f) { root = insertHelper(root, f); }

    Facility* search(const string& name) {
        TreeNode* n = searchHelper(root, toLower(name));
        return (n == NULL) ? NULL : &(n->data);
    }

    bool remove(const string& name) {
        bool deleted = false;
        root = deleteHelper(root, toLower(name), deleted);
        if (deleted) count--;
        return deleted;
    }

    void inorder() const   { Facility::printHeader(false); inorderHelper(root); }
    void preorder() const  { Facility::printHeader(false); preorderHelper(root); }
    void postorder() const { Facility::printHeader(false); postorderHelper(root); }
    int height() const { return heightHelper(root); }
    int getCount() const { return count; }

    void clear() { destroy(root); root = NULL; count = 0; }
};

#endif