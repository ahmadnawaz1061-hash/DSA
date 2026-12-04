// Muhammad Ahmad Nawaz
// CMS ID: 544090
// BSCS-15D
#include <iostream>
using namespace std;
struct Node {
    int data;
    Node* left;
    Node* right;
};
Node* createNode(int value) {
    Node* n = new Node;
    n->data = value;
    n->left = nullptr;
    n->right = nullptr;
    return n;
}
Node* searchRecursive(Node* root, int key) {
    if (root == nullptr || root->data == key) return root;
    if (key < root->data) return searchRecursive(root->left, key);
    return searchRecursive(root->right, key);
}
Node* searchIterative(Node* root, int key) {
    Node* cur = root;
    while (cur != nullptr && cur->data != key) {
        if (key < cur->data) cur = cur->left;
        else                 cur = cur->right;
    }
    return cur;
}
void report(Node* root, int key) {
    Node* r = searchRecursive(root, key);
    Node* i = searchIterative(root, key);
    cout << "Search " << key << " -> recursive: " << (r ? "Found" : "Not found")
         << ", iterative: " << (i ? "Found" : "Not found") << endl;
}
void freeTree(Node* root) {
    if (root == nullptr) return;
    freeTree(root->left);
    freeTree(root->right);
    delete root;
}
int main() {
    Node* root = createNode(40);
    root->left = createNode(20);
    root->right = createNode(60);
    root->left->left = createNode(10);
    root->left->right = createNode(30);
    root->right->left = createNode(50);
    root->right->right = createNode(70);

    report(root, 40);
    report(root, 10);
    report(root, 70);
    report(root, 25);
    cout << "Empty tree: ";
    report(nullptr, 40);

    cout << "\nNodes compared for 25: 40, 20, 30 (3 comparisons), then nullptr" << endl;

    freeTree(root);
    return 0;
}
