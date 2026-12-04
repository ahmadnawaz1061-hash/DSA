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
void bubbleSort(int arr[], int n) {
    for (int pass = 0; pass < n - 1; pass++) {          
        for (int j = 0; j < n - 1 - pass; j++) {         // shrinking unsorted part
            comparisons++;
            if (arr[j] > arr[j + 1]) {
                int t = arr[j]; arr[j] = arr[j + 1]; arr[j + 1] = t;
                swaps++;
            }
        }
        cout << "  Pass " << pass + 1 << ": "; printArray(arr, n); cout << endl;
    }
}
void bubbleSortOptimized(int arr[], int n) {
    for (int pass = 0; pass < n - 1; pass++) {
        bool swapped = false;
        for (int j = 0; j < n - 1 - pass; j++) {
            comparisons++;
            if (arr[j] > arr[j + 1]) {
                int t = arr[j]; arr[j] = arr[j + 1]; arr[j + 1] = t;
                swaps++;
                swapped = true;
            }
        }
        cout << "  Pass " << pass + 1 << ": "; printArray(arr, n); cout << endl;
        if (!swapped) break;                           
    }
}
void runTest(const char* name, const int src[], int n) {
    cout << "\n=== " << name << " ===" << endl;
    int a[10], b[10];                                     // fresh copies
    for (int i = 0; i < n; i++) { a[i] = src[i]; b[i] = src[i]; }
    cout << "Input: "; printArray(a, n); cout << endl;

    comparisons = swaps = 0;
    cout << "Normal bubble sort:" << endl;
    bubbleSort(a, n);
    cout << "  Result: "; printArray(a, n);
    cout << "| comparisons = " << comparisons << ", swaps = " << swaps << endl;

    comparisons = swaps = 0;
    cout << "Optimized bubble sort:" << endl;
    bubbleSortOptimized(b, n);
    cout << "  Result: "; printArray(b, n);
    cout << "| comparisons = " << comparisons << ", swaps = " << swaps << endl;
}
int main() {
    int mixed[]   = {6, 2, 4, 5, 1};
    int sorted[]  = {1, 2, 4, 5, 6};
    int rev[]     = {6, 5, 4, 2, 1};
    int repneg[]  = {4, -1, 4, 2, -1};
    int single[]  = {7};
    int emptyArr[1] = {0};   // valid allocated array, n = 0

    runTest("Mixed {6, 2, 4, 5, 1}", mixed, 5);
    runTest("Already sorted {1, 2, 4, 5, 6}", sorted, 5);
    runTest("Reverse sorted {6, 5, 4, 2, 1}", rev, 5);
    runTest("Repeated and negative {4, -1, 4, 2, -1}", repneg, 5);
    runTest("Single element {7}", single, 1);
    runTest("Empty (n = 0)", emptyArr, 0);

    // Why the optimized version stops early:
    // on sorted input the first pass makes no swap, 
    //so swapped stays false and the loop breaks after 1 pass instead of doing all n-1 passes.
    return 0;
}
