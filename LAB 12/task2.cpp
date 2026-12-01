// Lab 12 - Task 2: Undirected graph using an adjacency list
// Builds the graph, prints the adjacency list, runs BFS and DFS from a
// user-chosen vertex and uses DFS to check whether the graph has a cycle.

#include <iostream>
#include <vector>
#include <queue>
using namespace std;

class Graph {
    int n;
    vector<vector<int>> adj;

    void dfsVisit(int u, vector<bool>& visited, vector<int>& order) {
        visited[u] = true;
        order.push_back(u);
        for (int v : adj[u])
            if (!visited[v]) dfsVisit(v, visited, order);
    }

    // In an undirected graph, reaching an already visited vertex that is not
    // the vertex we came from means there is a second path back: a cycle.
    bool hasCycleFrom(int u, int parent, vector<bool>& visited) {
        visited[u] = true;
        bool skippedParent = false;
        for (int v : adj[u]) {
            if (!visited[v]) {
                if (hasCycleFrom(v, u, visited)) return true;
            } else if (v == parent && !skippedParent) {
                skippedParent = true;           // the edge we arrived on
            } else {
                return true;                    // back edge (or parallel edge)
            }
        }
        return false;
    }

public:
    Graph(int vertices) : n(vertices), adj(vertices) {}

    int size() { return n; }

    void addEdge(int u, int v) {
        adj[u].push_back(v);
        if (u != v) adj[v].push_back(u);        // a self loop is stored once
    }

    void printAdjList() {
        cout << "\nAdjacency List:\n";
        for (int u = 0; u < n; u++) {
            cout << "  " << u << " -> ";
            if (adj[u].empty()) cout << "(none)";
            for (int i = 0; i < (int)adj[u].size(); i++) {
                if (i) cout << ", ";
                cout << adj[u][i];
            }
            cout << "\n";
        }
    }

    vector<int> bfs(int start) {
        vector<bool> visited(n, false);
        vector<int> order;
        queue<int> q;
        visited[start] = true;
        q.push(start);
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            order.push_back(u);
            for (int v : adj[u]) {
                if (!visited[v]) {
                    visited[v] = true;
                    q.push(v);
                }
            }
        }
        return order;
    }

    vector<int> dfs(int start) {
        vector<bool> visited(n, false);
        vector<int> order;
        dfsVisit(start, visited, order);
        return order;
    }

    // Runs DFS from every unvisited vertex so all components are checked
    bool hasCycle() {
        vector<bool> visited(n, false);
        for (int u = 0; u < n; u++)
            if (!visited[u] && hasCycleFrom(u, -1, visited)) return true;
        return false;
    }
};

void printOrder(const string& title, const vector<int>& order) {
    cout << title;
    for (int i = 0; i < (int)order.size(); i++) {
        if (i) cout << " -> ";
        cout << order[i];
    }
    cout << "\n";
}

int main() {
    int n, e;
    cout << "Enter number of vertices (N): ";
    cin >> n;
    while (n <= 0) {
        cout << "N must be positive, enter again: ";
        cin >> n;
    }
    cout << "Enter number of edges (E): ";
    cin >> e;

    Graph g(n);
    cout << "Enter " << e << " edges as pairs u v (0 to " << n - 1 << "):\n";
    for (int i = 0; i < e; i++) {
        int u, v;
        cin >> u >> v;
        if (u < 0 || u >= n || v < 0 || v >= n) {
            cout << "  Edge " << u << " " << v << " is invalid, enter it again: ";
            i--;
            continue;
        }
        g.addEdge(u, v);
    }

    g.printAdjList();

    int start;
    cout << "\nEnter starting vertex: ";
    cin >> start;
    while (start < 0 || start >= n) {
        cout << "Vertex must be between 0 and " << n - 1 << ", enter again: ";
        cin >> start;
    }

    printOrder("\nBFS traversal: ", g.bfs(start));
    printOrder("DFS traversal: ", g.dfs(start));

    if (g.hasCycle()) cout << "\nCycle Detected in Graph\n";
    else cout << "\nNo Cycle Found in Graph\n";

    return 0;
}
