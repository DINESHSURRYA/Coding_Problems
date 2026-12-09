class Solution {
  public:
    int findMinCycle(vector<vector<vector<int>>> &adj) {
        int V = static_cast<int>(adj.size());
        static constexpr int INF = 1e9;
        int minCycle = INF;

        // Collect every undirected edge once (u < v)
        struct Edge {
            int u, v, w;
        };
        vector<Edge> edges;
        for (int u = 0; u < V; ++u) {
            for (const auto &entry : adj[u]) {
                int v = entry[0];
                int w = entry[1];
                if (u < v) {
                    edges.push_back({u, v, w});
                }
            }
        }

        // For each edge (u, v, w), temporarily remove it and find the shortest
        // path from u to v in the remaining graph using Dijkstra.
        for (const auto &e : edges) {
            vector<int> dist(V, INF);
            priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;

            dist[e.u] = 0;
            pq.push({0, e.u});

            while (!pq.empty()) {
                auto [d, curr] = pq.top();
                pq.pop();

                if (d > dist[curr]) continue;
                if (curr == e.v) break;

                for (const auto &entry : adj[curr]) {
                    int nxt = entry[0];
                    int weight = entry[1];

                    // Skip the removed edge between e.u and e.v
                    if ((curr == e.u && nxt == e.v) || (curr == e.v && nxt == e.u)) {
                        continue;
                    }

                    if (dist[curr] + weight < dist[nxt]) {
                        dist[nxt] = dist[curr] + weight;
                        pq.push({dist[nxt], nxt});
                    }
                }
            }

            if (dist[e.v] != INF) {
                minCycle = min(minCycle, dist[e.v] + e.w);
            }
        }

        return minCycle == INF ? -1 : minCycle;
    }
};