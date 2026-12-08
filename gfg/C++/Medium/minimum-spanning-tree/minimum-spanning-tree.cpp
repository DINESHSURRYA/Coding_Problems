class Solution {
  public:
    int primMST(vector<vector<vector<int>>> &adj) {
        int V = static_cast<int>(adj.size());
        vector<bool> inMST(V, false);

        // Min-heap storing {weight, vertex}
        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;
        pq.push({0, 0});

        int mstWeight = 0;
        int visitedCount = 0;

        while (!pq.empty() && visitedCount < V) {
            auto [weight, u] = pq.top();
            pq.pop();

            if (inMST[u]) continue;

            inMST[u] = true;
            mstWeight += weight;
            ++visitedCount;

            for (const auto &edge : adj[u]) {
                int v = edge[0];
                int w = edge[1];
                if (!inMST[v]) {
                    pq.push({w, v});
                }
            }
        }

        return mstWeight;
    }
};