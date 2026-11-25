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
    return (n == nullptr) ? 0 : n->height;
}
int getBalance(Node* n) {
    return (n == nullptr) ? 0 : getHeight(n->left) - getHeight(n->right);
}
Node* createNode(int value) {
    Node* newNode = new Node;
    newNode->data = value;
    newNode->left = nullptr;
    newNode->right = nullptr;
    newNode->height = 1;
    return newNode;
}
Node* rightRotate(Node* root) {
    Node* newRoot = root->left;
    Node* T2 = newRoot->right;
    newRoot->right = root;
    root->left = T2;
    root->height = 1 + maxVal(getHeight(root->left), getHeight(root->right));
    newRoot->height = 1 + maxVal(getHeight(newRoot->left), getHeight(newRoot->right));
    return newRoot;
}
Node* leftRotate(Node* root) {
    Node* newRoot = root->right;
    Node* T2 = newRoot->left;
    newRoot->left = root;
    root->right = T2;
    root->height = 1 + maxVal(getHeight(root->left), getHeight(root->right));
    newRoot->height = 1 + maxVal(getHeight(newRoot->left), getHeight(newRoot->right));
    return newRoot;
}
Node* insertAVL(Node* root, int value) {
    if (root == nullptr) return createNode(value);
    if (value < root->data) root->left = insertAVL(root->left, value);
    else if (value > root->data) root->right = insertAVL(root->right, value);
    else return root;
    root->height = 1 + maxVal(getHeight(root->left), getHeight(root->right));
    int bf = getBalance(root);
    if (bf > 1 && value < root->left->data) return rightRotate(root);
    if (bf < -1 && value > root->right->data) return leftRotate(root);
    if (bf > 1 && value > root->left->data) {
        root->left = leftRotate(root->left);
        return rightRotate(root);
    }
    if (bf < -1 && value < root->right->data) {
        root->right = rightRotate(root->right);
        return leftRotate(root);
    }
    return root;
}
Node* findMin(Node* root) {
    Node* curr = root;
    while (curr != nullptr && curr->left != nullptr) {
        curr = curr->left;
    }
    return curr;
}
Node* deleteAVL(Node* root, int value) {
    //Perform standard BST deletion
    if (root == nullptr) return nullptr;
    if (value < root->data) {
        root->left = deleteAVL(root->left, value);
    } 
    else if (value > root->data) {
        root->right = deleteAVL(root->right, value);
    } 
    else {
        // Node found: 0 or 1 child
        if (root->left == nullptr || root->right == nullptr) {
            Node* temp = (root->left != nullptr) ? root->left : root->right;
            if (temp == nullptr) {
                delete root;
                return nullptr; // Current subtree became empty
            } else {
                Node* old = root;
                root = temp;
                delete old;
            }
        } 
        else {
            // 2 children: get inorder successor
            Node* successor = findMin(root->right);
            root->data = successor->data;
            root->right = deleteAVL(root->right, successor->data);
        }
    }
    // 2. Update height of current node
    root->height = 1 + maxVal(getHeight(root->left), getHeight(root->right));
    // 3. Calculate balance factor and rebalance using child's balance factor
    int bf = getBalance(root);
    // Left-heavy
    if (bf > 1) {
        if (getBalance(root->left) >= 0) {
            return rightRotate(root); // Single Right Rotation (LL)
        } 
        else {
            root->left = leftRotate(root->left); // Left-Right (LR)
            return rightRotate(root);
        }
    }
    // Right-heavy
    if (bf < -1) {
        if (getBalance(root->right) <= 0) {
            return leftRotate(root); // Single Left Rotation (RR)
        } 
        else {
            root->right = rightRotate(root->right); // Right-Left (RL)
            return leftRotate(root);
        }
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
void printNodeDetails(Node* root) {
    if (root == nullptr) return;
    printNodeDetails(root->left);
    cout << "  Key: " << root->data 
         << " | Height: " << root->height 
         << " | BF: " << getBalance(root) << "\n";
    printNodeDetails(root->right);
}
void showStatus(const char* title, Node* root) {
    cout << "=== " << title << " ===\n";
    if (root == nullptr) {
        cout << "  Tree is empty.\n\n";
        return;
    }
    cout << "Preorder: "; preorder(root); cout << "\n";
    cout << "Inorder : "; inorder(root); cout << "\n";
    cout << "Node Details:\n";
    printNodeDetails(root);
    cout << "\n";
}
void destroyTree(Node* root) {
    if (root == nullptr) return;
    destroyTree(root->left);
    destroyTree(root->right);
    delete root;
}
int main() {
    Node* root = nullptr;
    //inserting
    int keys[] = {30, 20, 40, 10, 25, 50, 5};
    for (int k : keys) {
        root = insertAVL(root, k);
    }
    showStatus("Initial AVL Tree", root);
    //Deleting 50 (Triggers imbalance at 30)
    root = deleteAVL(root, 50);
    showStatus("After deleting 50 (Right Rotate at 30)", root);
    //Deleting 40 (Tree stays balanced)
    root = deleteAVL(root, 40);
    showStatus("After deleting 40 (No rotation needed)", root);
    //Boundary Tests: Missing key, empty tree, 1-node tree
    cout << "--- Boundary Tests ---\n";
    root = deleteAVL(root, 999);
    cout << "Deleted missing key 999 (tree unchanged).\n";
    destroyTree(root);
    root = nullptr;

    root = deleteAVL(root, 10);
    cout << "Deleted from empty tree -> root == nullptr: " << (root == nullptr ? "Yes" : "No") << "\n";

    root = insertAVL(root, 77);
    root = deleteAVL(root, 77);
    cout << "Deleted only node (77) -> root == nullptr: " << (root == nullptr ? "Yes" : "No") << "\n\n";
    //Special Test: Heavy child's balance factor is 0
    Node* zeroTest = nullptr;
    int zeroKeys[] = {20, 10, 30, 5, 15};
    for (int k : zeroKeys) zeroTest = insertAVL(zeroTest, k);
    zeroTest = deleteAVL(zeroTest, 30);
    showStatus("Special Test: Delete 30 (Heavy child 10 had BF = 0 -> Single Right Rotate)", zeroTest);
    destroyTree(zeroTest);
    return 0;
}