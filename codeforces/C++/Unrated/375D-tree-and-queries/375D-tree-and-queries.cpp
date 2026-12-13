
#include <bits/stdc++.h>
using namespace std;

#define FAST ios::sync_with_stdio(false); cin.tie(nullptr);

const int N = 100005;

int n, m;
int color[N];

vector<int> adj[N];
vector<pair<int, int>> queries[N];

int tin[N], tout[N], euler[N], timer = 0;
int sz[N], heavy[N];

int cnt[N];
int bit[N];
int ans[N];

void update(int i, int val) {
    for (; i <= n; i += i & -i) {
        bit[i] += val;
    }
}

int query(int i) {
    int res = 0;
    for (; i > 0; i -= i & -i) {
        res += bit[i];
    }
    return res;
}

void addColor(int c, int delta) {
    int old = cnt[c];

    if (old > 0) update(old, -1);

    cnt[c] += delta;

    if (cnt[c] > 0) update(cnt[c], 1);
}

void dfs(int u, int p) {
    tin[u] = ++timer;
    euler[timer] = u;
    sz[u] = 1;

    for (int v : adj[u]) {
        if (v == p) continue;

        dfs(v, u);
        sz[u] += sz[v];

        if (heavy[u] == 0 || sz[v] > sz[heavy[u]]) {
            heavy[u] = v;
        }
    }

    tout[u] = timer;
}

void sack(int u, int p, bool keep) {
    for (int v : adj[u]) {
        if (v == p || v == heavy[u]) continue;
        sack(v, u, false);
    }

    if (heavy[u]) {
        sack(heavy[u], u, true);
    }

    addColor(color[u], 1);

    for (int v : adj[u]) {
        if (v == p || v == heavy[u]) continue;

        for (int i = tin[v]; i <= tout[v]; i++) {
            addColor(color[euler[i]], 1);
        }
    }

    for (auto [k, id] : queries[u]) {
        if (k > n) {
            ans[id] = 0;
        } else {
            ans[id] = query(n) - query(k - 1);
        }
    }

    if (!keep) {
        for (int i = tin[u]; i <= tout[u]; i++) {
            addColor(color[euler[i]], -1);
        }
    }
}

int main() {
    FAST

    cin >> n >> m;

    for (int i = 1; i <= n; i++) {
        cin >> color[i];
    }

    for (int i = 1; i < n; i++) {
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    for (int i = 1; i <= m; i++) {
        int v, k;
        cin >> v >> k;
        queries[v].push_back({k, i});
    }

    dfs(1, 0);
    sack(1, 0, true);

    for (int i = 1; i <= m; i++) {
        cout << ans[i] << '\n';
    }

    return 0;
}
