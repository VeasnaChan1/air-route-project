#include <iostream>
#include <vector>
#include <unordered_map>
#include <queue>
#include <climits>
#include <algorithm>
using namespace std;

string toLowerCase(string s) {
    for (char &c : s) {
        c = tolower(c);
    }
    return s;
}

class Graph {
private:
    unordered_map<string, vector<pair<string, int>>> adj;

    void dfsAllPaths(
        string current,
        string destination,
        unordered_map<string, bool>& visited,
        vector<string>& path
    ) {
        visited[current] = true;
        path.push_back(current);

        if (current == destination) {
            for (int i = 0; i < path.size(); i++) {
                cout << path[i];
                if (i != path.size() - 1) cout << " -> ";
            }
            cout << endl;
        } else {
            for (auto e : adj[current]) {
                if (!visited[e.first]) {
                    dfsAllPaths(e.first, destination, visited, path);
                }
            }
        }

        path.pop_back();
        visited[current] = false;
    }

public:
    void addEdge(string u, string v, int w, bool directed) {
        u = toLowerCase(u);
        v = toLowerCase(v);

        adj[u].push_back({v, w});
        if (!directed) {
            adj[v].push_back({u, w});
        }
    }

    bool hasNode(string name) {
        name = toLowerCase(name);
        return adj.find(name) != adj.end();
    }

    void showAdjacencyList() {
        cout << "\n--- Adjacency List (Airline Routes) ---\n";
        for (auto node : adj) {
            cout << node.first << " : ";
            for (auto e : node.second) {
                cout << "(" << e.first << ", " << e.second << " km) ";
            }
            cout << endl;
        }
    }

    void shortestPath(string src, string dest) {
        src = toLowerCase(src);
        dest = toLowerCase(dest);

        unordered_map<string, int> dist;
        unordered_map<string, string> parent;

        for (auto n : adj) dist[n.first] = INT_MAX;

        priority_queue<pair<int,string>, vector<pair<int,string>>, greater<>> pq;

        dist[src] = 0;
        parent[src] = "NONE";
        pq.push({0, src});

        while (!pq.empty()) {
            string u = pq.top().second;
            pq.pop();

            for (auto e : adj[u]) {
                string v = e.first;
                int w = e.second;

                if (dist[u] + w < dist[v]) {
                    dist[v] = dist[u] + w;
                    parent[v] = u;
                    pq.push({dist[v], v});
                }
            }
        }

        if (dist[dest] == INT_MAX) {
            cout << "\nNo route found.\n";
            return;
        }

        vector<string> path;
        for (string cur = dest; cur != "NONE"; cur = parent[cur]) {
            path.push_back(cur);
        }
        reverse(path.begin(), path.end());

        cout << "\nShortest route:\n";
        for (int i = 0; i < path.size(); i++) {
            cout << path[i];
            if (i != path.size() - 1) cout << " -> ";
        }
        cout << "\nTotal distance: " << dist[dest] << " km\n";
    }

    void showAllPaths(string src, string dest) {
        src = toLowerCase(src);
        dest = toLowerCase(dest);

        unordered_map<string, bool> visited;
        vector<string> path;

        cout << "\nAll possible routes from " << src << " to " << dest << ":\n";
        dfsAllPaths(src, dest, visited, path);
    }
};
