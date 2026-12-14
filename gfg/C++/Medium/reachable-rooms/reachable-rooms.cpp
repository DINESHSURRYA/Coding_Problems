class Solution {
  public:
    int reachableRooms(int n, vector<vector<int>>& gates) {
        // 1-indexed graph for rooms 1..n
        vector<vector<int>> adj(n + 1), revAdj(n + 1);
        for (const auto& gate : gates) {
            int u = gate[0];
            int v = gate[1];
            adj[u].push_back(v);
            revAdj[v].push_back(u);
        }

        // Step 1: Standard DFS to compute finish order
        vector<bool> visited(n + 1, false);
        vector<int> finishOrder;
        finishOrder.reserve(n);

        auto dfs1 = [&](auto& self, int u) -> void {
            visited[u] = true;
            for (int v : adj[u]) {
                if (!visited[v]) {
                    self(self, v);
                }
            }
            finishOrder.push_back(u);
        };

        for (int i = 1; i <= n; ++i) {
            if (!visited[i]) {
                dfs1(dfs1, i);
            }
        }

        // Step 2: Assign each room to a Strongly Connected Component (SCC)
        vector<int> compId(n + 1, -1);
        vector<int> compSize;
        int compCount = 0;

        auto dfs2 = [&](auto& self, int u, int id) -> int {
            compId[u] = id;
            int sz = 1;
            for (int v : revAdj[u]) {
                if (compId[v] == -1) {
                    sz += self(self, v, id);
                }
            }
            return sz;
        };

        for (int i = n - 1; i >= 0; --i) {
            int node = finishOrder[i];
            if (compId[node] == -1) {
                int sz = dfs2(dfs2, node, compCount);
                compSize.push_back(sz);
                ++compCount;
            }
        }

        // Step 3: Build out-degree of each SCC in the condensed DAG
        vector<int> outDegree(compCount, 0);
        for (const auto& gate : gates) {
            int cu = compId[gate[0]];
            int cv = compId[gate[1]];
            if (cu != cv) {
                ++outDegree[cu];
            }
        }

        // A room is reachable from ALL other rooms if and only if:
        // 1. Its SCC is a sink in the condensed DAG (outDegree == 0), AND
        // 2. There is ONLY ONE sink SCC in the entire condensed DAG.
        int sinkCount = 0;
        int answer = 0;
        for (int c = 0; c < compCount; ++c) {
            if (outDegree[c] == 0) {
                ++sinkCount;
                answer = compSize[c];
            }
        }

        return sinkCount == 1 ? answer : 0;
    }
};