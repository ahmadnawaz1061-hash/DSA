// Muhammad Ahmad Nawaz
// CMS ID: 544090
// BSCS-15D
#include <iostream>
using namespace std;
void swapInt(int& a, int& b) { int t = a; a = b; b = t; }
// Restores heap property at index i
void maxHeapify(int arr[], int n, int i) {
    while (true) {
        int largest = i;
        int l = 2 * i + 1, r = 2 * i + 2;
        if (l < n && arr[l] > arr[largest]) largest = l;   // check against heap size
        if (r < n && arr[r] > arr[largest]) largest = r;
        if (largest == i) return;
        swapInt(arr[i], arr[largest]);
        i = largest;
    }
}
// from last non-leaf back to the root.
void buildMaxHeap(int arr[], int n) {
    for (int i = n / 2 - 1; i >= 0; i--)
        maxHeapify(arr, n, i);
}
void printArray(const char* label, int arr[], int n) {
    cout << label;
    if (n == 0) cout << "(empty)";
    for (int i = 0; i < n; i++) cout << arr[i] << " ";
    cout << endl;
}
// Prints the complete binary tree sideways 
void printTree(int arr[], int n, int i = 0, int depth = 0) {
    if (i >= n) return;
    printTree(arr, n, 2 * i + 2, depth + 1);
    for (int d = 0; d < depth; d++) cout << "    ";
    cout << arr[i] << endl;
    printTree(arr, n, 2 * i + 1, depth + 1);
}
// Verifies that parent >= children at every non leaf node.
bool verifyMaxHeap(int arr[], int n) {
    bool ok = true;
    for (int i = 0; i <= n / 2 - 1; i++) {
        int l = 2 * i + 1, r = 2 * i + 2;
        if (l < n) {
            bool good = arr[i] >= arr[l];
            cout << "  parent[" << i << "]=" << arr[i] << " >= left[" << l << "]=" << arr[l]
                 << (good ? " OK" : " FAIL") << endl;
            ok = ok && good;
        }
        if (r < n) {
            bool good = arr[i] >= arr[r];
            cout << "  parent[" << i << "]=" << arr[i] << " >= right[" << r << "]=" << arr[r]
                 << (good ? " OK" : " FAIL") << endl;
            ok = ok && good;
        }
    }
    return ok;
}
void runTest(const char* name, int arr[], int n) {
    cout << "\n=== " << name << " ===" << endl;
    printArray("Before: ", arr, n);
    buildMaxHeap(arr, n);
    printArray("After:  ", arr, n);
    bool ok = verifyMaxHeap(arr, n);
    cout << "Heap property " << (ok ? "VALID" : "INVALID") << endl;
}
int main() {
    int a[] = {35, 12, 43, 8, 51, 27, 19};
    int n = 7;

    cout << "Tree BEFORE construction:" << endl;
    printTree(a, n);
    buildMaxHeap(a, n);
    cout << "\nTree AFTER construction:" << endl;
    printTree(a, n);
    printArray("\nFinal heap array: ", a, n);
    cout << "Verifying parent-child property:" << endl;
    bool ok = verifyMaxHeap(a, n);
    cout << "Heap property " << (ok ? "VALID" : "INVALID") << endl;

    int empty[1] = {0};
    runTest("Empty array (n = 0)", empty, 0);

    int single[] = {42};
    runTest("Single element", single, 1);

    int rep[] = {5, 5, 5, 3, 5, 3, 3};
    runTest("Repeated values", rep, 7);

    return 0;
}