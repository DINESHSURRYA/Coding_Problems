class Solution {
  public:
    int findCheapestCost(int V, vector<vector<int>>& edges, int src, int dst, int k) {
        static constexpr int INF = 1e9;
        vector<int> dist(V, INF);
        dist[src] = 0;

        // At most k intermediate nodes means at most (k + 1) edges.
        for (int step = 0; step <= k; ++step) {
            vector<int> nextDist = dist;
            bool updated = false;

            for (const auto& edge : edges) {
                int u = edge[0];
                int v = edge[1];
                int w = edge[2];

                if (dist[u] != INF && dist[u] + w < nextDist[v]) {
                    nextDist[v] = dist[u] + w;
                    updated = true;
                }
            }

            dist = move(nextDist);
            if (!updated) break;
        }

        return dist[dst] == INF ? -1 : dist[dst];
    }
};