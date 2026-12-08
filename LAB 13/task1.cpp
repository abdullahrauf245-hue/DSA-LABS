// Lab 13 - Task 1: Minimum Spanning Tree using Prim's and Kruskal's algorithms
// The weighted undirected graph is stored as an adjacency list. Prim grows the
// tree from vertex 0 using a min priority queue, Kruskal sorts all edges and
// joins components with a disjoint set (union find). Both results are compared.

#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
using namespace std;

struct Edge {
    int u, v, w;
};

class Graph {
    int n;
    vector<vector<pair<int, int>>> adj;   // adj[u] = list of (neighbour, weight)
    vector<Edge> edges;                   // every edge once, used by Kruskal

    // Disjoint set helpers for Kruskal
    int findSet(vector<int>& parent, int x) {
        if (parent[x] != x) parent[x] = findSet(parent, parent[x]);   // path compression
        return parent[x];
    }

    bool unionSet(vector<int>& parent, vector<int>& rnk, int a, int b) {
        a = findSet(parent, a);
        b = findSet(parent, b);
        if (a == b) return false;          // same component, edge would make a cycle
        if (rnk[a] < rnk[b]) swap(a, b);
        parent[b] = a;
        if (rnk[a] == rnk[b]) rnk[a]++;
        return true;
    }

public:
    Graph(int vertices) : n(vertices), adj(vertices) {}

    void addEdge(int u, int v, int w) {
        adj[u].push_back({v, w});
        adj[v].push_back({u, w});
        edges.push_back({u, v, w});
    }

    void printAdjList() {
        cout << "\nAdjacency List (neighbour, weight):\n";
        for (int u = 0; u < n; u++) {
            cout << "  " << u << " -> ";
            if (adj[u].empty()) cout << "(none)";
            for (int i = 0; i < (int)adj[u].size(); i++) {
                if (i) cout << ", ";
                cout << "(" << adj[u][i].first << ", " << adj[u][i].second << ")";
            }
            cout << "\n";
        }
    }

    // Prim: start at vertex 0 and always take the cheapest edge that reaches
    // a vertex not yet in the tree.
    vector<Edge> prim(int& totalCost) {
        vector<bool> inTree(n, false);
        vector<Edge> mst;
        totalCost = 0;

        // (weight, (from, to)) ordered smallest weight first
        priority_queue<pair<int, pair<int, int>>,
                       vector<pair<int, pair<int, int>>>,
                       greater<pair<int, pair<int, int>>>> pq;

        inTree[0] = true;
        for (auto& p : adj[0]) pq.push({p.second, {0, p.first}});

        while (!pq.empty() && (int)mst.size() < n - 1) {
            int w = pq.top().first;
            int from = pq.top().second.first;
            int to = pq.top().second.second;
            pq.pop();
            if (inTree[to]) continue;      // both ends already in the tree

            inTree[to] = true;
            mst.push_back({from, to, w});
            totalCost += w;
            for (auto& p : adj[to])
                if (!inTree[p.first]) pq.push({p.second, {to, p.first}});
        }
        return mst;
    }

    // Kruskal: sort edges by weight and keep each one that joins two
    // different components.
    vector<Edge> kruskal(int& totalCost) {
        vector<Edge> sorted = edges;
        sort(sorted.begin(), sorted.end(), [](const Edge& a, const Edge& b) {
            return a.w < b.w;
        });

        vector<int> parent(n), rnk(n, 0);
        for (int i = 0; i < n; i++) parent[i] = i;

        vector<Edge> mst;
        totalCost = 0;
        for (const Edge& e : sorted) {
            if (unionSet(parent, rnk, e.u, e.v)) {
                mst.push_back(e);
                totalCost += e.w;
                if ((int)mst.size() == n - 1) break;
            }
        }
        return mst;
    }
};

void printMST(const string& title, const vector<Edge>& mst, int cost) {
    cout << "\n" << title << "\n";
    for (int i = 0; i < (int)mst.size(); i++)
        cout << "  " << i + 1 << ". " << mst[i].u << " - " << mst[i].v
             << "  (weight " << mst[i].w << ")\n";
    cout << "  Total cost: " << cost << "\n";
}

// Stores an edge with the smaller vertex first so (2,5) and (5,2) match
vector<Edge> normalise(vector<Edge> list) {
    for (Edge& e : list)
        if (e.u > e.v) swap(e.u, e.v);
    sort(list.begin(), list.end(), [](const Edge& a, const Edge& b) {
        if (a.u != b.u) return a.u < b.u;
        if (a.v != b.v) return a.v < b.v;
        return a.w < b.w;
    });
    return list;
}

bool sameEdgeSet(const vector<Edge>& a, const vector<Edge>& b) {
    vector<Edge> x = normalise(a), y = normalise(b);
    if (x.size() != y.size()) return false;
    for (int i = 0; i < (int)x.size(); i++)
        if (x[i].u != y[i].u || x[i].v != y[i].v || x[i].w != y[i].w) return false;
    return true;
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
    cout << "Enter " << e << " edges as u v weight (vertices 0 to " << n - 1 << "):\n";
    for (int i = 0; i < e; i++) {
        int u, v, w;
        cin >> u >> v >> w;
        if (u < 0 || u >= n || v < 0 || v >= n || u == v) {
            cout << "  Edge " << u << " " << v << " is invalid, enter it again: ";
            i--;
            continue;
        }
        g.addEdge(u, v, w);
    }

    g.printAdjList();

    int primCost, kruskalCost;
    vector<Edge> primMST = g.prim(primCost);
    vector<Edge> kruskalMST = g.kruskal(kruskalCost);

    if ((int)primMST.size() != n - 1) {
        cout << "\nThe graph is not connected, so no spanning tree exists.\n";
        return 0;
    }

    printMST("Prim's MST (edges in the order they were added, starting at 0):", primMST, primCost);
    printMST("Kruskal's MST (edges in the order they were chosen):", kruskalMST, kruskalCost);

    cout << "\nComparison:\n";
    if (primCost == kruskalCost)
        cout << "  MST cost is the SAME for both algorithms (" << primCost << ")\n";
    else
        cout << "  MST cost is DIFFERENT (Prim " << primCost << ", Kruskal " << kruskalCost << ")\n";

    if (sameEdgeSet(primMST, kruskalMST))
        cout << "  The set of edges is IDENTICAL\n";
    else
        cout << "  The set of edges is DIFFERENT (allowed when equal weights tie), but the cost matches\n";

    return 0;
}
