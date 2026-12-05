class Solution {
  public:
    int countSCC(vector<vector<int>> &adj) {
        int V = static_cast<int>(adj.size());
        vector<bool> visited(V, false);
        vector<int> finishOrder;
        finishOrder.reserve(V);

        // Step 1: Perform DFS on the original graph and record vertices by finish time
        auto dfs1 = [&](auto &self, int u) -> void {
            visited[u] = true;
            for (int v : adj[u]) {
                if (!visited[v]) {
                    self(self, v);
                }
            }
            finishOrder.push_back(u);
        };

        for (int i = 0; i < V; ++i) {
            if (!visited[i]) {
                dfs1(dfs1, i);
            }
        }

        // Step 2: Build the transpose (reversed) graph
        vector<vector<int>> revAdj(V);
        for (int u = 0; u < V; ++u) {
            for (int v : adj[u]) {
                revAdj[v].push_back(u);
            }
        }

        // Step 3: Process vertices in reverse finish order on the reversed graph
        fill(visited.begin(), visited.end(), false);
        auto dfs2 = [&](auto &self, int u) -> void {
            visited[u] = true;
            for (int v : revAdj[u]) {
                if (!visited[v]) {
                    self(self, v);
                }
            }
        };

        int sccCount = 0;
        for (int i = V - 1; i >= 0; --i) {
            int node = finishOrder[i];
            if (!visited[node]) {
                ++sccCount;
                dfs2(dfs2, node);
            }
        }

        return sccCount;
    }
};