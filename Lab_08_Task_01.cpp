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
void inorder(Node* root) {
    if (root == nullptr) return;
    inorder(root->left);
    cout << root->data << " ";
    inorder(root->right);
}
void preorder(Node* root) {
    if (root == nullptr) return;
    cout << root->data << " ";
    preorder(root->left);
    preorder(root->right);
}
void postorder(Node* root) {
    if (root == nullptr) return;
    postorder(root->left);
    postorder(root->right);
    cout << root->data << " ";
}
void freeTree(Node* root) {
    if (root == nullptr) return;
    freeTree(root->left);
    freeTree(root->right);
    delete root;
}

int main() {
    // Build tree by linking nodes directly
    Node* root = createNode(40);
    root->left = createNode(20);
    root->right = createNode(60);
    root->left->left = createNode(10);
    root->left->right = createNode(30);
    root->right->left = createNode(50);
    root->right->right = createNode(70);

    cout << "Inorder:   "; inorder(root);   cout << endl; // 10 20 30 40 50 60 70
    cout << "Preorder:  "; preorder(root);  cout << endl; // 40 20 10 30 60 50 70
    cout << "Postorder: "; postorder(root); cout << endl; // 10 30 20 50 70 60 40

    cout << "\n--- nullptr tree ---" << endl;
    cout << "Inorder:   "; inorder(nullptr);   cout << "(empty)" << endl;
    cout << "Preorder:  "; preorder(nullptr);  cout << "(empty)" << endl;
    cout << "Postorder: "; postorder(nullptr); cout << "(empty)" << endl;

    cout << "\n--- single-node tree ---" << endl;
    Node* single = createNode(5);
    cout << "Inorder:   "; inorder(single);   cout << endl;
    cout << "Preorder:  "; preorder(single);  cout << endl;
    cout << "Postorder: "; postorder(single); cout << endl;

    freeTree(root);
    freeTree(single);
    return 0;
}
