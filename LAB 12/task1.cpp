// Lab 12 - Task 1: AVL tree that returns / deletes the top k elements
// The tree rebalances itself after every insertion and deletion and the
// tree is printed after each operation so the healing can be seen.
// Criteria supported: maximum, minimum, sum (sum of the k largest values).

#include <iostream>
#include <vector>
#include <string>
using namespace std;

struct Node {
    int key;
    int height;
    Node* left;
    Node* right;
    Node(int k) : key(k), height(1), left(nullptr), right(nullptr) {}
};

class AVLTree {
    Node* root;

    int height(Node* n) { return n ? n->height : 0; }
    int balance(Node* n) { return n ? height(n->left) - height(n->right) : 0; }
    void update(Node* n) { n->height = 1 + max(height(n->left), height(n->right)); }

    Node* rotateRight(Node* y) {
        cout << "   rotate right at " << y->key << "\n";
        Node* x = y->left;
        y->left = x->right;
        x->right = y;
        update(y);
        update(x);
        return x;
    }

    Node* rotateLeft(Node* x) {
        cout << "   rotate left at " << x->key << "\n";
        Node* y = x->right;
        x->right = y->left;
        y->left = x;
        update(x);
        update(y);
        return y;
    }

    // Rotates only when the node is actually unbalanced (|balance| > 1)
    Node* rebalance(Node* n) {
        update(n);
        int b = balance(n);
        if (b > 1) {                                // left heavy
            if (balance(n->left) < 0)               // LR case
                n->left = rotateLeft(n->left);
            return rotateRight(n);                  // LL case
        }
        if (b < -1) {                               // right heavy
            if (balance(n->right) > 0)              // RL case
                n->right = rotateRight(n->right);
            return rotateLeft(n);                   // RR case
        }
        return n;
    }

    Node* insert(Node* n, int key, bool& added) {
        if (!n) { added = true; return new Node(key); }
        if (key < n->key)      n->left = insert(n->left, key, added);
        else if (key > n->key) n->right = insert(n->right, key, added);
        else return n;                              // duplicates are ignored
        return rebalance(n);
    }

    Node* minNode(Node* n) {
        while (n->left) n = n->left;
        return n;
    }

    Node* remove(Node* n, int key) {
        if (!n) return nullptr;
        if (key < n->key)      n->left = remove(n->left, key);
        else if (key > n->key) n->right = remove(n->right, key);
        else {
            if (!n->left || !n->right) {            // 0 or 1 child
                Node* child = n->left ? n->left : n->right;
                delete n;
                return child;
            }
            Node* succ = minNode(n->right);         // 2 children: use inorder successor
            n->key = succ->key;
            n->right = remove(n->right, succ->key);
        }
        return rebalance(n);
    }

    // Reverse inorder gives keys in descending order; stop after k keys
    void largest(Node* n, int k, vector<int>& out) {
        if (!n || (int)out.size() >= k) return;
        largest(n->right, k, out);
        if ((int)out.size() < k) out.push_back(n->key);
        largest(n->left, k, out);
    }

    // Inorder gives keys in ascending order; stop after k keys
    void smallest(Node* n, int k, vector<int>& out) {
        if (!n || (int)out.size() >= k) return;
        smallest(n->left, k, out);
        if ((int)out.size() < k) out.push_back(n->key);
        smallest(n->right, k, out);
    }

    // Prints the tree turned 90 degrees (root on the left, right subtree on top)
    void print(Node* n, int depth) {
        if (!n) return;
        print(n->right, depth + 1);
        cout << string(depth * 6, ' ') << n->key << "(h" << n->height << ")\n";
        print(n->left, depth + 1);
    }

    void inorder(Node* n) {
        if (!n) return;
        inorder(n->left);
        cout << n->key << " ";
        inorder(n->right);
    }

    int count(Node* n) { return n ? 1 + count(n->left) + count(n->right) : 0; }

    void destroy(Node* n) {
        if (!n) return;
        destroy(n->left);
        destroy(n->right);
        delete n;
    }

public:
    AVLTree() : root(nullptr) {}
    ~AVLTree() { destroy(root); }

    bool insert(int key) {
        bool added = false;
        root = insert(root, key, added);
        return added;
    }
    void remove(int key) { root = remove(root, key); }
    int size() { return count(root); }
    bool empty() { return root == nullptr; }

    // criterion: 1 = maximum, 2 = minimum, 3 = sum (uses the k largest)
    vector<int> topK(int k, int criterion) {
        vector<int> out;
        if (criterion == 2) smallest(root, k, out);
        else largest(root, k, out);
        return out;
    }

    void print() {
        if (!root) { cout << "   (empty tree)\n"; return; }
        print(root, 1);
        cout << "   Inorder: ";
        inorder(root);
        cout << "\n";
    }
};

int main() {
    AVLTree tree;

    int n;
    cout << "How many elements do you want to insert? ";
    cin >> n;

    cout << "Enter " << n << " elements:\n";
    for (int i = 0; i < n; i++) {
        int x;
        cin >> x;
        cout << "\nInserting " << x << "\n";
        if (!tree.insert(x)) {
            cout << "   " << x << " already exists, skipped\n";
            continue;
        }
        cout << "   Tree after insertion (and rebalancing):\n";
        tree.print();
    }

    int criterion;
    cout << "\nChoose criterion for top k:\n"
         << "  1. Maximum (k largest)\n"
         << "  2. Minimum (k smallest)\n"
         << "  3. Sum (sum of the k largest)\n"
         << "Choice: ";
    cin >> criterion;
    if (criterion < 1 || criterion > 3) {
        cout << "Invalid choice, using Maximum\n";
        criterion = 1;
    }

    int k;
    cout << "Enter k: ";
    cin >> k;
    if (k < 0) k = 0;
    if (k > tree.size()) {
        cout << "k is larger than the tree size, using k = " << tree.size() << "\n";
        k = tree.size();
    }

    // Query
    vector<int> top = tree.topK(k, criterion);
    string name = (criterion == 1) ? "maximum" : (criterion == 2) ? "minimum" : "sum";
    cout << "\nTop " << k << " elements (" << name << "): ";
    long long sum = 0;
    for (int x : top) {
        cout << x << " ";
        sum += x;
    }
    cout << "\n";
    if (criterion == 3) cout << "Sum of top " << k << " elements = " << sum << "\n";

    // Delete the top k elements one by one, printing the tree after each
    cout << "\nDeleting the top " << k << " elements\n";
    for (int x : top) {
        cout << "\nDeleting " << x << "\n";
        tree.remove(x);
        cout << "   Tree after deletion (and rebalancing):\n";
        tree.print();
    }

    cout << "\nFinal tree:\n";
    tree.print();
    return 0;
}
