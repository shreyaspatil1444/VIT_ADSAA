#include <iostream>
#include <vector>
#include <climits>
#include <queue>
#include <algorithm>

using namespace std;

struct Edge { int to, weight; };
struct FullEdge { int u, v, w; };

// --- 1. DIJKSTRA ---
void runDijkstra() {
    int V, E, src, dest;
    cout << "\n--- Dijkstra (Positive Weights Only) ---" << endl;
    cout << "Enter total number of Nodes: "; cin >> V;
    cout << "Enter total number of Edges: "; cin >> E;
    
    vector<vector<Edge>> adj(V + 1);
    cout << "Enter each edge as: [Source] [Destination] [Weight]" << endl;
    for (int i = 0; i < E; i++) {
        int u, v, w;
        cout << "Edge " << i + 1 << ": "; cin >> u >> v >> w;
        if (w < 0) { 
            cout << ">> Error: Negative weight detected. Dijkstra aborted." << endl; 
            return; 
        }
        adj[u].push_back({v, w});
    }

    cout << "Enter Start Node: "; cin >> src;
    cout << "Enter End Node: "; cin >> dest;

    vector<long long> dist(V + 1, INT_MAX);
    dist[src] = 0;
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;
    pq.push({0, src});

    while (!pq.empty()) {
        int d = pq.top().first;
        int u = pq.top().second;
        pq.pop();
        if (d > dist[u]) continue;
        for (auto &edge : adj[u]) {
            if (dist[u] + edge.weight < dist[edge.to]) {
                dist[edge.to] = dist[u] + edge.weight;
                pq.push({(int)dist[edge.to], edge.to});
            }
        }
    }
    cout << ">> Shortest Cost from " << src << " to " << dest << ": " 
         << (dist[dest] == INT_MAX ? -1 : (int)dist[dest]) << endl;
}

// --- 2. BELLMAN-FORD ---
void runBellmanFord() {
    int V, E, src, dest;
    cout << "\n--- Bellman-Ford (Detects Negative Cycles) ---" << endl;
    cout << "Enter Nodes: "; cin >> V;
    cout << "Enter Edges: "; cin >> E;

    vector<FullEdge> edges;
    cout << "Enter edges as: [Source] [Destination] [Weight]" << endl;
    for (int i = 0; i < E; i++) {
        int u, v, w;
        cout << "Edge " << i + 1 << ": "; cin >> u >> v >> w;
        edges.push_back({u, v, w});
    }

    cout << "Enter Start Node: "; cin >> src;
    cout << "Enter End Node: "; cin >> dest;

    vector<long long> dist(V + 1, INT_MAX);
    dist[src] = 0;

    for (int i = 1; i <= V; i++) {
        bool updated = false;
        for (auto &e : edges) {
            if (dist[e.u] != INT_MAX && dist[e.u] + e.w < dist[e.v]) {
                dist[e.v] = dist[e.u] + e.w;
                updated = true;
                if (i == V) { 
                    cout << ">> ALERT: Negative Cycle detected at Iteration " << V << "!" << endl;
                    return;
                }
            }
        }
        if (!updated) break;
    }
    cout << ">> Shortest Cost from " << src << " to " << dest << ": " 
         << (dist[dest] == INT_MAX ? -1 : (int)dist[dest]) << endl;
}

// --- 3. FLOYD-WARSHALL ---
void runFloydWarshall() {
    int V, E, src, dest;
    cout << "\n--- Floyd-Warshall (All-Pairs Shortest Path) ---" << endl;
    cout << "Enter Nodes: "; cin >> V;
    cout << "Enter Edges: "; cin >> E;

    vector<vector<long long>> dist(V + 1, vector<long long>(V + 1, INT_MAX));
    for (int i = 1; i <= V; i++) dist[i][i] = 0;

    cout << "Enter edges as: [Source] [Destination] [Weight]" << endl;
    for (int i = 0; i < E; i++) {
        int u, v, w;
        cout << "Edge " << i + 1 << ": "; cin >> u >> v >> w;
        if (dist[u][v] > w) dist[u][v] = w;
    }

    for (int k = 1; k <= V; k++) {
        for (int i = 1; i <= V; i++) {
            for (int j = 1; j <= V; j++) {
                if (dist[i][k] != INT_MAX && dist[k][j] != INT_MAX)
                    dist[i][j] = min(dist[i][j], dist[i][k] + dist[k][j]);
            }
        }
    }

    for (int i = 1; i <= V; i++) {
        if (dist[i][i] < 0) {
            cout << ">> ALERT: Negative Cycle detected (Node " << i << " is part of it)!" << endl;
            return;
        }
    }

    cout << "Enter Start Node: "; cin >> src;
    cout << "Enter End Node: "; cin >> dest;
    cout << ">> Shortest Cost from " << src << " to " << dest << ": " 
         << (dist[src][dest] == INT_MAX ? -1 : (int)dist[src][dest]) << endl;
}

int main() {
    int choice;
    while (true) {
        cout << "\n   CAB ROUTING ALGORITHMS";
        cout << "\n1. Dijkstra";
        cout << "\n2. Bellman-Ford";
        cout << "\n3. Floyd-Warshall";
        cout << "\n4. Exit";
        cout << "\nSelect choice:";
        cin >> choice;

        switch (choice) {
            case 1: runDijkstra(); break;
            case 2: runBellmanFord(); break;
            case 3: runFloydWarshall(); break;
            case 4: cout << "Exiting" << endl; return 0;
            default: cout << "Invalid Selection" << endl;
        }
    }
}