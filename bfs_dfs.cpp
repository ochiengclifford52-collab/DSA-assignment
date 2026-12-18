#include <iostream>
#include <vector>
#include <queue>
using namespace std;

void BFS(const vector<vector<int>>& graph, int start) {
    int n = static_cast<int>(graph.size());
    vector<bool> visited(n, false);
    queue<int> q;

    visited[start] = true;
    q.push(start);

    cout << "BFS traversal: ";
    while (!q.empty()) {
        int vertex = q.front();
        q.pop();
        cout << vertex << " ";

        for (int neighbour : graph[vertex]) {
            if (!visited[neighbour]) {
                visited[neighbour] = true;
                q.push(neighbour);
            }
        }
    }
    cout << "\\n";
}

void DFSVisit(const vector<vector<int>>& graph,
              int vertex, vector<bool>& visited) {
    visited[vertex] = true;
    cout << vertex << " ";

    for (int neighbour : graph[vertex]) {
        if (!visited[neighbour])
            DFSVisit(graph, neighbour, visited);
    }
}

void DFS(const vector<vector<int>>& graph, int start) {
    vector<bool> visited(graph.size(), false);
    cout << "DFS traversal: ";
    DFSVisit(graph, start, visited);
    cout << "\\n";
}

int main() {
    int vertices, edges;
    cout << "Enter number of vertices (labelled 0 to V-1): ";
    if (!(cin >> vertices) || vertices <= 0) {
        cerr << "Number of vertices must be positive.\\n";
        return 1;
    }

    cout << "Enter number of edges: ";
    if (!(cin >> edges) || edges < 0) {
        cerr << "Invalid number of edges.\\n";
        return 1;
    }

    vector<vector<int>> graph(vertices);
    cout << "Enter each edge as: source destination\\n";

    for (int i = 0; i < edges; ++i) {
        int u, v;
        if (!(cin >> u >> v) || u < 0 || u >= vertices ||
            v < 0 || v >= vertices) {
            cerr << "Invalid edge. Use vertex labels from 0 to "
                 << vertices - 1 << ".\\n";
            return 1;
        }

        // Undirected graph. For a directed graph, remove the next line.
        graph[u].push_back(v);
        graph[v].push_back(u);
    }

    int start;
    cout << "Enter starting vertex: ";
    if (!(cin >> start) || start < 0 || start >= vertices) {
        cerr << "Invalid starting vertex.\\n";
        return 1;
    }

    BFS(graph, start);
    DFS(graph, start);
    return 0;
}
