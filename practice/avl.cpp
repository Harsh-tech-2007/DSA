// #include <bits/stdc++.h>
#include <iostream>
using namespace std;

// AVL tree node
class Node {
public:
    int key;
    Node* left;
    Node* right;
    int height;

    Node(int x) {
        key = x;
        left = nullptr;
        right = nullptr;
        height = 1;
    }
};

// Get the height of a node
int height(Node* node) {
    if (node == nullptr)
        return 0;

    return node->height;
}

// Get the balance factor of a node
int getBalance(Node* node) {
    if (node == nullptr)
        return 0;

    return height(node->left) - height(node->right);
}

// Perform a right rotation
Node* rightRotate(Node* y) {
    Node* x = y->left;
    Node* temp = x->right;

    x->right = y;
    y->left = temp;

    // Update heights
    y->height = 1 + max(height(y->left), height(y->right));
    x->height = 1 + max(height(x->left), height(x->right));

    return x;
}

// Perform a left rotation
Node* leftRotate(Node* x) {
    Node* y = x->right;
    Node* temp = y->left;

    y->left = x;
    x->right = temp;

    // Update heights
    x->height = 1 + max(height(x->left), height(x->right));
    y->height = 1 + max(height(y->left), height(y->right));

    return y;
}

// Insert a key into the AVL tree
Node* insertToAVL(Node* node, int key) {
    
    // Insert the key as in a normal BST
    if (node == nullptr)
        return new Node(key);

    if (key < node->key)
        node->left = insertToAVL(node->left, key);
    else if (key > node->key)
        node->right = insertToAVL(node->right, key);
    else
        return node;

    // Update the height
    node->height = 1 + max(height(node->left), height(node->right));

    // Get the balance factor
    int balance = getBalance(node);

    // Left-Left case
    if (balance > 1 && key < node->left->key)
        return rightRotate(node);

    // Right-Right case
    if (balance < -1 && key > node->right->key)
        return leftRotate(node);

    // Left-Right case
    if (balance > 1 && key > node->left->key) {
        node->left = leftRotate(node->left);
        return rightRotate(node);
    }

    // Right-Left case
    if (balance < -1 && key < node->right->key) {
        node->right = rightRotate(node->right);
        return leftRotate(node);
    }

    return node;
}

// Print preorder traversal
void preOrder(Node* root) {
    if (root == nullptr)
        return;

    cout << root->key << " ";
    preOrder(root->left);
    preOrder(root->right);
}

int main() {
    Node* root = nullptr;

    root = insertToAVL(root, 10);
    root = insertToAVL(root, 20);
    root = insertToAVL(root, 30);
    root = insertToAVL(root, 40);
    root = insertToAVL(root, 50);
    root = insertToAVL(root, 25);

    // Print the preorder traversal
    preOrder(root);

    return 0;
}