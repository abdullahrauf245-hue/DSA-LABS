// Lab 13 - Task 2: Student result processing with Bubble, Selection and
// Insertion sort. Each algorithm sorts its own copy of the list in
// descending order of marks and counts comparisons and swaps.
// For insertion sort every shift of one student one place to the right is
// counted as a swap, since that is the work an adjacent swap would do.

#include <iostream>
#include <iomanip>
#include <string>
using namespace std;

const int MAX = 100;

struct Student {
    string name;
    int marks;
};

struct Stats {
    long long comparisons = 0;
    long long swaps = 0;
};

void printList(const string& title, Student s[], int n) {
    cout << "\n" << title << "\n";
    cout << "  " << left << setw(4) << "#" << setw(15) << "Name" << "Marks\n";
    for (int i = 0; i < n; i++)
        cout << "  " << left << setw(4) << i + 1 << setw(15) << s[i].name << s[i].marks << "\n";
}

void copyList(Student from[], Student to[], int n) {
    for (int i = 0; i < n; i++) to[i] = from[i];
}

// Bubble sort: the smallest marks sink to the end on each pass.
// Stops early when a full pass makes no swap.
Stats bubbleSort(Student s[], int n) {
    Stats st;
    for (int i = 0; i < n - 1; i++) {
        bool swapped = false;
        for (int j = 0; j < n - 1 - i; j++) {
            st.comparisons++;
            if (s[j].marks < s[j + 1].marks) {
                swap(s[j], s[j + 1]);
                st.swaps++;
                swapped = true;
            }
        }
        if (!swapped) break;
    }
    return st;
}

// Selection sort: find the highest marks in the unsorted part and put it
// at the front. At most one swap per pass.
Stats selectionSort(Student s[], int n) {
    Stats st;
    for (int i = 0; i < n - 1; i++) {
        int maxIdx = i;
        for (int j = i + 1; j < n; j++) {
            st.comparisons++;
            if (s[j].marks > s[maxIdx].marks) maxIdx = j;
        }
        if (maxIdx != i) {
            swap(s[i], s[maxIdx]);
            st.swaps++;
        }
    }
    return st;
}

// Insertion sort: take the next student and shift lower marks to the
// right until the correct place is found.
Stats insertionSort(Student s[], int n) {
    Stats st;
    for (int i = 1; i < n; i++) {
        Student key = s[i];
        int j = i - 1;
        while (j >= 0) {
            st.comparisons++;
            if (s[j].marks < key.marks) {
                s[j + 1] = s[j];
                st.swaps++;
                j--;
            } else {
                break;
            }
        }
        s[j + 1] = key;
    }
    return st;
}

int main() {
    Student original[MAX];
    int n;

    cout << "Enter number of students (1 to " << MAX << "): ";
    cin >> n;
    while (n <= 0 || n > MAX) {
        cout << "N must be between 1 and " << MAX << ", enter again: ";
        cin >> n;
    }

    cout << "Enter name and marks for each student (one word name):\n";
    for (int i = 0; i < n; i++) {
        cout << "  Student " << i + 1 << ": ";
        cin >> original[i].name >> original[i].marks;
    }

    printList("Original (unsorted) list:", original, n);

    Student bubble[MAX], selection[MAX], insertion[MAX];
    copyList(original, bubble, n);
    copyList(original, selection, n);
    copyList(original, insertion, n);

    Stats b = bubbleSort(bubble, n);
    printList("Bubble Sort (descending by marks):", bubble, n);
    cout << "  Comparisons: " << b.comparisons << "   Swaps: " << b.swaps << "\n";

    Stats s = selectionSort(selection, n);
    printList("Selection Sort (descending by marks):", selection, n);
    cout << "  Comparisons: " << s.comparisons << "   Swaps: " << s.swaps << "\n";

    Stats ins = insertionSort(insertion, n);
    printList("Insertion Sort (descending by marks):", insertion, n);
    cout << "  Comparisons: " << ins.comparisons << "   Swaps (shifts): " << ins.swaps << "\n";

    // Summary table
    cout << "\nSummary\n";
    cout << "  " << left << setw(12) << "Algorithm" << setw(14) << "Comparisons" << "Swaps\n";
    cout << "  " << left << setw(12) << "Bubble" << setw(14) << b.comparisons << b.swaps << "\n";
    cout << "  " << left << setw(12) << "Selection" << setw(14) << s.comparisons << s.swaps << "\n";
    cout << "  " << left << setw(12) << "Insertion" << setw(14) << ins.comparisons << ins.swaps << "\n";

    // Conclusion based on the counts from this run
    string names[3] = {"Bubble Sort", "Selection Sort", "Insertion Sort"};
    long long sw[3] = {b.swaps, s.swaps, ins.swaps};
    long long cmp[3] = {b.comparisons, s.comparisons, ins.comparisons};
    int leastSwaps = 0, mostComp = 0;
    for (int i = 1; i < 3; i++) {
        if (sw[i] < sw[leastSwaps]) leastSwaps = i;
        if (cmp[i] > cmp[mostComp]) mostComp = i;
    }

    // Several algorithms can share the best value, so list all of them
    string leastNames = "", mostNames = "";
    for (int i = 0; i < 3; i++) {
        if (sw[i] == sw[leastSwaps]) leastNames += (leastNames.empty() ? "" : ", ") + names[i];
        if (cmp[i] == cmp[mostComp]) mostNames += (mostNames.empty() ? "" : ", ") + names[i];
    }

    cout << "\nConclusion\n";
    cout << "  Least swaps: " << leastNames << " (" << sw[leastSwaps] << ")\n";
    cout << "  Most comparisons: " << mostNames << " (" << cmp[mostComp] << ")\n";
    cout << "  For small N, Insertion Sort is preferred: it is simple, stable, works in\n"
         << "  place and does very little work when the list is already nearly sorted.\n"
         << "  Selection Sort is a good choice only when swaps are expensive, since it\n"
         << "  never makes more than N - 1 swaps.\n";

    return 0;
}
