#include <iostream>
#include <vector>
#include <queue>
#include <utility>

using namespace std;

// Pair stores {weight, vertex}
typedef pair<int, int> pii;

int primMST(int V, vector<vector<pii>>& adj) {
    // Min-heap to always pick the edge with the smallest weight
    priority_queue<pii, vector<pii>, greater<pii>> pq;
    
    // Keep track of vertices already included in the MST
    vector<bool> inMST(V, false);
    
    int mstWeight = 0;

    // Start from vertex 0 with weight 0
    pq.push({0, 0});

    while (!pq.empty()) {
        int weight = pq.top().first;
        int u = pq.top().second;
        pq.pop();

        // Skip if the vertex is already part of the MST
        if (inMST[u]) continue;

        // Include vertex in MST and add its edge weight
        inMST[u] = true;
        mstWeight += weight;

        // Explore all adjacent vertices
        for (auto& edge : adj[u]) {
            int v = edge.first;
            int edgeWeight = edge.second;

            // If v is not in MST, push it to the priority queue
            if (!inMST[v]) {
                pq.push({edgeWeight, v});
            }
        }
    }

    return mstWeight;
}

int main() {
    int V = 4; // Number of vertices (0 to 3)
    vector<vector<pii>> adj(V);

    // Helper lambda to add undirected edges
    auto addEdge = [&](int u, int v, int w) {
        adj[u].push_back({v, w});
        adj[v].push_back({u, w});
    };

    // Sample Graph
    addEdge(0, 1, 10);
    addEdge(0, 2, 6);
    addEdge(0, 3, 5);
    addEdge(1, 3, 15);
    addEdge(2, 3, 4);

    cout << "Total Minimum Spanning Tree Weight: " << primMST(V, adj) << endl;

    return 0;
}
