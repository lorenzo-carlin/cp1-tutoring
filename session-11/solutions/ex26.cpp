#include <iostream>
using namespace std;

struct TreeNode {
    char value;
    TreeNode* left;
    TreeNode* right;
};

TreeNode* makeNode(char value) {
    TreeNode* node = new TreeNode;
    node->value = value;
    node->left = nullptr;
    node->right = nullptr;
    return node;
}

TreeNode* buildSampleTree() {
    TreeNode* a = makeNode('A');
    TreeNode* b = makeNode('B');
    TreeNode* c = makeNode('C');
    TreeNode* d = makeNode('D');
    TreeNode* e = makeNode('E');
    TreeNode* f = makeNode('F');
    TreeNode* g = makeNode('G');

    a->left = b;
    a->right = c;

    b->left = d;
    b->right = e;

    c->right = f;

    e->left = g;

    return a;
}

void printPreOrder(const TreeNode* root) {
    if(root == nullptr) {
        return;
    }

    cout << root->value << " ";
    printPreOrder(root->left);
    printPreOrder(root->right);
}

void printInOrder(const TreeNode* root) {
    if(root == nullptr) {
        return;
    }

    printInOrder(root->left);
    cout << root->value << " ";
    printInOrder(root->right);
}

void printPostOrder(const TreeNode* root) {
    if(root == nullptr) {
        return;
    }

    printPostOrder(root->left);
    printPostOrder(root->right);
    cout << root->value << " ";
}

int main() {
    TreeNode* root = buildSampleTree();

    cout << "Pre-order:  ";
    printPreOrder(root);
    cout << endl;

    cout << "In-order:   ";
    printInOrder(root);
    cout << endl;

    cout << "Post-order: ";
    printPostOrder(root);
    cout << endl;

    return 0;
}
