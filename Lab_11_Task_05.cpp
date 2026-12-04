// Muhammad Ahmad Nawaz
// CMS ID: 544090
// BSCS-15D
#include <iostream>
using namespace std;
long long comparisons = 0, swaps = 0;
void printArray(int arr[], int n) {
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
        if (minIdx != i) {                                  // swap only if needed
            int t = arr[i]; arr[i] = arr[minIdx]; arr[minIdx] = t;
            swaps++;
        }
        cout << "  Pass " << i + 1 << ": "; printArray(arr, n); cout << endl;
    }
}
void bubbleSort(int arr[], int n) {
    for (int pass = 0; pass < n - 1; pass++)
        for (int j = 0; j < n - 1 - pass; j++) {
            comparisons++;
            if (arr[j] > arr[j + 1]) {
                int t = arr[j]; arr[j] = arr[j + 1]; arr[j + 1] = t; swaps++;
            }
        }
}
void bubbleSortOptimized(int arr[], int n) {
    for (int pass = 0; pass < n - 1; pass++) {
        bool swapped = false;
        for (int j = 0; j < n - 1 - pass; j++) {
            comparisons++;
            if (arr[j] > arr[j + 1]) {
                int t = arr[j]; arr[j] = arr[j + 1]; arr[j + 1] = t; swaps++;
                swapped = true;
            }
        }
        if (!swapped) break;
    }
}
void copyArr(const int src[], int dst[], int n){
    for(int i = 0; i < n; i++){
        dst[i] = src[i];
    }
}
void compare(const char* name, const int src[], int n) {
    cout << "\n=== " << name << " ===" << endl;
    int a[20];

    copyArr(src, a, n);
    cout << "Selection sort passes:" << endl;
    comparisons = swaps = 0;
    selectionSort(a, n);
    long long sc = comparisons, ss = swaps;
    cout << "  Result: "; printArray(a, n); cout << endl;

    copyArr(src, a, n); comparisons = swaps = 0; bubbleSort(a, n);
    long long bc = comparisons, bs = swaps;

    copyArr(src, a, n); comparisons = swaps = 0; bubbleSortOptimized(a, n);
    long long oc = comparisons, os = swaps;

    cout << "  Bubble:           comparisons = " << bc << ", swaps = " << bs << endl;
    cout << "  Bubble optimized: comparisons = " << oc << ", swaps = " << os << endl;
    cout << "  Selection:        comparisons = " << sc << ", swaps = " << ss << endl;
}
int main() {
    int t1[] = {5, 1, 4, 2, 8};
    int t2[] = {1, 2, 4, 5, 8};
    int t3[] = {8, 5, 4, 2, 1};
    int t4[] = {3, 1, 3, 2, 1, 3};
    int t5[] = {7};

    compare("{5, 1, 4, 2, 8}", t1, 5);
    compare("{1, 2, 4, 5, 8} (sorted)", t2, 5);
    compare("{8, 5, 4, 2, 1} (reverse)", t3, 5);
    compare("Repeated values {3, 1, 3, 2, 1, 3}", t4, 6);
    compare("n = 1", t5, 1);
    compare("n = 0", t5, 0);
    return 0;
}
