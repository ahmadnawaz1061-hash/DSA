// Muhammad Ahmad Nawaz
// CMS ID: 544090
// BSCS-15D
#include <iostream>
using namespace std;
long long comparisons = 0, swaps = 0;
void printArray(const int arr[], int n) {
    if (n == 0) { cout << "(empty)"; return; }
    for (int i = 0; i < n; i++) cout << arr[i] << " ";
}
void selectionSort(int arr[], int n) {
    for (int i = 0; i < n - 1; i++) {
        int minIdx = i;
        for (int j = i + 1; j < n; j++) {
            comparisons++;
            if (arr[j] < arr[minIdx]) minIdx = j;
        }
        if (minIdx != i) { // swap only if different
            int t = arr[i]; arr[i] = arr[minIdx]; arr[minIdx] = t;
            swaps++;
        }
        cout << "  Pass " << i + 1 << ": "; printArray(arr, n); cout << endl;
    }
}
void runTest(const char* name, const int src[], int n) {
    cout << "\n=== " << name << " ===" << endl;
    int a[10];
    for (int i = 0; i < n; i++) a[i] = src[i];
    cout << "Input: "; printArray(a, n); cout << endl;
    comparisons = swaps = 0;
    selectionSort(a, n);
    cout << "  Result: "; printArray(a, n);
    cout << "| comparisons = " << comparisons << ", swaps = " << swaps << endl;
}
int main() {
    int mixed[]   = {6, 2, 4, 5, 1};
    int sorted[]  = {1, 2, 4, 5, 6};
    int rev[]     = {6, 5, 4, 2, 1};
    int repneg[]  = {4, -1, 4, 2, -1};
    int single[]  = {7};
    int emptyArr[1] = {0};

    runTest("Mixed {6, 2, 4, 5, 1}", mixed, 5);
    runTest("Already sorted {1, 2, 4, 5, 6}", sorted, 5);
    runTest("Reverse sorted {6, 5, 4, 2, 1}", rev, 5);
    runTest("Repeated and negative {4, -1, 4, 2, -1}", repneg, 5);
    runTest("Single element {7}", single, 1);
    runTest("Empty (n = 0)", emptyArr, 0);
    return 0;
}
