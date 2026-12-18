#include <iostream>
#include <algorithm>
using namespace std;

struct Node {
    int key;
    Node *left, *right;
    int height;

    explicit Node(int value)
        : key(value), left(nullptr), right(nullptr), height(1) {}
};

int height(Node* node) {
    return node ? node->height : 0;
}

int balanceFactor(Node* node) {
    return node ? height(node->left) - height(node->right) : 0;
}

void updateHeight(Node* node) {
    if (node)
        node->height = 1 + max(height(node->left), height(node->right));
}

Node* rotateRight(Node* y) {
    Node* x = y->left;
    Node* subtree = x->right;

    x->right = y;
    y->left = subtree;

    updateHeight(y);
    updateHeight(x);
    return x;
}

Node* rotateLeft(Node* x) {
    Node* y = x->right;
    Node* subtree = y->left;

    y->left = x;
    x->right = subtree;

    updateHeight(x);
    updateHeight(y);
    return y;
}

Node* insert(Node* root, int key) {
    // 1. Ordinary Binary Search Tree insertion.
    if (!root)
        return new Node(key);

    if (key < root->key)
        root->left = insert(root->left, key);
    else if (key > root->key)
        root->right = insert(root->right, key);
    else
        return root; // Ignore duplicate keys.

    // 2. Update height and calculate balance.
    updateHeight(root);
    int balance = balanceFactor(root);

    // 3. LL case: left subtree is too tall; key inserted left-left.
    if (balance > 1 && key < root->left->key)
        return rotateRight(root);

    // 4. RR case: right subtree is too tall; key inserted right-right.
    if (balance < -1 && key > root->right->key)
        return rotateLeft(root);

    // 5. LR case: key inserted left-right.
    if (balance > 1 && key > root->left->key) {
        root->left = rotateLeft(root->left);
        return rotateRight(root);
    }

    // 6. RL case: key inserted right-left.
    if (balance < -1 && key < root->right->key) {
        root->right = rotateRight(root->right);
        return rotateLeft(root);
    }

    return root; // Already balanced.
}

void inorder(Node* root) {
    if (!root) return;
    inorder(root->left);
    cout << root->key << " ";
    inorder(root->right);
}

void destroyTree(Node* root) {
    if (!root) return;
    destroyTree(root->left);
    destroyTree(root->right);
    delete root;
}

int main() {
    Node* root = nullptr;
    int n, value;

    cout << "How many values do you want to insert? ";
    if (!(cin >> n) || n < 0) {
        cerr << "Invalid number of values.\\n";
        return 1;
    }

    for (int i = 0; i < n; ++i) {
        cout << "Enter value " << i + 1 << ": ";
        if (!(cin >> value)) {
            cerr << "Invalid input.\\n";
            destroyTree(root);
            return 1;
        }
        root = insert(root, value);
    }

    cout << "Inorder traversal of the AVL tree: ";
    inorder(root);
    cout << "\\n";

    destroyTree(root);
    return 0;
}
