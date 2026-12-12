#include <bits/stdc++.h>
using namespace std;

void dijkstra(int V, vector<vector<pair<int,int>>>& adj, int src) {

    vector<int> dist(V, INT_MAX);

    priority_queue<
        pair<int,int>,
        vector<pair<int,int>>,
        greater<pair<int,int>>
    > pq;

    dist[src] = 0;
    pq.push({0, src});

    while (!pq.empty()) {

        int d = pq.top().first;
        int u = pq.top().second;
        pq.pop();

        if (d > dist[u])
            continue;

        for (auto it : adj[u]) {

            int v = it.first;
            int wt = it.second;

            if (dist[u] + wt < dist[v]) {

                dist[v] = dist[u] + wt;

                pq.push({dist[v], v});
            }
        }
    }

    cout << "Vertex  Distance\n";

    for (int i = 0; i < V; i++) {
        cout << i << "        ";

        if (dist[i] == INT_MAX)
            cout << "INF";
        else
            cout << dist[i];

        cout << endl;
    }
}

int main() {

    int V = 5;

    vector<vector<pair<int,int>>> adj(V);

    // Undirected weighted graph
    adj[0].push_back({1, 4});
    adj[0].push_back({2, 1});

    adj[1].push_back({0, 4});
    adj[1].push_back({2, 2});
    adj[1].push_back({3, 5});

    adj[2].push_back({0, 1});
    adj[2].push_back({1, 2});
    adj[2].push_back({3, 8});
    adj[2].push_back({4, 10});

    adj[3].push_back({1, 5});
    adj[3].push_back({2, 8});
    adj[3].push_back({4, 2});

    adj[4].push_back({2, 10});
    adj[4].push_back({3, 2});

    int src = 0;

    dijkstra(V, adj, src);

    return 0;
}