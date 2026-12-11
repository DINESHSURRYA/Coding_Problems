class Solution {
  public:
    int diameter(vector<vector<int>>& adj) {
        int V = static_cast<int>(adj.size());

        // Returns {farthestNode, distanceFromStart} using BFS
        auto bfs = [&](int start) -> pair<int, int> {
            vector<int> dist(V, -1);
            queue<int> q;

            dist[start] = 0;
            q.push(start);

            int farthestNode = start;
            int maxDist = 0;

            while (!q.empty()) {
                int curr = q.front();
                q.pop();

                if (dist[curr] > maxDist) {
                    maxDist = dist[curr];
                    farthestNode = curr;
                }

                for (int nxt : adj[curr]) {
                    if (dist[nxt] == -1) {
                        dist[nxt] = dist[curr] + 1;
                        q.push(nxt);
                    }
                }
            }

            return {farthestNode, maxDist};
        };

        // 1. Find one endpoint of a longest path starting from node 0
        auto [u, _] = bfs(0);

        // 2. Find the farthest node from u; its distance is the tree diameter
        auto [v, dia] = bfs(u);

        return dia;
    }
};