class Solution {
  public:
    int shortCycle(vector<vector<int>>& adj) {
        int V = static_cast<int>(adj.size());
        static constexpr int INF = 1e9;
        int ans = INF;

        for (int start = 0; start < V; ++start) {
            vector<int> dist(V, -1);
            vector<int> parent(V, -1);
            queue<int> q;

            dist[start] = 0;
            q.push(start);

            while (!q.empty()) {
                int curr = q.front();
                q.pop();

                // Pruning: any cycle discovered from this BFS will have length
                // greater than or equal to 2 * dist[curr], so if 2 * dist[curr] >= ans,
                // it cannot improve upon the current best answer.
                if (2 * dist[curr] >= ans) {
                    break;
                }

                for (int nxt : adj[curr]) {
                    if (dist[nxt] == -1) {
                        dist[nxt] = dist[curr] + 1;
                        parent[nxt] = curr;
                        q.push(nxt);
                    } else if (nxt != parent[curr]) {
                        // Found a cross/back edge closing a cycle of length dist[curr] + dist[nxt] + 1
                        ans = min(ans, dist[curr] + dist[nxt] + 1);
                    }
                }
            }
        }

        return ans == INF ? -1 : ans;
    }
};