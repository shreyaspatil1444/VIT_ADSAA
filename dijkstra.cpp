#include<bits/stdc++.h>
using namespace std;

    vector<int> dijkstra(int V, vector<vector<int>> &edges, int src) {
        
        vector<vector<pair<int, int>>> adj(V);
        
        for(auto &e:edges) {
            int u = e[0];
            int v = e[1];
            int w = e[2];
            
            adj[u].push_back({v, w});
            adj[v].push_back({u, w});
        }
        
        vector<int> dist(V, INT_MAX);
        dist[src] = 0;
        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>>pq;
        
        pq.push({0, src});
        
        while(!pq.empty()) {
        int dis = pq.top().first;
        int node = pq.top().second;
        pq.pop();
            
        if(dis > dist[node]) continue;
            
        for(auto &it : adj[node]) {
            int adjNode = it.first;
            int edgeWeight = it.second;
            
            if(dis + edgeWeight < dist[adjNode]) {
                dist[adjNode] = dis + edgeWeight;
                pq.push({dist[adjNode], adjNode});
            }
        }
    }
        
    return dist;
}

int main() {
    vector<vector<int>> edges= {{0, 1, 4}, {0, 2, 8}, {1, 4, 6}, {2, 3, 2}, {3, 4, 10}};
    int V = edges.size();
    int src;
    cout << "Enter src: ";
    cin >> src;

    vector<int> dist = dijkstra(V, edges, src);

    int d;
    cout << "Enter distination: ";
    cin >> d;

    cout << "Shortest distance is : " << dist[d];

    return 0;
}
