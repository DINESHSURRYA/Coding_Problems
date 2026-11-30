class Solution {
  public:
    int countPaths(vector<vector<int>> &adj, int u, int v) {
        static constexpr int MOD = 1000000007;
        int V = static_cast<int>(adj.size());
        vector<int> memo(V, -1);

        auto dfs = [&](auto &self, int curr) -> int {
            if (curr == v) return 1;
            if (memo[curr] != -1) return memo[curr];

            long long ways = 0;
            for (int nextNode : adj[curr]) {
                ways += self(self, nextNode);
                if (ways >= MOD) ways -= MOD;
            }

            return memo[curr] = static_cast<int>(ways);
        };

        return dfs(dfs, u);
    }
};