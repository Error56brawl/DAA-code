
#include <iostream>
using namespace std;

#define V 4
#define INF 99999

void primsAlgoMST(int G[V][V], int s);
void printMST(int parent[], int G[V][V]);

int main()
{
   int G[V][V] = {
    {0, 4, 8, 6},
    {4, 0, 2, 5},
    {8, 2, 0, 3},
    {6, 5, 3, 0}
};

int s = 0;

    primsAlgoMST(G, s);

    return 0;
}

void primsAlgoMST(int G[V][V], int s)
{
    int key[V];
    int parent[V];
    bool setofVertices_MST[V];

    // Initialization
    for (int i = 0; i < V; i++)
    {
        key[i] = INF;
        parent[i] = -1;
        setofVertices_MST[i] = false;
    }

    key[s] = 0;

    // Repeat until all vertices are included
    for (int count = 0; count < V; count++)
    {
        int minKey = INF;
        int u = -1;

        // Find the vertex with minimum key
        // that is not yet in the MST
        for (int v = 0; v < V; v++)
        {
            if (!setofVertices_MST[v] && key[v] < minKey)
            {
                minKey = key[v];
                u = v;
            }
        }

        if (u == -1)
            break;

        // Include the selected vertex
        setofVertices_MST[u] = true;

        // Update adjacent vertices
        for (int v = 0; v < V; v++)
        {
            if (G[u][v] != 0 &&
                !setofVertices_MST[v] &&
                G[u][v] < key[v])
            {
                parent[v] = u;
                key[v] = G[u][v];
            }
        }
    }

    printMST(parent, G);
}

void printMST(int parent[], int G[V][V])
{
    int sumofMSTWeight = 0;

    cout << "Edge Pair\tWeight\n";

    for (int i = 0; i < V; i++)
    {
        if (parent[i] != -1)
        {
            cout << parent[i] << " - " << i
                 << "\t\t" << G[i][parent[i]] << "\n";

            sumofMSTWeight += G[i][parent[i]];
        }
    }

    cout << "Total Cost of MST: "
         << sumofMSTWeight << endl;
}
