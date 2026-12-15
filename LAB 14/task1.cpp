// Lab 14 - Task 1: Convert an array into a Min-Heap or Max-Heap in place
// The array is read from the user and rearranged using the heapify-down method.
// Heapify starts at the last non-leaf node (n/2 - 1) and moves up to the root,
// so the whole conversion takes O(n) time and O(1) extra space.
// No built-in heap library (make_heap, priority_queue) is used.

#include <iostream>
#include <vector>
using namespace std;

// Returns true if a should sit above b in the chosen heap
bool higherPriority(int a, int b, bool isMin) {
    return isMin ? a < b : a > b;
}

// Push the value at index i down until the heap property holds for its subtree
void heapifyDown(vector<int>& arr, int n, int i, bool isMin) {
    while (true) {
        int best = i;
        int left = 2 * i + 1;
        int right = 2 * i + 2;

        if (left < n && higherPriority(arr[left], arr[best], isMin)) best = left;
        if (right < n && higherPriority(arr[right], arr[best], isMin)) best = right;

        if (best == i) break;              // already in the right place
        swap(arr[i], arr[best]);
        i = best;
    }
}

void buildHeap(vector<int>& arr, bool isMin) {
    int n = arr.size();
    for (int i = n / 2 - 1; i >= 0; i--)   // last non-leaf node down to the root
        heapifyDown(arr, n, i, isMin);
}

// Check every non-root node against its parent
bool isValidHeap(const vector<int>& arr, bool isMin) {
    for (int i = 1; i < (int)arr.size(); i++) {
        int parent = (i - 1) / 2;
        if (higherPriority(arr[i], arr[parent], isMin)) return false;
    }
    return true;
}

void printArray(const vector<int>& arr) {
    for (int x : arr) cout << x << " ";
    cout << endl;
}

int main() {
    int n;
    cout << "Enter number of elements: ";
    cin >> n;
    if (n <= 0) {
        cout << "Array must have at least one element." << endl;
        return 0;
    }

    vector<int> arr(n);
    cout << "Enter " << n << " integers: ";
    for (int i = 0; i < n; i++) cin >> arr[i];

    int choice;
    cout << "Choose heap type (1 = Min-Heap, 2 = Max-Heap): ";
    cin >> choice;
    bool isMin = (choice == 1);

    cout << "Original array: ";
    printArray(arr);

    buildHeap(arr, isMin);

    cout << (isMin ? "Min-Heap: " : "Max-Heap: ");
    printArray(arr);
    cout << "Heap property check: " << (isValidHeap(arr, isMin) ? "valid" : "INVALID") << endl;
    return 0;
}
