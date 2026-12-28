#include <bits/stdc++.h>
using namespace std;

#define FAST ios::sync_with_stdio(false); cin.tie(nullptr);

const int INF = 1e9;

int n, m;
vector<int> adj[3005];
int d[3005][3005];

void bfs(int src) {
    queue<int> q;

    for (int i = 1; i <= n; i++)
        d[src][i] = INF;

    d[src][src] = 0;
    q.push(src);

    while (!q.empty()) {
        int u = q.front();
        q.pop();

        for (int v : adj[u]) {
            if (d[src][v] == INF) {
                d[src][v] = d[src][u] + 1;
                q.push(v);
            }
        }
    }
}

int main() {
    FAST

    cin >> n >> m;

    for (int i = 0; i < m; i++) {
        int u, v;
        cin >> u >> v;

        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    int s1, t1, l1;
    int s2, t2, l2;

    cin >> s1 >> t1 >> l1;
    cin >> s2 >> t2 >> l2;

    for (int i = 1; i <= n; i++) {
        bfs(i);
    }

    if (d[s1][t1] > l1 || d[s2][t2] > l2) {
        cout << -1 << '\n';
        return 0;
    }

    int ans = d[s1][t1] + d[s2][t2];

    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {

            int shared = d[i][j];

            // Both routes use the shared segment
            // in the same direction.

            int p1 = d[s1][i] + shared + d[j][t1];
            int p2 = d[s2][i] + shared + d[j][t2];

            if (p1 <= l1 && p2 <= l2) {
                ans = min(ans, p1 + p2 - shared);
            }

            // Both routes use the shared segment
            // in opposite directions.

            p1 = d[s1][i] + shared + d[j][t1];
            p2 = d[s2][j] + shared + d[i][t2];

            if (p1 <= l1 && p2 <= l2) {
                ans = min(ans, p1 + p2 - shared);
            }
        }
    }

    cout << m - ans << '\n';

    return 0;
}