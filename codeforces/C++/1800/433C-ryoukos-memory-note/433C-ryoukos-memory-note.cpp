#include <bits/stdc++.h>
using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n, m;
    cin >> n >> m;

    vector<int> a(m);
    vector<vector<int>> adj(n + 1);

    long long total = 0;

    for (int i = 0; i < m; i++) {
        cin >> a[i];

        if (i > 0) {
            int x = a[i - 1];
            int y = a[i];

            total += abs(x - y);

            if (x != y) {
                adj[x].push_back(y);
                adj[y].push_back(x);
            }
        }
    }

    long long maxGain = 0;

    for (int x = 1; x <= n; x++) {
        if (adj[x].empty()) {
            continue;
        }

        sort(adj[x].begin(), adj[x].end());

        int median = adj[x][adj[x].size() / 2];

        long long oldCost = 0;
        long long newCost = 0;

        for (int y : adj[x]) {
            oldCost += abs(x - y);
            newCost += abs(median - y);
        }

        maxGain = max(maxGain, oldCost - newCost);
    }

    cout << total - maxGain << '\n';

    return 0;
}