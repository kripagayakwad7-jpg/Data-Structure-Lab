#include <iostream>
using namespace std;

// Node structure for BST
struct Node {
    int key;
    Node* left;
    Node* right;
    Node(int k) : key(k), left(nullptr), right(nullptr) {} // constructor
};

// Insert a key into BST and return new root
Node* insertNode(Node* root, int key) {
    if (root == nullptr) {
        return new Node(key);               // create and return new node
    }
    if (key < root->key) {
        root->left = insertNode(root->left, key);
    } else if (key > root->key) {
        root->right = insertNode(root->right, key);
    } // if equal keys, do nothing (no duplicates)
    return root;
}

// Search key in BST - returns true if found
bool searchNode(Node* root, int key) {
    if (root == nullptr) return false;
    if (root->key == key) return true;
    if (key < root->key) return searchNode(root->left, key);
    return searchNode(root->right, key);
}

// Find minimum node in a BST (leftmost node)
Node* findMin(Node* root) {
    while (root && root->left) root = root->left;
    return root;
}

// Delete a key from BST and return new root
Node* deleteNode(Node* root, int key) {
    if (root == nullptr) return nullptr;
    if (key < root->key) {
        root->left = deleteNode(root->left, key);
    } else if (key > root->key) {
        root->right = deleteNode(root->right, key);
    } else {
        // node found
        if (root->left == nullptr) {
            Node* temp = root->right;
            delete root;
            return temp;
        } else if (root->right == nullptr) {
            Node* temp = root->left;
            delete root;
            return temp;
        } else {
            // two children: replace with inorder successor (min in right subtree)
            Node* succ = findMin(root->right);
            root->key = succ->key;
            root->right = deleteNode(root->right, succ->key);
        }
    }
    return root;
}

// Traversals
void inorder(Node* root) {
    if (!root) return;
    inorder(root->left);
    cout << root->key << " ";
    inorder(root->right);
}

void preorder(Node* root) {
    if (!root) return;
    cout << root->key << " ";
    preorder(root->left);
    preorder(root->right);
}

void postorder(Node* root) {
    if (!root) return;
    postorder(root->left);
    postorder(root->right);
    cout << root->key << " ";
}

// Driver / menu
int main() {
    Node* root = nullptr;
    int choice, value;

    while (true) {
        cout << "\n--- BST Operations ---\n";
        cout << "1. Insert\n2. Search\n3. Delete\n4. Inorder\n5. Preorder\n6. Postorder\n7. Exit\n";
        cout << "Enter your choice: ";
        if (!(cin >> choice)) break;

        switch (choice) {
            case 1:
                cout << "Enter value to insert: ";
                cin >> value;
                root = insertNode(root, value);
                cout << value << " inserted.\n";
                break;
            case 2:
                cout << "Enter value to search: ";
                cin >> value;
                cout << (searchNode(root, value) ? "Found.\n" : "Not found.\n");
                break;
            case 3:
                cout << "Enter value to delete: ";
                cin >> value;
                root = deleteNode(root, value);
                cout << value << " deleted if it existed.\n";
                break;
            case 4:
                cout << "Inorder: ";
                inorder(root);
                cout << "\n";
                break;
            case 5:
                cout << "Preorder: ";
                preorder(root);
                cout << "\n";
                break;
            case 6:
                cout << "Postorder: ";
                postorder(root);
                cout << "\n";
                break;
            case 7:
                cout << "Exiting.\n";
                return 0;
            default:
                cout << "Invalid choice.\n";
        }
    }
    return 0;
}