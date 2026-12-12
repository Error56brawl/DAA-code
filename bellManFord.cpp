#include <bits/stdc++.h>
using namespace std;

struct Edge {
    int u, v, wt;
};

void bellmanFord(int V, int E, vector<Edge>& edges, int src) {

    vector<int> dist(V, INT_MAX);

    dist[src] = 0;

    for (int i = 0; i < V - 1; i++) {

        for (auto edge : edges) {

            int u = edge.u;
            int v = edge.v;
            int wt = edge.wt;

            if (dist[u] != INT_MAX && dist[u] + wt < dist[v]) {
                dist[v] = dist[u] + wt;
            }
        }
    }

    for (auto edge : edges) {

        int u = edge.u;
        int v = edge.v;
        int wt = edge.wt;

        if (dist[u] != INT_MAX && dist[u] + wt < dist[v]) {
            cout << "Negative weight cycle detected!";
            return;
        }
    }

    cout << "Vertex\tDistance from Source\n";

    for (int i = 0; i < V; i++) {
        cout << i << "\t" << dist[i] << endl;
    }
}

int main() {

    int V = 5;
    int E = 8;

    vector<Edge> edges = {
        {0, 1, -1},
        {0, 2, 4},
        {1, 2, 3},
        {1, 3, 2},
        {1, 4, 2},
        {3, 2, 5},
        {3, 1, 1},
        {4, 3, -3}
    };

    int src = 0;

    bellmanFord(V, E, edges, src);

    return 0;
}