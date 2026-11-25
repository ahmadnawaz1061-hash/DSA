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
int maxVal(int a, int b) {
    return (a > b) ? a : b;
}
int getHeight(Node* n) {
    if (n == nullptr) return 0;
    return n->height;
}
int getBalance(Node* n) {
    if (n == nullptr) return 0;
    return getHeight(n->left) - getHeight(n->right);
}
Node* createNode(int value) {
    Node* newNode = new Node;
    newNode->data = value;
    newNode->left = nullptr;
    newNode->right = nullptr;
    newNode->height = 1; // Leaf height = 1
    return newNode;
}
Node* rightRotate(Node* root) {
    Node* newRoot = root->left;
    Node* T2 = newRoot->right;
    //rotation
    newRoot->right = root;
    root->left = T2;
    // Update old root height BEFORE new root height
    root->height = 1 + maxVal(getHeight(root->left), getHeight(root->right));
    newRoot->height = 1 + maxVal(getHeight(newRoot->left), getHeight(newRoot->right));
    return newRoot;
}
Node* leftRotate(Node* root) {
    Node* newRoot = root->right;
    Node* T2 = newRoot->left;
    //rotation
    newRoot->left = root;
    root->right = T2;
    // Update old root height BEFORE new root height
    root->height = 1 + maxVal(getHeight(root->left), getHeight(root->right));
    newRoot->height = 1 + maxVal(getHeight(newRoot->left), getHeight(newRoot->right));
    return newRoot;
}
Node* insertAVL(Node* root, int value) {
    //standard BST insertion
    if (root == nullptr) {
        return createNode(value);
    }
    if (value < root->data) {
        root->left = insertAVL(root->left, value);
    } else if (value > root->data) {
        root->right = insertAVL(root->right, value);
    } else {
        return root; // Ignore duplicate insertions
    }
    //Update height of this ancestor node
    root->height = 1 + maxVal(getHeight(root->left), getHeight(root->right));
    //Get balance factor to check if unbalanced
    int bf = getBalance(root);
    //Left-Left (LL)
    if (bf > 1 && value < root->left->data) {
        return rightRotate(root);
    }
    //Right-Right (RR)
    if (bf < -1 && value > root->right->data) {
        return leftRotate(root);
    }
    //Left-Right (LR)
    if (bf > 1 && value > root->left->data) {
        root->left = leftRotate(root->left);
        return rightRotate(root);
    }
    //Right-Left (RL)
    if (bf < -1 && value < root->right->data) {
        root->right = rightRotate(root->right);
        return leftRotate(root);
    }
    return root;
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
// Verify every node has balance factor in {-1, 0, 1}
bool verifyBalanced(Node* root) {
    if (root == nullptr) return true;
    int bf = getBalance(root);
    if (bf < -1 || bf > 1) return false;
    return verifyBalanced(root->left) && verifyBalanced(root->right);
}
void destroyTree(Node* root) {
    if (root == nullptr) return;
    destroyTree(root->left);
    destroyTree(root->right);
    delete root;
}
void testSequence(const char* label, int arr[], int size) {
    Node* root = nullptr;
    for (int i = 0; i < size; i++) {
        root = insertAVL(root, arr[i]);
    }
    cout << "Sequence " << label << ":\n";
    cout << "  Preorder: "; preorder(root); cout << "\n";
    cout << "  Inorder : "; inorder(root); cout << "\n";
    cout << "  Balanced: " << (verifyBalanced(root) ? "Yes (All BFs in [-1, 1])" : "No") << "\n\n";
    destroyTree(root);
}
int main() {
    int seqA[] = {30, 20, 10}; // LL 
    int seqB[] = {10, 20, 30}; // RR 
    int seqC[] = {30, 10, 20}; // LR 
    int seqD[] = {10, 30, 20}; // RL 
    testSequence("(a) 30, 20, 10 [LL -> Right Rotate]", seqA, 3);
    testSequence("(b) 10, 20, 30 [RR -> Left Rotate]", seqB, 3);
    testSequence("(c) 30, 10, 20 [LR -> Left then Right]", seqC, 3);
    testSequence("(d) 10, 30, 20 [RL -> Right then Left]", seqD, 3);
    return 0;
}