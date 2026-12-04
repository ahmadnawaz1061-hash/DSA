// Muhammad Ahmad Nawaz
// CMS ID: 544090
// BSCS-15D
#include <iostream>
#include <stack>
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
void preorder(Node* root) {
    if (root == nullptr) return;
    cout << root->data << " ";
    preorder(root->left);
    preorder(root->right);
}
void inorder(Node* root) {
    if (root == nullptr) return;
    inorder(root->left);
    cout << root->data << " ";
    inorder(root->right);
}
// Stack is LIFO
void preorderIterative(Node* root) {
    if (root == nullptr) return;
    stack<Node*> s;
    s.push(root);
    while (!s.empty()) {
        Node* cur = s.top();
        s.pop();
        cout << cur->data << " ";
        if (cur->right) s.push(cur->right);
        if (cur->left)  s.push(cur->left);
    }
}
// Go as far left as possible
// pop, visit, then move to the right subtree.
void inorderIterative(Node* root) {
    stack<Node*> s;
    Node* cur = root;
    while (cur != nullptr || !s.empty()) {
        while (cur != nullptr) {
            s.push(cur);
            cur = cur->left;
        }
        cur = s.top();
        s.pop();
        cout << cur->data << " ";
        cur = cur->right;
    }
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

    cout << "Preorder  (recursive): "; preorder(root);          cout << endl;
    cout << "Preorder  (iterative): "; preorderIterative(root); cout << endl;
    cout << "Inorder   (recursive): "; inorder(root);           cout << endl;
    cout << "Inorder   (iterative): "; inorderIterative(root);  cout << endl;

    cout << "\nnullptr tree:" << endl;
    cout << "Preorder  (iterative): "; preorderIterative(nullptr); cout << "(empty)" << endl;
    cout << "Inorder   (iterative): "; inorderIterative(nullptr);  cout << "(empty)" << endl;

    freeTree(root);
    return 0;
}
