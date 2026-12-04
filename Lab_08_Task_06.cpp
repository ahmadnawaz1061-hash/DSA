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
Node* insertIterative(Node* root, int value) {
    Node* newNode = createNode(value);
    if (root == nullptr) return newNode;          // empty tree

    Node* cur = root;
    Node* parent = nullptr;
    while (cur != nullptr) {
        parent = cur;
        if (value < cur->data)      cur = cur->left;
        else if (value > cur->data) cur = cur->right;
        else {                                    // duplicate ignore
            delete newNode;
            return root;
        }
    }
    if (value < parent->data) parent->left = newNode;
    else                      parent->right = newNode;
    return root;
}
Node* insertRecursive(Node* root, int value) {
    if (root == nullptr) return createNode(value);
    if (value < root->data)      root->left = insertRecursive(root->left, value);
    else if (value > root->data) root->right = insertRecursive(root->right, value);
    return root;
}
// Returns number of nodes compared while searching
int searchCount(Node* root, int key, bool& found) {
    int count = 0;
    Node* cur = root;
    found = false;
    while (cur != nullptr) {
        count++;
        if (key == cur->data) { found = true; break; }
        cur = (key < cur->data) ? cur->left : cur->right;
    }
    return count;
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
void freeTree(Node* root) {
    if (root == nullptr) return;
    freeTree(root->left);
    freeTree(root->right);
    delete root;
}
int main() {
    Node* itRoot = nullptr;
    Node* recRoot = nullptr;
    int values[] = {40, 20, 60, 10, 30, 50, 70, 25, 20};   // 20 is a duplicate
    for (int v : values) {
        itRoot = insertIterative(itRoot, v);
        recRoot = insertRecursive(recRoot, v);
    }

    cout << "Iterative BST  inorder:  "; inorder(itRoot);   cout << endl;
    cout << "Recursive BST  inorder:  "; inorder(recRoot);  cout << endl;
    cout << "Iterative BST  preorder: "; preorder(itRoot);  cout << endl;
    cout << "Recursive BST  preorder: "; preorder(recRoot); cout << endl;

    //skewed tree
    Node* skew = nullptr;
    int sv[] = {10, 20, 30, 40, 50};
    for (int v : sv) skew = insertIterative(skew, v);

    cout << "\nSkewed tree inorder:  "; inorder(skew);  cout << endl;
    cout << "Skewed tree preorder: "; preorder(skew); cout << endl;

    bool found;
    int c = searchCount(skew, 50, found);
    cout << "Search 50 in skewed tree: " << (found ? "Found" : "Not found")
         << ", nodes compared = " << c << endl;

    //Explanation: every key is larger than the previous, so each goes to the right,
    //the tree degenerates into a linked list of height n. Search is O(h) = O(n), 
    //so comparisons grow linearly with n. In a balanced BST, h ~ log2(n), 
    //so comparisons grow only logarithmically
    freeTree(itRoot);
    freeTree(recRoot);
    freeTree(skew);
    return 0;
}
