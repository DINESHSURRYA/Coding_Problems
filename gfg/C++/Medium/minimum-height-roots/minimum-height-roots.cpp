class Solution {
  public:
    vector<int> minHeightRoot(vector<vector<int>>& adj) {
        int V = static_cast<int>(adj.size());
        if (V == 1) {
            return {0};
        }

        vector<int> degree(V, 0);
        queue<int> leaves;

        for (int i = 0; i < V; ++i) {
            degree[i] = static_cast<int>(adj[i].size());
            if (degree[i] == 1) {
                leaves.push(i);
            }
        }

        int remainingNodes = V;
        while (remainingNodes > 2) {
            int leafCount = static_cast<int>(leaves.size());
            remainingNodes -= leafCount;

            for (int i = 0; i < leafCount; ++i) {
                int leaf = leaves.front();
                leaves.pop();

                for (int neighbor : adj[leaf]) {
                    --degree[neighbor];
                    if (degree[neighbor] == 1) {
                        leaves.push(neighbor);
                    }
                }
            }
        }

        vector<int> ans;
        ans.reserve(leaves.size());
        while (!leaves.empty()) {
            ans.push_back(leaves.front());
            leaves.pop();
        }

        return ans;
    }
};