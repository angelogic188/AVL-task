#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

struct Node {
    int key;
    Node* left;
    Node* right;
    int height;

    Node(int k) : key(k), left(nullptr), right(nullptr), height(1) {}
};

class AVLTree {
private:
    int getHeight(Node* node) {
        return node ? node->height : 0;
    }

    int getBalance(Node* node) {
        return node ? getHeight(node->left) - getHeight(node->right) : 0;
    }

    Node* rightRotate(Node* y) {
        Node* x = y->left;
        Node* T2 = x->right;

        // Perform rotation
        x->right = y;
        y->left = T2;

        // Update heights
        y->height = 1 + max(getHeight(y->left), getHeight(y->right));
        x->height = 1 + max(getHeight(x->left), getHeight(x->right));

        return x;
    }

    Node* leftRotate(Node* x) {
        Node* y = x->right;
        Node* T2 = y->left;

        // Perform rotation
        y->left = x;
        x->right = T2;

        // Update heights
        x->height = 1 + max(getHeight(x->left), getHeight(x->right));
        y->height = 1 + max(getHeight(y->left), getHeight(y->right));

        return y;
    }

public:
    Node* insert(Node* root, int key) {
        // 1. Standard BST insertion
        if (!root) {
            return new Node(key);
        }
        if (key < root->key) {
            root->left = insert(root->left, key);
        } else if (key > root->key) {
            root->right = insert(root->right, key);
        } else {
            return root; // Duplicate keys not allowed
        }

        // 2. Update height of this ancestor node
        root->height = 1 + max(getHeight(root->left), getHeight(root->right));

        // 3. Get balance factor
        int balance = getBalance(root);

        // Case 1: Left-Left (LL)
        if (balance > 1 && key < root->left->key) {
            return rightRotate(root);
        }

        // Case 2: Right-Right (RR)
        if (balance < -1 && key > root->right->key) {
            return leftRotate(root);
        }

        // Case 3: Left-Right (LR)
        if (balance > 1 && key > root->left->key) {
            root->left = leftRotate(root->left);
            return rightRotate(root);
        }

        // Case 4: Right-Left (RL) - Triggered when inserting 44
        if (balance < -1 && key < root->right->key) {
            root->right = rightRotate(root->right);
            return leftRotate(root);
        }

        return root;
    }

    void preOrder(Node* root) {
        if (!root) return;
        cout << root->key << " ";
        preOrder(root->left);
        preOrder(root->right);
    }
};

int main() {
    AVLTree avl;
    Node* root = nullptr;

    // Step 1: Insert initial elements
    vector<int> initialElements = {40, 30, 50, 20, 60, 35, 45, 46, 41, 70};
    for (int elem : initialElements) {
        root = avl.insert(root, elem);
    }

    cout << "Pre-order traversal before inserting 44:\n";
    avl.preOrder(root);
    cout << "\nRoot: " << root->key << "\n\n";

    // Step 2: Insert element 44
    root = avl.insert(root, 44);

    cout << "Pre-order traversal after inserting 44:\n";
    avl.preOrder(root);
    cout << "\nNew Root: " << root->key << "\n";

    return 0;
}