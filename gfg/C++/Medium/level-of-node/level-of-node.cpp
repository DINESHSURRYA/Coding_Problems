class Solution {
  public:
    // Function to find the level of node X.
    int nodeLevel(vector<vector<int>>& adj, int x) {
        int V = static_cast<int>(adj.size());
        if (x == 0) {
            return 0;
        }

        vector<bool> visited(V, false);
        queue<pair<int, int>> q;

        visited[0] = true;
        q.push({0, 0}); // {node, level}

        while (!q.empty()) {
            auto [curr, level] = q.front();
            q.pop();

            for (int neighbor : adj[curr]) {
                if (!visited[neighbor]) {
                    if (neighbor == x) {
                        return level + 1;
                    }
                    visited[neighbor] = true;
                    q.push({neighbor, level + 1});
                }
            }
        }

        return -1;
    }
};