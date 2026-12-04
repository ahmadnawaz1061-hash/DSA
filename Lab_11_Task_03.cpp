// Muhammad Ahmad Nawaz
// CMS ID: 544090
// BSCS-15D
#include <iostream>
using namespace std;
struct Job {
    int id;
    int priority;
};
const int CAPACITY = 20;
void swapJob(Job& a, Job& b) { Job t = a; a = b; b = t; }   // swaps whole record
// Worst case O(log n)
bool insertJob(Job heap[], int& size, int capacity, Job item) {
    if (size >= capacity) return false;          // full
    heap[size] = item;                           // append
    int i = size;
    size++;
    while (i > 0) {                              // sift up
        int parent = (i - 1) / 2;
        if (heap[i].priority > heap[parent].priority) {
            swapJob(heap[i], heap[parent]);
            i = parent;
        } else break;
    }
    return true;
}
// O(1)
bool peekJob(const Job heap[], int size, Job& item) {
    if (size == 0) return false;
    item = heap[0];
    return true;
}
// Worst case O(log n)
bool removeJob(Job heap[], int& size, Job& item) {
    if (size == 0) return false;
    item = heap[0];                              // save root
    heap[0] = heap[size - 1];                    // last job becomes root
    size--;
    int i = 0;
    while (true) {                               // sift down
        int largest = i;
        int l = 2 * i + 1, r = 2 * i + 2;
        if (l < size && heap[l].priority > heap[largest].priority) largest = l;
        if (r < size && heap[r].priority > heap[largest].priority) largest = r;
        if (largest == i) break;
        swapJob(heap[i], heap[largest]);
        i = largest;
    }
    return true;
}
void displayJobs(const Job heap[], int size) {
    cout << "Heap order (NOT service order), size = " << size << ":" << endl;
    if (size == 0) { cout << "  (empty)" << endl; return; }
    for (int i = 0; i < size; i++)
        cout << "  [" << i << "] ID=" << heap[i].id << " Priority=" << heap[i].priority << endl;
}
void printResult(const char* op, bool ok, Job j) {
    cout << op << ": ";
    if (ok) cout << "ID=" << j.id << " Priority=" << j.priority << endl;
    else    cout << "FAILED (empty queue)" << endl;
}
void runTests() {
    Job heap[CAPACITY];
    int size = 0;
    Job j;
    cout << "===AUTOMATED TEST SEQUENCE===" << endl;

    cout << "\n---Empty queue operations---" << endl;
    printResult("Peek  ", peekJob(heap, size, j), j);
    printResult("Remove", removeJob(heap, size, j), j);

    cout << "\n---Insert (101,3) (102,5) (103,1) (104,4)---" << endl;
    Job in[] = {{101, 3}, {102, 5}, {103, 1}, {104, 4}};
    for (Job x : in) insertJob(heap, size, CAPACITY, x);
    displayJobs(heap, size);

    cout << "\n---Peek (size must stay " << size << ")---" << endl;
    printResult("Peek  ", peekJob(heap, size, j), j);
    cout << "Size after peek: " << size << endl;

    cout << "\n---Remove---" << endl;
    printResult("Remove", removeJob(heap, size, j), j);

    cout << "\n---Insert (105,6)---" << endl;
    insertJob(heap, size, CAPACITY, Job{105, 6});
    displayJobs(heap, size);

    cout << "\n---Remove all remaining (service order)---" << endl;
    while (removeJob(heap, size, j)) printResult("Serve ", true, j);
    printResult("Remove", removeJob(heap, size, j), j);

    cout << "\n-- Overflow test: insert 21 jobs into capacity 20 --" << endl;
    for (int k = 1; k <= 21; k++) {
        bool ok = insertJob(heap, size, CAPACITY, Job{200 + k, k});
        if (!ok) cout << "Insert of job " << (200 + k) << " rejected: queue full" << endl;
    }
    cout << "Final size: " << size << endl;
    cout << "===== END OF TESTS =====\n" << endl;
}

int main() {
    runTests();
    Job heap[CAPACITY];
    int size = 0;
    int choice;
    do {
        cout << "\n--- Lab Job Queue ---\n1. Insert\n2. Peek\n3. Remove\n4. Display\n5. Exit\nChoice: ";
        if (!(cin >> choice)) break;               // stop on bad input / EOF
        Job j;
        switch (choice) {
            case 1:
                cout << "Enter job ID and priority: ";
                cin >> j.id >> j.priority;
                if (insertJob(heap, size, CAPACITY, j)) cout << "Inserted." << endl;
                else cout << "Queue is full!" << endl;
                break;
            case 2: printResult("Peek", peekJob(heap, size, j), j); break;
            case 3: printResult("Removed", removeJob(heap, size, j), j); break;
            case 4: displayJobs(heap, size); break;
            case 5: cout << "Goodbye." << endl; break;
            default: cout << "Invalid choice." << endl;
        }
    } while (choice != 5);
    return 0;
}
