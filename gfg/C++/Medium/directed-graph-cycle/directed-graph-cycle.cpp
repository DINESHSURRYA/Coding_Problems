class Solution {
  public:
    bool isCyclic(vector<vector<int>> &adj) {
        int V = static_cast<int>(adj.size());
        // 0 = unvisited, 1 = visiting (in current recursion stack), 2 = visited
        vector<int> state(V, 0);

        auto dfs = [&](auto &self, int node) -> bool {
            state[node] = 1;

            for (int neighbor : adj[node]) {
                if (state[neighbor] == 1) {
                    return true; // Back-edge found -> cycle exists
                }
                if (state[neighbor] == 0) {
                    if (self(self, neighbor)) {
                        return true;
                    }
                }
            }

            state[node] = 2;
            return false;
        };

        for (int i = 0; i < V; ++i) {
            if (state[i] == 0) {
                if (dfs(dfs, i)) {
                    return true;
                }
            }
        }

        return false;
    }
};