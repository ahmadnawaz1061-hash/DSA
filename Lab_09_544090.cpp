/*
  Name: Muhammad Ahmad  Nawaz
  CMS ID: 544090
  BS CS 15D
 
  Task 1:
  Data structure 1 - Binary Search Tree (BST), keyed on roll number.
    Why: The desk's core operations are "reject duplicate roll number",
    "search by roll number" and "display all". A BST does the duplicate
    check and the search in the same walk down the tree, needs no fixed
    capacity (so there is no "full" condition, unlike an array), and an
    in-order traversal displays every student already sorted by roll
    number without any extra sorting step.
 
  Data structure 2 - Queue (singly linked list with front and rear
    pointers) holding roll numbers of waiting help requests.
    Why: Help requests must be served first-come-first-served (FIFO),
    which is exactly what a queue guarantees. A linked implementation
    gives O(1) enqueue and dequeue and never overflows. Storing only the
    roll number (not a copy of the student) keeps one single source of
    truth for student data. The same student may queue repeatedly
    because the queue does not check for duplicates.
 
  ---------------------------------------------------------------------
  COMPLEXITY (Task 3)   n = number of students, h = height of the BST
  ---------------------------------------------------------------------
    Add student     : worst case O(n)  (h = n when roll numbers are
                      inserted in sorted order -> tree degenerates into
                      a linked list). Average O(log n).
    Search student  : worst case O(n)  (same reason). Average O(log n).
    Display all     : O(n)  (in-order traversal visits each node once).
    Add request     : O(1) for the enqueue itself (+ one search to
                      verify the student is registered).
    Serve request   : O(1) dequeue (+ one search to print the name).
 
  ---------------------------------------------------------------------
  ALTERNATIVE DATA STRUCTURE (Task 3 - discussion point)
  ---------------------------------------------------------------------
    An AVL (self-balancing) tree would guarantee O(log n) add/search
    even for sorted input. A hash table would give O(1) average search
    but would not give sorted display without extra work. A sorted
    array allows O(log n) binary search but O(n) insertion (shifting)
    and has a fixed capacity.
 */

#include <iostream>
#include <cstring>
#include <limits>

using namespace std;

const int NAME_LEN = 50;

/* ===================== BST of students ===================== */

struct Student {
    int roll;
    char name[NAME_LEN];
    Student *left;
    Student *right;
};

Student *createStudent(int roll, const char *name) {
    Student *s = new Student;
    s->roll = roll;
    strncpy(s->name, name, NAME_LEN - 1);
    s->name[NAME_LEN - 1] = '\0';
    s->left = s->right = nullptr;
    return s;
}

/* Search by roll number. Worst case O(n), average O(log n). */
Student *searchStudent(Student *root, int roll) {
    while (root != nullptr) {
        if (roll == root->roll) return root;
        root = (roll < root->roll) ? root->left : root->right;
    }
    return nullptr;
}

/* Insert a student. Returns false (and does nothing) on duplicate roll.
 * Iterative; worst case O(n), average O(log n). */
bool addStudent(Student *&root, int roll, const char *name) {
    if (root == nullptr) {
        root = createStudent(roll, name);
        return true;
    }
    Student *cur = root;
    while (true) {
        if (roll == cur->roll) return false;           // duplicate
        if (roll < cur->roll) {
            if (cur->left == nullptr) {
                cur->left = createStudent(roll, name);
                return true;
            }
            cur = cur->left;
        } else {
            if (cur->right == nullptr) {
                cur->right = createStudent(roll, name);
                return true;
            }
            cur = cur->right;
        }
    }
}

/* In-order traversal: prints students sorted by roll number. O(n). */
void displayInOrder(Student *root) {
    if (root == nullptr) return;
    displayInOrder(root->left);
    cout << "  Roll: " << root->roll << "  |  Name: " << root->name << "\n";
    displayInOrder(root->right);
}

/* Post-order delete to release every node. O(n). */
void destroyTree(Student *&root) {
    if (root == nullptr) return;
    destroyTree(root->left);
    destroyTree(root->right);
    delete root;
    root = nullptr;
}

/* ===================== Queue of help requests ===================== */

struct QNode {
    int roll;
    QNode *next;
};

struct Queue {
    QNode *front;
    QNode *rear;
    int size;
};

void initQueue(Queue &q) { q.front = q.rear = nullptr; q.size = 0; }

bool isQueueEmpty(const Queue &q) { return q.front == nullptr; }

/* Enqueue at rear. O(1). Duplicates are allowed on purpose. */
void enqueue(Queue &q, int roll) {
    QNode *n = new QNode;
    n->roll = roll;
    n->next = nullptr;
    if (q.rear == nullptr) q.front = q.rear = n;
    else { q.rear->next = n; q.rear = n; }
    q.size++;
}

/* Dequeue from front. Returns false if queue is empty. O(1). */
bool dequeue(Queue &q, int &roll) {
    if (isQueueEmpty(q)) return false;
    QNode *n = q.front;
    roll = n->roll;
    q.front = n->next;
    if (q.front == nullptr) q.rear = nullptr;
    delete n;
    q.size--;
    return true;
}

void destroyQueue(Queue &q) {
    int dummy;
    while (dequeue(q, dummy)) {}
}

void displayQueue(const Queue &q) {
    if (isQueueEmpty(q)) { cout << "  (no pending requests)\n"; return; }
    cout << "  Waiting (front -> rear): ";
    for (QNode *p = q.front; p != nullptr; p = p->next) {
        cout << p->roll << (p->next ? " -> " : "");
    }
    cout << "\n";
}

/* ===================== Menu operations ===================== */

void doAdd(Student *&root) {
    int roll;
    char name[NAME_LEN];
    cout << "Enter roll number: ";
    cin >> roll;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "Enter name: ";
    cin.getline(name, NAME_LEN);
    if (addStudent(root, roll, name))
        cout << "  Student added successfully.\n";
    else
        cout << "  ERROR: Roll number " << roll << " already exists. Not added.\n";
}

void doSearch(Student *root) {
    int roll;
    cout << "Enter roll number to search: ";
    cin >> roll;
    Student *s = searchStudent(root, roll);
    if (s) cout << "  Found -> Roll: " << s->roll << ", Name: " << s->name << "\n";
    else   cout << "  Roll number " << roll << " was NOT found.\n";
}

void doDisplay(Student *root) {
    if (root == nullptr) { cout << "  No students registered yet.\n"; return; }
    cout << "  --- All students (sorted by roll number) ---\n";
    displayInOrder(root);
}

void doAddRequest(Student *root, Queue &q) {
    int roll;
    cout << "Enter roll number requesting help: ";
    cin >> roll;
    if (searchStudent(root, roll) == nullptr) {
        cout << "  REJECTED: Roll number " << roll << " is not registered.\n";
        return;
    }
    enqueue(q, roll);
    cout << "  Request added. Pending requests: " << q.size << "\n";
}

void doServe(Student *root, Queue &q) {
    int roll;
    if (!dequeue(q, roll)) {
        cout << "  No pending requests (queue is empty).\n";
        return;
    }
    Student *s = searchStudent(root, roll);
    cout << "  Now serving -> Roll: " << roll
         << ", Name: " << (s ? s->name : "?") << "\n";
    cout << "  Pending requests left: " << q.size << "\n";
}

void helpDeskMenu(Student *root, Queue &q) {
    int c;
    do {
        cout << "\n--- Help Desk Requests ---\n"
             << "1. Add help request\n"
             << "2. Serve next request\n"
             << "3. Show waiting queue\n"
             << "0. Back\n"
             << "Choice: ";
        cin >> c;
        switch (c) {
            case 1: doAddRequest(root, q); break;
            case 2: doServe(root, q);      break;
            case 3: displayQueue(q);       break;
            case 0: break;
            default: cout << "  Invalid choice.\n";
        }
    } while (c != 0);
}

/* ===================== Built-in test demonstration ===================== */

void runDemo() {
    cout << "\n=========== AUTOMATED TEST DEMONSTRATION ===========\n";
    Student *root = nullptr;
    Queue q;
    initQueue(q);

    cout << "\n[Test 1] Empty structures\n";
    doDisplay(root);
    cout << "  Search on empty tree: ";
    cout << (searchStudent(root, 10) ? "found" : "not found (correct)") << "\n";
    int r;
    cout << "  Serve on empty queue: ";
    cout << (dequeue(q, r) ? "served" : "queue empty (correct)") << "\n";

    cout << "\n[Test 2] Adding 6 students (insertion order not sorted)\n";
    struct { int roll; const char *name; } data[] = {
        {50, "Ayesha Khan"}, {30, "Bilal Ahmed"}, {70, "Hira Malik"},
        {20, "Usman Tariq"}, {40, "Zainab Ali"},  {60, "Hamza Sheikh"}
    };
    for (int i = 0; i < 6; i++) {
        bool ok = addStudent(root, data[i].roll, data[i].name);
        cout << "  add(" << data[i].roll << ", " << data[i].name << ") -> "
             << (ok ? "OK" : "FAILED") << "\n";
    }

    cout << "\n[Test 3] Display all (must be sorted by roll)\n";
    doDisplay(root);

    cout << "\n[Test 4] Duplicate roll number (50)\n";
    cout << "  add(50, Imposter) -> "
         << (addStudent(root, 50, "Imposter") ? "OK (WRONG)" : "rejected (correct)") << "\n";

    cout << "\n[Test 5] Search existing (40) and missing (99)\n";
    Student *s = searchStudent(root, 40);
    cout << "  search(40) -> " << (s ? s->name : "not found") << "\n";
    cout << "  search(99) -> " << (searchStudent(root, 99) ? "found (WRONG)" : "not found (correct)") << "\n";

    cout << "\n[Test 6] Queue: unregistered student rejected\n";
    cout << "  request(99) -> "
         << (searchStudent(root, 99) ? "accepted (WRONG)" : "rejected (correct)") << "\n";

    cout << "\n[Test 7] Queue FIFO order, with a repeated request\n";
    int reqs[] = {40, 20, 70, 20, 50};
    for (int i = 0; i < 5; i++) {
        enqueue(q, reqs[i]);
        cout << "  enqueue(" << reqs[i] << ")\n";
    }
    displayQueue(q);
    cout << "  Serving order (expected 40 20 70 20 50):\n";
    while (dequeue(q, r)) {
        Student *t = searchStudent(root, r);
        cout << "    served " << r << " (" << (t ? t->name : "?") << ")\n";
    }
    cout << "  Queue empty again: " << (isQueueEmpty(q) ? "yes" : "no") << "\n";

    cout << "\n[Test 8] Worst-case shape: sorted inserts 1..5 into a new tree\n";
    Student *skew = nullptr;
    for (int i = 1; i <= 5; i++) addStudent(skew, i, "Skew");
    cout << "  Tree degenerates into a chain, so search(5) takes 5 steps = O(n).\n";
    destroyTree(skew);

    destroyTree(root);
    destroyQueue(q);
    cout << "\nAll memory released. Demo finished.\n";
    cout << "====================================================\n";
}

/* ===================== main ===================== */

int main() {
    Student *root = nullptr;
    Queue requests;
    initQueue(requests);

    int choice;
    do {
        cout << "\n====== STUDENT HELP DESK ======\n"
             << "1. Add a student\n"
             << "2. Search student by roll number\n"
             << "3. Display all students\n"
             << "4. Help requests (queue feature)\n"
             << "5. Run built-in test demonstration\n"
             << "0. Exit\n"
             << "Choice: ";
        cin >> choice;

        switch (choice) {
            case 1: doAdd(root);                    break;
            case 2: doSearch(root);                 break;
            case 3: doDisplay(root);                break;
            case 4: helpDeskMenu(root, requests);   break;
            case 5: runDemo();                      break;
            case 0: cout << "Cleaning up and exiting...\n"; break;
            default: cout << "  Invalid choice. Try again.\n";
        }
    } while (choice != 0);

    destroyQueue(requests);   // release queue nodes
    destroyTree(root);        // release BST nodes
    return 0;
}
