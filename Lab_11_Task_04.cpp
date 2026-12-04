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
void bubbleSort(int arr[], int n) {
    for (int pass = 0; pass < n - 1; pass++) {            // n-1 passes
        for (int j = 0; j < n - 1 - pass; j++) {          // shrinking portion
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
        if (!swapped) break;       // no swaps -> already sorted
    }
}
void runBoth(const char* name, const int src[], int n) {
    cout << "\n=== " << name << " ===" << endl;
    int a[20], b[20];                                      // fresh copies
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
    int t1[] = {5, 1, 4, 2, 8};
    int t2[] = {1, 2, 4, 5, 8};
    int t3[] = {8, 5, 4, 2, 1};
    int t4[] = {3, 1, 3, 2, 1, 3};
    int t5[] = {7};

    runBoth("{5, 1, 4, 2, 8}", t1, 5);
    runBoth("{1, 2, 4, 5, 8} (already sorted)", t2, 5);
    runBoth("{8, 5, 4, 2, 1} (reverse sorted)", t3, 5);
    runBoth("Repeated values {3, 1, 3, 2, 1, 3}", t4, 6);
    runBoth("n = 1", t5, 1);
    runBoth("n = 0", t5, 0);

    return 0;
}
