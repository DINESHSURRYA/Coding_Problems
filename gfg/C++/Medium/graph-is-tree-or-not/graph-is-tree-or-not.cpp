class Solution {
  public:
    bool isTree(int V, vector<vector<int>> &edges) {
        // A tree with V vertices must have exactly V - 1 edges.
        // This also immediately rules out disconnected graphs with too few edges
        // and graphs with extra edges, multiple edges, or self-loops combined with connectivity.
        if (static_cast<int>(edges.size()) != V - 1) {
            return false;
        }

        // Disjoint Set Union (Union-Find) to check for cycles (including self-loops
        // and multiple edges) and verify that all vertices form a single component.
        vector<int> parent(V);
        iota(parent.begin(), parent.end(), 0);
        vector<int> rank(V, 0);

        auto findRoot = [&](int x) -> int {
            while (parent[x] != x) {
                parent[x] = parent[parent[x]]; // Path halving
                x = parent[x];
            }
            return x;
        };

        for (const auto &edge : edges) {
            int u = edge[0];
            int v = edge[1];

            int rootU = findRoot(u);
            int rootV = findRoot(v);

            // Self-loop, multiple edge, or cycle detected
            if (rootU == rootV) {
                return false;
            }

            // Union by rank
            if (rank[rootU] < rank[rootV]) {
                parent[rootU] = rootV;
            } else if (rank[rootU] > rank[rootV]) {
                parent[rootV] = rootU;
            } else {
                parent[rootV] = rootU;
                ++rank[rootU];
            }
        }

        // Having exactly V - 1 edges with zero cycles guarantees 1 connected component
        return true;
    }
};