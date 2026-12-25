// CS-250 Data Structures and Algorithms
// Lab 15 - Hashing and Collision Resolution
//
// Name:                Muhammad Abdullah
// Registration number: 549117
// Section:             BSDS 3A
//
// Compile: g++ -std=c++11 549117_Lab15.cpp -o lab15
// Run:     ./lab15        (no input needed, all tests are scripted)
//
// Acknowledgement: Claude (Anthropic's AI assistant) was used to write this
// code, its tests and comments. The probe formulas come from the lab manual.
//
// Four independent tables are implemented:
//   Task 1  ChainTable      separate chaining, m = 7
//   Task 2  LinearTable     (h + i) % m,       m = 11
//   Task 3  QuadraticTable  (h + i * i) % m,   m = 11
//   Task 4  DoubleTable     (h1 + i * h2) % m, m = 11
// The three open addressing tables share insertion, search and deletion through
// OpenTable. Each one only supplies its own probe formula, so all three
// operations of a table always follow the same probe sequence.

#include <iostream>
#include <string>
#include <vector>
using namespace std;

// ---------------------------------------------------------------------------
// Task 1: Separate chaining
// ---------------------------------------------------------------------------
class ChainTable {
    vector<vector<int>> table;   // table[b] holds every key that hashes to bucket b
    int count;                   // number of stored keys (n)

public:
    ChainTable() : table(7), count(0) {}

    int hashIndex(int key) const { return key % (int)table.size(); }

    bool insertKey(int key) {
        if (key < 0) return false;             // only non-negative keys are accepted
        table[hashIndex(key)].push_back(key);
        count++;
        return true;
    }

    bool searchKey(int key) const {
        if (key < 0) return false;
        for (int k : table[hashIndex(key)])    // only the relevant bucket is checked
            if (k == key) return true;
        return false;
    }

    // Finding the key is O(length of bucket). Erasing it is also O(length of
    // bucket), because every key after it has to shift one place to the left.
    bool removeKey(int key) {
        if (key < 0) return false;
        vector<int>& bucket = table[hashIndex(key)];
        for (size_t i = 0; i < bucket.size(); i++) {
            if (bucket[i] == key) {
                bucket.erase(bucket.begin() + i);
                count--;
                return true;
            }
        }
        return false;
    }

    int size() const { return count; }
    double loadFactor() const { return (double)count / table.size(); }

    void displayTable() const {
        for (size_t b = 0; b < table.size(); b++) {
            cout << "  Bucket " << b << ":";
            if (table[b].empty()) cout << " (empty)";
            for (int k : table[b]) cout << " " << k;
            cout << endl;
        }
        cout << "  Stored keys = " << count << ", load factor = " << count << "/"
             << table.size() << " = " << loadFactor() << endl;
    }
};

// ---------------------------------------------------------------------------
// Tasks 2 to 4: Open addressing
// ---------------------------------------------------------------------------
const int M = 11;          // number of slots, prime
const int EMPTY = -1;      // slot was never used
const int DELETED = -2;    // slot held a key that was removed

class OpenTable {
    int table[M];
    int count;             // stored keys only, DELETED markers are not counted
    vector<int> visited;   // slots inspected by the last operation, repeats included

    // Shared by search and deletion. It goes past DELETED, because the key may
    // have been placed further along while that slot was still occupied. It
    // stops at EMPTY, because insertion would have used that slot.
    int findSlot(int key) {
        visited.clear();
        if (key < 0) return -1;                // -1 and -2 are markers, not keys
        for (int i = 0; i < M; i++) {
            int index = probe(key, i);
            visited.push_back(index);
            if (table[index] == key) return index;
            if (table[index] == EMPTY) return -1;
        }
        return -1;                             // m attempts used up
    }

protected:
    // Slot to inspect on attempt i (i = 0 to m - 1)
    virtual int probe(int key, int i) const = 0;

public:
    OpenTable() : count(0) {
        for (int i = 0; i < M; i++) table[i] = EMPTY;
    }

    bool insertKey(int key) {
        visited.clear();
        if (key < 0) return false;
        for (int i = 0; i < M; i++) {
            int index = probe(key, i);
            visited.push_back(index);
            if (table[index] == EMPTY || table[index] == DELETED) {
                table[index] = key;
                count++;
                return true;
            }
        }
        return false;                          // no usable slot in m attempts
    }

    int searchKey(int key) { return findSlot(key); }

    bool removeKey(int key) {
        int index = findSlot(key);
        if (index == -1) return false;
        table[index] = DELETED;
        count--;
        return true;
    }

    int probes() const { return visited.size(); }

    string path() const {
        string s;
        for (int index : visited) s += " " + to_string(index);
        return s;
    }

    string emptySlots() const {
        string s;
        for (int i = 0; i < M; i++)
            if (table[i] == EMPTY) s += " " + to_string(i);
        return s;
    }

    void displayTable() const {
        for (int i = 0; i < M; i++) {
            cout << "  Slot " << (i < 10 ? " " : "") << i << ": ";
            if (table[i] == EMPTY) cout << "EMPTY";
            else if (table[i] == DELETED) cout << "DELETED";
            else cout << table[i];
            cout << endl;
        }
        cout << "  Stored keys = " << count << ", load factor = " << count << "/"
             << M << " = " << (double)count / M << endl;
    }
};

class LinearTable : public OpenTable {
protected:
    int probe(int key, int i) const { return (key % M + i) % M; }
};

class QuadraticTable : public OpenTable {
protected:
    // i * i is added to the original hash value, not to the previous index
    int probe(int key, int i) const { return (key % M + i * i) % M; }
};

class DoubleTable : public OpenTable {
public:
    int h1(int key) const { return key % M; }
    int h2(int key) const { return 7 - (key % 7); }   // always 1 to 7, never 0

protected:
    int probe(int key, int i) const { return (h1(key) + i * h2(key)) % M; }
};

// ---------------------------------------------------------------------------
// Test helpers
// ---------------------------------------------------------------------------
int passed = 0, failed = 0;

template <class A, class B>
void check(const string& test, const A& expected, const B& actual) {
    bool ok = (expected == actual);
    cout << test << endl
         << "  Expected: " << expected << endl
         << "  Actual:   " << actual << (ok ? "   PASS" : "   FAIL") << endl;
    if (ok) passed++;
    else failed++;
}

// The next three run one operation and check both its result and the slots visited.
void testInsert(OpenTable& t, int key, const string& expected) {
    string result = t.insertKey(key) ? "stored" : "failed";
    check("Insert " + to_string(key), expected, result + ", visited" + t.path());
}

void testSearch(OpenTable& t, int key, const string& expected) {
    int index = t.searchKey(key);
    string result = index == -1 ? "not found" : "found at " + to_string(index);
    check("Search " + to_string(key), expected, result + ", visited" + t.path());
}

void testRemove(OpenTable& t, int key, const string& expected) {
    string result = t.removeKey(key) ? "deleted" : "not found";
    check("Delete " + to_string(key), expected, result + ", visited" + t.path());
}

// Inserts 0 to 10 so that all 11 slots are filled
void fillTable(OpenTable& t) {
    int stored = 0;
    for (int key = 0; key < M; key++)
        if (t.insertKey(key)) stored++;
    check("Insert 0 to 10, number of keys stored", 11, stored);
}

void heading(const string& text) { cout << "\n--- " << text << " ---" << endl; }

// ---------------------------------------------------------------------------
// Tests
// ---------------------------------------------------------------------------
void testChaining() {
    cout << "\n===== TASK 1: SEPARATE CHAINING (m = 7) =====" << endl;
    ChainTable t;
    int keys[] = {7, 18, 25, 10, 15, 20};
    for (int key : keys) {
        t.insertKey(key);
        cout << "Insert " << key << " -> bucket " << t.hashIndex(key) << endl;
    }
    cout << boolalpha << "Table before deletion:" << endl;
    t.displayTable();

    check("Stored keys before deletion", 6, t.size());
    check("Load factor before deletion", 6.0 / 7, t.loadFactor());
    check("Search 25", true, t.searchKey(25));
    check("Search 99", false, t.searchKey(99));
    check("Remove 25", true, t.removeKey(25));
    check("Search 25 again", false, t.searchKey(25));
    check("Search 18 (same bucket as 25)", true, t.searchKey(18));
    check("Remove 99", false, t.removeKey(99));
    check("Insert -5 (negative key)", false, t.insertKey(-5));

    cout << "Table after deletion:" << endl;
    t.displayTable();
    check("Stored keys after deletion", 5, t.size());
    check("Load factor after deletion", 5.0 / 7, t.loadFactor());
}

void testLinear() {
    cout << "\n===== TASK 2: LINEAR PROBING (m = 11) =====" << endl;
    heading("Collisions, wraparound and slot reuse");
    LinearTable t;
    testInsert(t, 10, "stored, visited 10");
    testInsert(t, 21, "stored, visited 10 0");
    testInsert(t, 32, "stored, visited 10 0 1");
    testRemove(t, 21, "deleted, visited 10 0");
    t.displayTable();
    testSearch(t, 32, "found at 1, visited 10 0 1");
    testInsert(t, 43, "stored, visited 10 0");          // reuses the DELETED slot 0
    testSearch(t, 99, "not found, visited 0 1 2");
    t.displayTable();

    heading("Full table");
    LinearTable full;
    fillTable(full);
    testInsert(full, 11, "failed, visited 0 1 2 3 4 5 6 7 8 9 10");
    testSearch(full, 11, "not found, visited 0 1 2 3 4 5 6 7 8 9 10");
    testRemove(full, 5, "deleted, visited 5");
    testInsert(full, 11, "stored, visited 0 1 2 3 4 5");
    full.displayTable();

    heading("Empty table");
    LinearTable none;
    testSearch(none, 5, "not found, visited 5");
    testRemove(none, 5, "not found, visited 5");
    check("Insert -2 (marker value, not a key)", false, none.insertKey(-2));
    check("Search -1 (marker value, not a key)", -1, none.searchKey(-1));
}

void testQuadratic() {
    cout << "\n===== TASK 3: QUADRATIC PROBING (m = 11) =====" << endl;
    QuadraticTable t;
    testInsert(t, 4, "stored, visited 4");
    testInsert(t, 15, "stored, visited 4 5");
    testInsert(t, 26, "stored, visited 4 5 8");
    testInsert(t, 37, "stored, visited 4 5 8 2");
    testInsert(t, 48, "stored, visited 4 5 8 2 9");
    testInsert(t, 59, "stored, visited 4 5 8 2 9 7");
    testInsert(t, 70, "failed, visited 4 5 8 2 9 7 7 9 2 8 5");
    t.displayTable();

    // All seven keys hash to 4, and i * i mod 11 only takes the values
    // 0, 1, 4, 9, 5, 3 before it repeats backwards. So the sequence can only
    // reach slots 4, 5, 8, 2, 9 and 7. Once those six are taken, the insertion
    // fails even though five other slots are still empty.
    check("Empty slots the sequence never reaches",
          string("slots 0 1 3 6 10"), "slots" + t.emptySlots());

    heading("Effect of the deleted marker");
    // Slot 5 becomes DELETED, not EMPTY. Search for 59 goes past it and still
    // finds the key, and insertion of 70 can now use it as a free slot.
    testRemove(t, 15, "deleted, visited 4 5");
    testSearch(t, 59, "found at 7, visited 4 5 8 2 9 7");
    testInsert(t, 70, "stored, visited 4 5");
    testSearch(t, 81, "not found, visited 4 5 8 2 9 7 7 9 2 8 5");   // stops after m attempts
    t.displayTable();
}

void testDouble() {
    cout << "\n===== TASK 4: DOUBLE HASHING (m = 11) =====" << endl;
    DoubleTable t;
    int keys[] = {4, 15, 26, 37, 48, 59, 70};
    string expected[] = {"4", "4 10", "4 6", "4 9", "4 5", "4 8", "4 0"};
    for (int i = 0; i < 7; i++) {
        cout << "Key " << keys[i] << ": h1 = " << t.h1(keys[i])
             << ", h2 = " << t.h2(keys[i]) << endl;
        testInsert(t, keys[i], "stored, visited " + expected[i]);
    }
    t.displayTable();

    // Task 3 needed 11 probes for 70 and still failed. Here it needs 2: all the
    // keys share h1 = 4, but their h2 differs, so they separate after one probe.
    //
    // Why a step of 1 to 7 reaches every slot: 11 is prime, so it has no common
    // factor with the step. If attempts i and j gave the same slot, 11 would
    // have to divide (i - j) * h2, which is impossible for two different
    // attempts below 11. So the 11 attempts give 11 different slots.

    heading("Search and deletion");
    testSearch(t, 48, "found at 5, visited 4 5");
    testSearch(t, 81, "not found, visited 4 7");
    testRemove(t, 4, "deleted, visited 4");             // every other key probes slot 4 first
    testSearch(t, 4, "not found, visited 4 7");
    int found = 0;
    for (int i = 1; i < 7; i++)
        if (t.searchKey(keys[i]) != -1) found++;
    check("Other six keys still found after the deletion", 6, found);

    heading("Full table");
    DoubleTable full;
    fillTable(full);
    testInsert(full, 11, "failed, visited 0 3 6 9 1 4 7 10 2 5 8");   // all 11 slots, no repeats
    testRemove(full, 5, "deleted, visited 5");
    testInsert(full, 11, "stored, visited 0 3 6 9 1 4 7 10 2 5");
    full.displayTable();

    heading("Empty table");
    DoubleTable none;
    testSearch(none, 5, "not found, visited 5");
    testRemove(none, 5, "not found, visited 5");
}

// Same keys, same order, fresh tables. Chaining is left out because a bucket
// index is not a probe count.
void compareProbes() {
    cout << "\n===== PROBE COMPARISON (keys 4 15 26 37 48 59 70) =====" << endl;
    int keys[] = {4, 15, 26, 37, 48, 59, 70};
    LinearTable linear;
    QuadraticTable quadratic;
    DoubleTable dbl;
    OpenTable* tables[] = {&linear, &quadratic, &dbl};
    string names[] = {"Linear probing", "Quadratic probing", "Double hashing"};
    int expected[] = {28, 32, 13};       // quadratic includes the 11 probes of the failed 70

    for (int i = 0; i < 3; i++) {
        int total = 0, stored = 0;
        for (int key : keys) {
            if (tables[i]->insertKey(key)) stored++;
            total += tables[i]->probes();
        }
        check(names[i] + ", total probes (" + to_string(stored) + " of 7 keys stored)",
              expected[i], total);
    }
}

// ---------------------------------------------------------------------------
// Review answers
// ---------------------------------------------------------------------------
// 1. Why must search continue past DELETED but stop at EMPTY?
//    DELETED means the slot was occupied before, so a key inserted at that time
//    may have moved on to a later slot. EMPTY means the slot was never used, so
//    the key would have been stored there if it had been inserted.
//
// 2. Why can quadratic probing fail while linear probing still finds space?
//    Linear probing visits all m slots in m attempts. With m = 11, quadratic
//    probing only reaches 6 different slots, (m + 1) / 2, and then repeats
//    them. If those 6 are full it fails, even when other slots are empty.
//
// 3. How does the second hash function affect the double hashing sequence?
//    h2 sets the step size. Keys with the same h1 usually have a different h2,
//    so they follow different paths instead of competing for the same slots.
//    h2 must not be 0, otherwise the same slot would be checked every time.
//
// 4. What does load factor measure, and how can it affect search cost?
//    alpha = n / m is how full the table is. In chaining it is the average
//    bucket length and may be above 1. In open addressing it cannot be above 1,
//    and the number of probes grows quickly as it gets close to 1. DELETED
//    markers are not counted in n, but they still make searches longer.
//
// 5. Worst case search time
//    Chaining: O(n), where n is the number of stored keys (all in one bucket).
//    Open addressing: O(m), where m is the number of slots (m attempts at most).

int main() {
    testChaining();
    testLinear();
    testQuadratic();
    testDouble();
    compareProbes();

    cout << "\n===== SUMMARY: " << passed << " passed, " << failed << " failed =====" << endl;
    return failed == 0 ? 0 : 1;
}
