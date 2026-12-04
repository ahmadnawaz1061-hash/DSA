// Muhammad Ahmad Nawaz
// CMS ID: 544090
// BSCS-15D
#include <iostream>
using namespace std;
long long comparisons = 0, shifts = 0;
void printArray(const int arr[], int n) {
    if (n == 0) { cout << "(empty)"; return; }
    for (int i = 0; i < n; i++) cout << arr[i] << " ";
}
void insertionSort(int arr[], int n) {
    for (int i = 1; i < n; i++) {
        int key = arr[i];
        int j = i - 1;
        // j >= 0 is checked BEFORE accessing arr[j]
        while (j >= 0) {
            comparisons++; // value comparison arr[j] vs key
            if (arr[j] > key) { 
                arr[j + 1] = arr[j]; // shift right
                shifts++;
                j--;
            } else {
                break; // failed comparison stops the loop
            }
        }
        arr[j + 1] = key; // place key
        cout << "  Key " << key << " inserted: "; printArray(arr, n); cout << endl;
    }
}
void runTest(const char* name, const int src[], int n) {
    cout << "\n=== " << name << " ===" << endl;
    int a[10];
    for (int i = 0; i < n; i++) a[i] = src[i];
    cout << "Input: "; printArray(a, n); cout << endl;
    comparisons = shifts = 0;
    insertionSort(a, n);
    cout << "  Result: "; printArray(a, n);
    cout << "| comparisons = " << comparisons << ", shifts = " << shifts << endl;
}
int main() {
    int mixed[]   = {6, 2, 4, 5, 1};
    int sorted[]  = {1, 2, 4, 5, 6};
    int rev[]     = {6, 5, 4, 2, 1};
    int nearly[]  = {1, 2, 4, 3, 5};
    int repneg[]  = {4, -1, 4, 2, -1};
    int single[]  = {7};
    int emptyArr[1] = {0};

    runTest("Mixed {6, 2, 4, 5, 1}", mixed, 5);
    runTest("Already sorted {1, 2, 4, 5, 6}", sorted, 5);
    runTest("Reverse sorted {6, 5, 4, 2, 1}", rev, 5);
    runTest("Nearly sorted {1, 2, 4, 3, 5}", nearly, 5);
    runTest("Repeated and negative {4, -1, 4, 2, -1}", repneg, 5);
    runTest("Single element {7}", single, 1);
    runTest("Empty (n = 0)", emptyArr, 0);
    return 0;
}
