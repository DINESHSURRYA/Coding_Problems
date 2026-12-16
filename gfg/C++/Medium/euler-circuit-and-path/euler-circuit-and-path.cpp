class Solution {
  public:
    int isEulerCircuit(vector<vector<int>>& adj) {
        int V = static_cast<int>(adj.size());

        // Find a starting vertex with at least one edge
        int start = -1;
        for (int i = 0; i < V; ++i) {
            if (!adj[i].empty()) {
                start = i;
                break;
            }
        }

        // A graph with no edges trivially has an Eulerian Circuit
        if (start == -1) {
            return 2;
        }

        // Check that all vertices with non-zero degree belong to a single connected component
        vector<bool> visited(V, false);
        queue<int> q;
        visited[start] = true;
        q.push(start);

        while (!q.empty()) {
            int curr = q.front();
            q.pop();

            for (int neighbor : adj[curr]) {
                if (!visited[neighbor]) {
                    visited[neighbor] = true;
                    q.push(neighbor);
                }
            }
        }

        int oddDegreeCount = 0;
        for (int i = 0; i < V; ++i) {
            if (!adj[i].empty() && !visited[i]) {
                return 0; // Disconnected edges -> neither Eulerian Path nor Circuit
            }
            if (adj[i].size() % 2 != 0) {
                ++oddDegreeCount;
            }
        }

        if (oddDegreeCount == 0) {
            return 2; // Eulerian Circuit
        }
        if (oddDegreeCount == 2) {
            return 1; // Eulerian Path (not a Circuit)
        }
        return 0;     // Neither
    }
};