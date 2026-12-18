class Solution {
  public:
    vector<int> shortestPath(vector<vector<vector<int>>> &adj, int src, int dest) {
        int V = static_cast<int>(adj.size());
        static constexpr long long INF = 1e18;

        // Run Dijkstra's algorithm BACKWARD from dest to src!
        // Knowing the exact shortest distance dist[u] from every node u to dest
        // lets us greedily walk forward from src to dest, picking the smallest-numbered
        // neighbor v that stays on a shortest path (w + dist[v] == dist[u]).
        vector<long long> dist(V + 1, INF);
        priority_queue<pair<long long, int>, vector<pair<long long, int>>, greater<pair<long long, int>>> pq;

        dist[dest] = 0;
        pq.push({0, dest});

        while (!pq.empty()) {
            auto [d, u] = pq.top();
            pq.pop();

            if (d > dist[u]) continue;

            for (const auto &edge : adj[u - 1]) {
                int v = edge[0];
                int w = edge[1];
                if (dist[u] + w < dist[v]) {
                    dist[v] = dist[u] + w;
                    pq.push({dist[v], v});
                }
            }
        }

        if (dist[src] == INF) {
            return {-1};
        }

        // Reconstruct the lexicographically smallest shortest path from src to dest
        vector<int> path;
        int curr = src;
        path.push_back(curr);

        while (curr != dest) {
            int bestNext = -1;
            for (const auto &edge : adj[curr - 1]) {
                int v = edge[0];
                int w = edge[1];
                if (dist[v] + w == dist[curr]) {
                    if (bestNext == -1 || v < bestNext) {
                        bestNext = v;
                    }
                }
            }
            curr = bestNext;
            path.push_back(curr);
        }

        return path;
    }
};