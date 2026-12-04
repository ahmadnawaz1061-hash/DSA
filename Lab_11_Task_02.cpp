// Muhammad Ahmad Nawaz
// CMS ID: 544090
// BSCS-15D
#include <iostream>
using namespace std;
void swapInt(int& a, int& b) { int t = a; a = b; b = t; }
void maxHeapify(int arr[], int n, int i) {
    while (true) {
        int largest = i;
        int l = 2 * i + 1, r = 2 * i + 2;
        if (l < n && arr[l] > arr[largest]) largest = l;
        if (r < n && arr[r] > arr[largest]) largest = r;
        if (largest == i) return;
        swapInt(arr[i], arr[largest]);
        i = largest;
    }
}
void buildMaxHeap(int arr[], int n) {
    for (int i = n / 2 - 1; i >= 0; i--) maxHeapify(arr, n, i);
}
// Prints heap
void printWithBoundary(int arr[], int n, int heapSize) {
    for (int i = 0; i < n; i++) {
        if (i == heapSize) cout << "| ";
        cout << arr[i] << " ";
    }
    if (heapSize == n) cout << "|";
    cout << endl;
}
// true prints the array after each exchange and repair
void heapSortImpl(int arr[], int n, bool trace) {
    buildMaxHeap(arr, n);                  // built ONCE
    if (trace) { cout << "After build:    "; printWithBoundary(arr, n, n); }
    for (int end = n - 1; end > 0; end--) {
        swapInt(arr[0], arr[end]);         // largest goes to its final spot
        maxHeapify(arr, end, 0);           // active heap size is now 'end'
        if (trace) {
            cout << "Heap size " << end << ":    ";
            printWithBoundary(arr, n, end);
        }
    }
}
void heapSort(int arr[], int n) { heapSortImpl(arr, n, false); }
void test(const char* name, int arr[], int n) {
    cout << "\n=== " << name << " ===" << endl;
    cout << "Input:  ";
    if (n == 0) cout << "(empty)";
    for (int i = 0; i < n; i++) cout << arr[i] << " ";
    cout << endl;
    heapSortImpl(arr, n, true);
    cout << "Sorted: ";
    if (n == 0) cout << "(empty)";
    for (int i = 0; i < n; i++) cout << arr[i] << " ";
    cout << endl;
}
int main() {
    int a[] = {35, 12, 43, 8, 51, 27, 19};
    test("Main array", a, 7);

    int sorted[] = {1, 2, 3, 4, 5, 6};
    test("Already sorted", sorted, 6);

    int rev[] = {9, 8, 7, 6, 5, 4};
    test("Reverse sorted", rev, 6);

    int rep[] = {4, 2, 4, 1, 2, 4};
    test("Repeated values", rep, 6);

    int one[] = {7};
    test("n = 1", one, 1);

    int zero[1] = {0};
    test("n = 0", zero, 0);

    return 0;
}
