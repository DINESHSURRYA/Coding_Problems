#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>

using namespace std;

const int INF = 1e9;

struct Edge {
    int to;
    int z; // 1 if working, 0 if broken
    int id;
};

struct Node {
    int u;
    int dist;
    int working_count;
    
    bool operator>(const Node& other) const {
        if (dist != other.dist)
            return dist > other.dist;
        return working_count < other.working_count; // Maximize working edges for same distance
    }
};

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n, m;
    if (!(cin >> n >> m)) return 0;

    vector<vector<Edge>> adj(n + 1);
    vector<pair<pair<int, int>, int>> edges(m);

    for (int i = 0; i < m; ++i) {
        int u, v, z;
        cin >> u >> v >> z;
        adj[u].push_back({v, z, i});
        adj[v].push_back({u, z, i});
        edges[i] = {{u, v}, z};
    }

    vector<int> dist(n + 1, INF);
    vector<int> max_working(n + 1, -1);
    vector<int> parent_node(n + 1, -1);
    vector<int> parent_edge(n + 1, -1);

    priority_queue<Node, vector<Node>, greater<Node>> pq;

    dist[1] = 0;
    max_working[1] = 0;
    pq.push({1, 0, 0});

    while (!pq.empty()) {
        Node curr = pq.top();
        pq.pop();

        int u = curr.u;
        int d = curr.dist;
        int w = curr.working_count;

        if (d > dist[u] || w < max_working[u]) continue;

        for (auto& edge : adj[u]) {
            int v = edge.to;
            int z = edge.z;
            int id = edge.id;

            int nd = dist[u] + 1;
            int nw = max_working[u] + z;

            if (nd < dist[v] || (nd == dist[v] && nw > max_working[v])) {
                dist[v] = nd;
                max_working[v] = nw;
                parent_node[v] = u;
                parent_edge[v] = id;
                pq.push({v, dist[v], max_working[v]});
            }
        }
    }

    // Reconstruct path from n to 1
    vector<bool> in_shortest_path(m, false);
    int curr = n;
    while (curr != 1) {
        int e_id = parent_edge[curr];
        in_shortest_path[e_id] = true;
        curr = parent_node[curr];
    }

    // Determine actions:
    // 1. Edges on the shortest path that are currently broken (z == 0) need to be repaired.
    // 2. Edges NOT on the shortest path that are currently working (z == 1) need to be removed.
    vector<pair<pair<int, int>, int>> operations;

    for (int i = 0; i < m; ++i) {
        int u = edges[i].first.first;
        int v = edges[i].first.second;
        int z = edges[i].second;

        if (in_shortest_path[i]) {
            if (z == 0) {
                operations.push_back({{u, v}, 1}); // Repair broken edge on path
            }
        } else {
            if (z == 1) {
                operations.push_back({{u, v}, 0}); // Remove working edge not on path
            }
        }
    }

    cout << operations.size() << "\n";
    for (auto& op : operations) {
        cout << op.first.first << " " << op.first.second << " " << op.second << "\n";
    }

    return 0;
}