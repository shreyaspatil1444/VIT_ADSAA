#include<bits/stdc++.h>
using namespace std;

const int I = 1e9;

void floydWarshall(vector<vector<int>> &dist, int V) {

    for(int k=0; k<V; k++) {
        for(int i=0; i<V; i++) {
            for(int j=0; j<V; j++) {
                if(dist[i][k] < I && dist[k][j] < I) {
                    dist[i][j] = min(dist[i][j], dist[i][k] + dist[k][j]);
                }
            }
        }
    }

    for(int i=0; i<V; i++) {
        if(dist[i][i] < 0) {
            cout << "Negative cycle detected\n";
            return;
        }
    }

    cout << "Shortest distance matrix:\n";
    for(int i = 0; i < V; i++) {
        for(int j = 0; j < V; j++) {
            if(dist[i][j] == I)
                cout << "I ";
            else
                cout << dist[i][j] << " ";
        }
        cout << "\n";
    }
}

int main() {

    int V = 4;
    vector<vector<int>> dist = {
        {0,   5,  I, 10},
        {I, 0,   3,  I},
        {I, I, 0,   1},
        {I, I, I, 0}
    };
    // Directed
    floydWarshall(dist, V);

    return 0;
}
