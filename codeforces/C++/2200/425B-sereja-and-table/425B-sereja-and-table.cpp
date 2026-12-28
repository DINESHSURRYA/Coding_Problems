#include <bits/stdc++.h>
using namespace std;

#define FAST ios::sync_with_stdio(false); cin.tie(nullptr);

const int INF = 1e9;

int n, m;
vector<int> adj[3005];
int dist[4][3005];

void bfs(int src, int id) {
    fill(dist[id], dist[id] + n + 1, INF);

    queue<int> q;
    q.push(src);
    dist[id][src] = 0;

    while (!q.empty()) {
        int u = q.front();
        q.pop();

        for (int v : adj[u]) {
            if (dist[id][v] == INF) {
                dist[id][v] = dist[id][u] + 1;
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

    bfs(s1, 0);
    bfs(t1, 1);
    bfs(s2, 2);
    bfs(t2, 3);

    if (dist[0][t1] > l1 || dist[2][t2] > l2) {
        cout << -1 << '\n';
        return 0;
    }

    int ans = dist[0][t1] + dist[2][t2];

    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {

            int d1 = dist[0][i] + dist[1][j];
            int d2 = dist[2][i] + dist[3][j];
            int d3 = dist[0][i] + dist[2][j] + dist[1][j];

            if (d1 <= l1 && d2 <= l2) {
                ans = min(ans,
                    dist[0][i] + dist[2][i] +
                    dist[1][j] +
                    min(dist[3][j], dist[3][i]));
            }

            d1 = dist[0][i] + dist[2][j] + dist[1][j];
            d2 = dist[2][i] + dist[0][j] + dist[3][j];

            if (d1 <= l1 && d2 <= l2) {
                ans = min(ans,
                    dist[0][i] + dist[2][j] +
                    dist[1][j] + dist[3][i]);
            }
        }
    }

    cout << m - ans << '\n';

    return 0;
}