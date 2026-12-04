// Muhammad Ahmad Nawaz
// CMS ID: 544090
// BSCS-15D
#include <iostream>
using namespace std;
long long comparisons = 0, swaps = 0, shifts = 0;
bool traceFirstPartition = false;   
void printArray(const int arr[], int n) {
    if (n == 0) { cout << "(empty)"; return; }
    for (int i = 0; i < n; i++) cout << arr[i] << " ";
}
// Prints array with the pivot at index p
void printMarked(const int arr[], int n, int p) {
    for (int i = 0; i < n; i++) {
        if (i == p) cout << "[" << arr[i] << "] ";
        else        cout << arr[i] << " ";
    }
}
void swapInt(int& a, int& b) { int t = a; a = b; b = t; }
int partition(int arr[], int low, int high) {
    int pivot = arr[high];
    int i = low - 1;
    if (traceFirstPartition)
        cout << "  low=" << low << " high=" << high << " pivot=" << pivot << " i=" << i << endl;
    for (int j = low; j <= high - 1; j++) {
        comparisons++; // arr[j] vs pivot
        if (arr[j] <= pivot) {
            i++;
            swapInt(arr[i], arr[j]);
        }
        if (traceFirstPartition) {
            cout << "  j=" << j << " i=" << i << " array: "; printArray(arr, high + 1); cout << endl;
        }
    }
    swapInt(arr[i + 1], arr[high]);
    return i + 1;
}
int gN = 0; // full array size, used only for printing
void quickSort(int arr[], int low, int high) {
    if (low < high) {
        int p = partition(arr, low, high);
        traceFirstPartition = false;
        cout << "  Partition [" << low << ".." << high << "] pivot value " << arr[p]
             << " at index " << p << " -> "; printMarked(arr, gN, p);
        cout << "| left range [" << low << ".." << p - 1 << "], right range ["
             << p + 1 << ".." << high << "]" << endl;
        quickSort(arr, low, p - 1);        // pivot excluded: already in final place
        quickSort(arr, p + 1, high);
    }
}
void bubbleSort(int a[], int n) {
    for (int p = 0; p < n - 1; p++)
        for (int j = 0; j < n - 1 - p; j++) {
            comparisons++;
            if (a[j] > a[j + 1]) { swapInt(a[j], a[j + 1]); swaps++; }
        }
}
void bubbleSortOptimized(int a[], int n) {
    for (int p = 0; p < n - 1; p++) {
        bool sw = false;
        for (int j = 0; j < n - 1 - p; j++) {
            comparisons++;
            if (a[j] > a[j + 1]) { swapInt(a[j], a[j + 1]); swaps++; sw = true; }
        }
        if (!sw) break;
    }
}
void selectionSort(int a[], int n) {
    for (int i = 0; i < n - 1; i++) {
        int m = i;
        for (int j = i + 1; j < n; j++) { comparisons++; if (a[j] < a[m]) m = j; }
        if (m != i) { swapInt(a[i], a[m]); swaps++; }
    }
}
void insertionSort(int a[], int n) {
    for (int i = 1; i < n; i++) {
        int key = a[i], j = i - 1;
        while (j >= 0) {
            comparisons++;
            if (a[j] > key) { a[j + 1] = a[j]; shifts++; j--; }
            else break;
        }
        a[j + 1] = key;
    }
}
void runQuick(const char* name, const int src[], int n, bool traceFirst) {
    cout << "\n=== " << name << " ===" << endl;
    int a[10];
    for (int i = 0; i < n; i++) a[i] = src[i];
    gN = n;
    cout << "Input: "; printArray(a, n); cout << endl;
    comparisons = 0;
    traceFirstPartition = traceFirst;
    if (traceFirst) cout << "First partition trace:" << endl;
    quickSort(a, 0, n - 1);                         // n = 0 gives (0, -1): returns at once
    cout << "  Result: "; printArray(a, n);
    cout << "| comparisons = " << comparisons << endl;
}
long long countOf(void (*f)(int[], int), const int src[], int n) {
    int a[10];
    for (int i = 0; i < n; i++) a[i] = src[i];
    comparisons = swaps = shifts = 0;
    f(a, n);
    return comparisons;
}
long long countQuick(const int src[], int n) {
    int a[10];
    for (int i = 0; i < n; i++) a[i] = src[i];
    comparisons = 0;
    traceFirstPartition = false;
    streambuf* old = cout.rdbuf(nullptr);
    gN = n;
    quickSort(a, 0, n - 1);
    cout.rdbuf(old);
    return comparisons;
}
int main() {
    int t1[] = {6, 2, 4, 5, 3};
    int sorted5[] = {1, 2, 3, 4, 5};
    int rev5[]    = {5, 4, 3, 2, 1};
    int same5[]   = {3, 3, 3, 3, 3};
    int repneg[]  = {4, -1, 4, 2, -1};
    int single[]  = {7};
    int emptyArr[1] = {0};

    runQuick("Lab array {6, 2, 4, 5, 3}", t1, 5, true);
    runQuick("Sorted {1, 2, 3, 4, 5}", sorted5, 5, false);
    runQuick("Reverse {5, 4, 3, 2, 1}", rev5, 5, false);
    runQuick("All equal {3, 3, 3, 3, 3}", same5, 5, false);
    runQuick("Repeated and negative {4, -1, 4, 2, -1}", repneg, 5, false);
    runQuick("Single element {7}", single, 1, false);
    runQuick("Empty (n = 0, low = 0, high = -1)", emptyArr, 0, false);

    // comparison table
    int mixed[]  = {6, 2, 4, 5, 1};
    int sorted[] = {1, 2, 4, 5, 6};
    int rev[]    = {6, 5, 4, 2, 1};
    cout << "\n\n===== ELEMENT COMPARISONS =====" << endl;
    cout << "Algorithm          Mixed  Sorted  Reverse" << endl;
    cout << "Bubble             " << countOf(bubbleSort, mixed, 5) << "      "
         << countOf(bubbleSort, sorted, 5) << "       " << countOf(bubbleSort, rev, 5) << endl;
    cout << "Bubble optimized   " << countOf(bubbleSortOptimized, mixed, 5) << "      "
         << countOf(bubbleSortOptimized, sorted, 5) << "       " << countOf(bubbleSortOptimized, rev, 5) << endl;
    cout << "Selection          " << countOf(selectionSort, mixed, 5) << "      "
         << countOf(selectionSort, sorted, 5) << "       " << countOf(selectionSort, rev, 5) << endl;
    cout << "Insertion          " << countOf(insertionSort, mixed, 5) << "      "
         << countOf(insertionSort, sorted, 5) << "       " << countOf(insertionSort, rev, 5) << endl;
    cout << "Quick (Lomuto)     " << countQuick(mixed, 5) << "      "
         << countQuick(sorted, 5) << "      " << countQuick(rev, 5) << endl;
    return 0;
}
