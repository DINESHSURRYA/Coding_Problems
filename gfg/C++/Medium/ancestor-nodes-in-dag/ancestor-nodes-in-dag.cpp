class Solution {
  public:
    vector<vector<int>> findAncestors(vector<vector<int>> &adj) {
        int V = static_cast<int>(adj.size());
        vector<vector<int>> ancestors(V);

        // Run BFS/DFS starting from each node u in increasing order (0 to V - 1).
        // Because u is processed in ascending order, every reachable node v will
        // naturally have u appended to ancestors[v] in sorted order.
        for (int u = 0; u < V; ++u) {
            vector<bool> visited(V, false);
            queue<int> q;

            visited[u] = true;
            q.push(u);

            while (!q.empty()) {
                int curr = q.front();
                q.pop();

                for (int nextNode : adj[curr]) {
                    if (!visited[nextNode]) {
                        visited[nextNode] = true;
                        ancestors[nextNode].push_back(u);
                        q.push(nextNode);
                    }
                }
            }
        }

        return ancestors;
    }
};