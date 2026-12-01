#include <iostream>
#include <vector>
#include <queue>
using namespace std;
class Graph
{
private:
    int vertices;
    vector<vector<int>> adj;

public:
    // Constructor
    Graph(int v)
    {
        vertices = v;
        adj.resize(vertices);
    }

    // Adding an undirected edge
    void addEdge(int u, int v)
    {
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    // Displaying adjacency list
    void displayGraph()
    {
        cout << "\nAdjacency List:\n";

        for (int i = 0; i < vertices; i++)
        {
            cout << i << " -> ";

            for (int j = 0; j < adj[i].size(); j++)
            {
                cout << adj[i][j] << " ";
            }

            cout << endl;
        }
    }

    // Breadth First Search
    void BFS(int start)
    {
        vector<bool> visited(vertices, false);
        queue<int> q;
        visited[start] = true;
        q.push(start);
        cout << "\nBFS Traversal: ";

        while (!q.empty())
        {
            int current = q.front();
            q.pop();
            cout << current << " ";
            for (int i = 0; i < adj[current].size(); i++)
            {
                int neighbour = adj[current][i];

                if (!visited[neighbour])
                {
                    visited[neighbour] = true;
                    q.push(neighbour);
                }
            }
        }
        cout << endl;
    }

    // DFS Helper Function
    void DFSHelper(int current, vector<bool>& visited)
    {
        visited[current] = true;
        cout << current << " ";
        for (int i = 0; i < adj[current].size(); i++)
        {
            int neighbour = adj[current][i];
            if (!visited[neighbour])
            {
                DFSHelper(neighbour, visited);
            }
        }
    }

    // Depth First Search
    void DFS(int start)
    {
        vector<bool> visited(vertices, false);

        cout << "\nDFS Traversal: ";

        DFSHelper(start, visited);

        cout << endl;
    }

    // Cycle Detection Helper Function
    bool detectCycleHelper(int current, int parent, vector<bool>& visited)
    {
        visited[current] = true;

        for (int i = 0; i < adj[current].size(); i++)
        {
            int neighbour = adj[current][i];

            if (!visited[neighbour])
            {
                if (detectCycleHelper(neighbour, current, visited))
                    return true;
            }
            else if (neighbour != parent)
            {
                return true;
            }
        }

        return false;
    }

    // Detect cycle in the entire graph
    bool hasCycle()
    {
        vector<bool> visited(vertices, false);

        for (int i = 0; i < vertices; i++)
        {
            if (!visited[i])
            {
                if (detectCycleHelper(i, -1, visited))
                    return true;
            }
        }

        return false;
    }
};

// Main Function
int main()
{
    int V, E;
    cout << "_________GRAPH IMPLEMENTATION_______\n";
    // Get number of vertices and edges
    cout << "\nEnter number of vertices: ";
    cin >> V;

    cout << "Enter number of edges: ";
    cin >> E;

    if (V <= 0 || E < 0)
    {
        cout << "Invalid graph dimensions!\n";
        return 0;
    }

    Graph g(V);
    // Input edges
    cout << "\nEnter edges (u v):\n";

    for (int i = 0; i < E; i++)
    {
        int u, v;

        cout << "Edge " << i + 1 << ": ";
        cin >> u >> v;

        if (u < 0 || u >= V || v < 0 || v >= V)
        {
            cout << "Invalid vertex! Enter this edge again.\n";
            i--;
            continue;
        }

        g.addEdge(u, v);
    }
    // Display graph
    g.displayGraph();

    // Get starting vertex
    int start;

    cout << "\nEnter starting vertex: ";
    cin >> start;

    if (start < 0 || start >= V)
    {
        cout << "Invalid starting vertex!\n";
        return 0;
    }

    // Performing BFS
    g.BFS(start);

    // Performing DFS
    g.DFS(start);

    // Detect cycle
    cout << "\n_______CYCLE DETECTION______\n";

    if (g.hasCycle())
    {
        cout << "Cycle Detected in Graph\n";
    }
    else
    {
        cout << "No Cycle Found in Graph\n";
    }

    return 0;
}