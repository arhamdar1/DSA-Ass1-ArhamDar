#include <iostream>
using namespace std;

/* =========================
   Q1 – Arrays & Searching
========================= */

// Q1.A.1
// Contiguous memory means elements are stored next to each other in memory.
// Arrays use this so we can access any element directly using index.
// This gives O(1) fast access.

// Q1.A.2
// Memory leak means allocated memory is not freed.
// Example: using new[] for array but not deleting it using delete[].

// Q1.A.3
// Static array has fixed size at compile time.
// Dynamic array can change size at runtime.
// Fixed size matters because we cannot increase it later.

// Q1.A.4
// Array access is O(1) because we directly calculate address.
// Linked list is not O(1) because we must traverse nodes.

// Linear Search
int linearSearch(int arr[], int size, int key) {
    for(int i = 0; i < size; i++) {
        if(arr[i] == key)
            return i;
    }
    return -1;
}

// Min & Max in one loop
void findMinMax(int arr[], int size, int &min, int &max) {
    min = max = arr[0];
    for(int i = 1; i < size; i++) {
        if(arr[i] < min) min = arr[i];
        if(arr[i] > max) max = arr[i];
    }
}

/* =========================
   Q2 – Bubble Sort
========================= */

// Q2.A.1
// Bubble sort compares adjacent elements and swaps them.
// After each pass, largest element goes to end.
// Called "bubble" because largest values bubble up.

// Q2.A.2
// Best = O(n), Average = O(n^2), Worst = O(n^2)
// If already sorted and optimized → O(n)

// Q2.A.3
// Selection sort is better when swaps are costly.
// Bubble sort is easier but less efficient generally.

void bubbleSort(int arr[], int size, int &swapCount) {
    swapCount = 0;
    for(int i = 0; i < size-1; i++) {
        bool swapped = false;

        for(int j = 0; j < size-i-1; j++) {
            if(arr[j] > arr[j+1]) {
                swap(arr[j], arr[j+1]);
                swapCount++;
                swapped = true;
            }
        }

        // print after each pass
        cout << "Pass " << i+1 << ": ";
        for(int k = 0; k < size; k++)
            cout << arr[k] << " ";
        cout << endl;

        if(!swapped) break;
    }
}

/* =========================
   Q3 – Binary Search
========================= */

// Q3.A.1
// Array must be sorted.
// Because binary search divides array based on order.

// Q3.A.2
// low=0 high=7 mid=3 -> 12
// low=4 high=7 mid=5 -> 23 (found)

// Q3.A.3
// Linear = O(n), Binary = O(log n)
// Binary is faster because it halves the data each step.

int binarySearch(int arr[], int size, int key, int &iterations) {
    int low = 0, high = size - 1;
    iterations = 0;

    while(low <= high) {
        iterations++;
        int mid = (low + high) / 2;

        if(arr[mid] == key)
            return mid;
        else if(arr[mid] < key)
            low = mid + 1;
        else
            high = mid - 1;
    }
    return -1;
}

/* =========================
   Q4 – Big O
========================= */

// Q4.A.1
// Big O shows how algorithm grows with input size.
// We use it instead of time because time depends on machine.

// Q4.A.2
// Big O = worst case
// Omega = best case
// Theta = exact case
// Like travel: best, worst, average time.

// Q4.A.3
// Fastest → Slowest:
// O(1), O(log n), O(n), O(n log n), O(n^2)

// Q4.A.4
// Space complexity = memory used.
// If array of size n is created → O(n)

// Q4.A.5
// Wrong. For large n, O(n log n) always better than O(n^2)

// Nested loop → O(n^2)
void nestedLoop(int arr[], int n) {
    // O(n * n) = O(n^2)
    for(int i = 0; i < n; i++) {
        for(int j = 0; j < n; j++) {
            cout << arr[i] << " ";
        }
    }
}

// Single loop → O(n)
void singleLoop(int arr[], int n) {
    // O(n)
    for(int i = 0; i < n; i++) {
        cout << arr[i] << " ";
    }
}

// Check A in B → O(n^2)
bool checkArrays(int A[], int B[], int n) {
    // For each element in A, check in B
    // O(n^2)
    for(int i = 0; i < n; i++) {
        bool found = false;
        for(int j = 0; j < n; j++) {
            if(A[i] == B[j]) {
                found = true;
                break;
            }
        }
        if(!found) return false;
    }
    return true;
}

// Better approach (in comments):
// Sort B and use binary search → O(n log n)

/* =========================
   Q5 – Linked List
========================= */

// Q5.A.1
// Linked list stores nodes with pointers.
// Unlike arrays, memory is not contiguous.

// Q5.A.2
// Insert head = O(1)
// Insert tail = O(n)
// Delete by value = O(n)

// Q5.A.3
// Memory leak occurs if node not deleted.
// Use delete to free memory.

struct Node {
    int data;
    Node* next;
};

class LinkedList {
    Node* head;

public:
    LinkedList() {
        head = nullptr;
    }

    void insertAtHead(int val) {
        Node* newNode = new Node{val, head};
        head = newNode;
    }

    void insertAtTail(int val) {
        Node* newNode = new Node{val, nullptr};
        if(head == nullptr) {
            head = newNode;
            return;
        }
        Node* temp = head;
        while(temp->next != nullptr)
            temp = temp->next;
        temp->next = newNode;
    }

    void display() {
        Node* temp = head;
        while(temp != nullptr) {
            cout << temp->data << " -> ";
            temp = temp->next;
        }
        cout << "NULL\n";
    }

    void deleteByValue(int val) {
        if(head == nullptr) return;

        if(head->data == val) {
            Node* temp = head;
            head = head->next;
            delete temp;
            return;
        }

        Node* temp = head;
        while(temp->next != nullptr && temp->next->data != val)
            temp = temp->next;

        if(temp->next == nullptr) {
            cout << "Value not found\n";
            return;
        }

        Node* del = temp->next;
        temp->next = temp->next->next;
        delete del;
    }
};

/* =========================
   MAIN FUNCTION
========================= */

int main() {

    // Q1
    int arr[10] = {4, 15, 7, 23, 1, 9, 42, 18, 6, 30};

    int index = linearSearch(arr, 10, 42);
    if(index != -1)
        cout << "42 found at index " << index << endl;
    else
        cout << "42 not found\n";

    int min, max;
    findMinMax(arr, 10, min, max);
    cout << "Min: " << min << " Max: " << max << endl;

    // Q2
    int arr2[] = {64, 34, 25, 12, 22, 11, 90};
    int swaps;

    cout << "\nBefore Sorting: ";
    for(int i = 0; i < 7; i++) cout << arr2[i] << " ";
    cout << endl;

    bubbleSort(arr2, 7, swaps);
    cout << "Total swaps: " << swaps << endl;

    // Q3
    int arr3[] = {2, 5, 8, 12, 16, 23, 38, 45, 56, 72};
    int iterations;

    int res = binarySearch(arr3, 10, 56, iterations);
    cout << "56 found at index: " << res << endl;
    cout << "Iterations: " << iterations << endl;

    res = binarySearch(arr3, 10, 100, iterations);
    cout << "100 result: " << res << endl;
    cout << "Iterations: " << iterations << endl;

    // Q5
    LinkedList list;

    list.insertAtHead(10);
    list.insertAtTail(20);
    list.insertAtHead(5);
    list.insertAtTail(30);
    list.insertAtHead(1);

    cout << "\nLinked List:\n";
    list.display();

    list.deleteByValue(20);
    list.deleteByValue(100);

    cout << "After Deletion:\n";
    list.display();

    return 0;
}
