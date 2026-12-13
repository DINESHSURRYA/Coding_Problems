class Solution {
  public:
    int longestCycle(vector<vector<int>>& adj) {
        int n = static_cast<int>(adj.size());
        // stepVisited[i] stores the step index when node i was visited in the current traversal,
        // or -1 if it was already processed in an earlier traversal (and leads to no new cycle).
        vector<int> stepVisited(n, -1);
        int longest = -1;

        for (int start = 0; start < n; ++start) {
            if (stepVisited[start] != -1) {
                continue;
            }

            // Map each node visited in *this* chain to its step index
            unordered_map<int, int> currentChain;
            int curr = start;
            int step = 0;

            while (curr != -1) {
                if (stepVisited[curr] != -1) {
                    // If we hit a node already seen in *this* chain, we found a cycle
                    auto it = currentChain.find(curr);
                    if (it != currentChain.end()) {
                        int cycleLen = step - it->second;
                        longest = max(longest, cycleLen);
                    }
                    // Otherwise we merged into an already-explored node/cycle, so stop
                    break;
                }

                stepVisited[curr] = step;
                currentChain[curr] = step;
                ++step;

                curr = adj[curr].empty() ? -1 : adj[curr][0];
            }
        }

        return longest;
    }
};