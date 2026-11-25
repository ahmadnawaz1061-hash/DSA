//Muhammad Ahmad Nawaz
//CMS ID: 544090
//BS CS 15D

#include <iostream>
using namespace std;
struct Node {
    int data;
    Node *left, *right;
    int height;
};
Node* createNode(int value) {
    Node* newNode = new Node;
    newNode->data = value;
    newNode->left = nullptr;
    newNode->right = nullptr;
    newNode->height = 1;
    return newNode;
}
//insertion
Node* insertBST(Node* root, int value) {
    if (root == nullptr) {
        return createNode(value);
    }
    if (value < root->data) {
        root->left = insertBST(root->left, value);
    } 
    else if (value > root->data) {
        root->right = insertBST(root->right, value);
    }
    return root; // Duplicates are ignored
}
//find the smallest node in right subtree
Node* findMin(Node* root) {
    Node* curr = root;
    while (curr != nullptr && curr->left != nullptr) {
        curr = curr->left;
    }
    return curr;
}
//recursive BST deletion for all three cases
Node* deleteBST(Node* root, int value) {
    if (root == nullptr) {//empty tree
        return nullptr; 
    }
    if (value < root->data) {
        root->left = deleteBST(root->left, value);
    } 
    else if (value > root->data) {
        root->right = deleteBST(root->right, value);
    } 
    else {
        //Case 1:Leaf node
        if (root->left == nullptr && root->right == nullptr) {
            delete root;
            return nullptr;
        }
        //Case 2:One child (only right child)
        else if (root->left == nullptr) {
            Node* temp = root->right;
            delete root;
            return temp;
        }
        //Case 2:One child (only left child)
        else if (root->right == nullptr) {
            Node* temp = root->left;
            delete root;
            return temp;
        }
        //Case 3:Two children
        else {
            Node* successor = findMin(root->right);
            root->data = successor->data;
            root->right = deleteBST(root->right, successor->data);
        }
    }
    return root;
}
void inorder(Node* root) {
    if (root == nullptr) return;
    inorder(root->left);
    cout << root->data << " ";
    inorder(root->right);
}
void destroyTree(Node* root) {
    if (root == nullptr) return;
    destroyTree(root->left);
    destroyTree(root->right);
    delete root;
}
int main() {
    Node* root = nullptr;
    //builing bst
    int keys[] = {50, 30, 70, 20, 40, 60, 80, 65};
    for (int k : keys) {
        root = insertBST(root, k);
    }
    cout << "Initial Inorder: ";
    inorder(root);
    cout << "\n\n";
    //Deleting 20
    cout << "Deleting 20 (Leaf node)...\n";
    root = deleteBST(root, 20);
    cout << "Inorder after deleting 20: ";
    inorder(root);
    cout << "\n\n";
    //Deleting 60 (One child case: right child 65)
    cout << "Deleting 60 (One child)...\n";
    root = deleteBST(root, 60);
    cout << "Inorder after deleting 60: ";
    inorder(root);
    cout << "\n\n";
    //Deleting 50 (Two children case: successor is 65)
    cout << "Deleting 50 (Two children)...\n";
    root = deleteBST(root, 50);
    cout << "Inorder after deleting 50: ";
    inorder(root);
    cout << "\n\n";
    //Boundary Tests
    cout << "--- Boundary Tests ---\n";
    cout << "Deleting missing key (999)...\n";
    root = deleteBST(root, 999);
    cout << "Inorder (unchanged): ";
    inorder(root);
    cout << "\n";

    destroyTree(root);
    root = nullptr;

    cout << "\nDeleting from an empty tree...\n";
    root = deleteBST(root, 10);
    cout << "Root is nullptr: " << (root == nullptr ? "Yes" : "No") << "\n";

    cout << "\nCreating a 1-node tree (100) and deleting it...\n";
    root = insertBST(root, 100);
    root = deleteBST(root, 100);
    cout << "After deleting only node, root == nullptr: " << (root == nullptr ? "Yes (nullptr)" : "No") << "\n";
    destroyTree(root);
    return 0;
}