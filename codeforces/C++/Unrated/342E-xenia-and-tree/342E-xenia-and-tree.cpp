
#include <bits/stdc++.h>
using namespace std;

#define FAST ios::sync_with_stdio(false); cin.tie(nullptr);

const int N = 100005;
const int INF = 1e9;

int n, m;
vector<int> adj[N];

int subtree[N];
bool removed[N];

vector<pair<int, int>> paths[N];
int best[N];

int getSize(int u, int p) {
    subtree[u] = 1;

    for (int v : adj[u]) {
        if (v == p || removed[v]) continue;
        subtree[u] += getSize(v, u);
    }

    return subtree[u];
}

int getCentroid(int u, int p, int total) {
    for (int v : adj[u]) {
        if (v == p || removed[v]) continue;

        if (subtree[v] > total / 2) {
            return getCentroid(v, u, total);
        }
    }

    return u;
}

void addPaths(int u, int p, int centroid, int dist) {
    paths[u].push_back({centroid, dist});

    for (int v : adj[u]) {
        if (v == p || removed[v]) continue;
        addPaths(v, u, centroid, dist + 1);
    }
}

void build(int entry) {
    int total = getSize(entry, -1);
    int centroid = getCentroid(entry, -1, total);

    addPaths(centroid, -1, centroid, 0);

    removed[centroid] = true;

    for (int v : adj[centroid]) {
        if (!removed[v]) {
            build(v);
        }
    }
}

void paintRed(int v) {
    for (auto [centroid, dist] : paths[v]) {
        best[centroid] = min(best[centroid], dist);
    }
}

int getNearestRed(int v) {
    int answer = INF;

    for (auto [centroid, dist] : paths[v]) {
        answer = min(answer, dist + best[centroid]);
    }

    return answer;
}

int main() {
    FAST

    cin >> n >> m;

    for (int i = 1; i < n; i++) {
        int u, v;
        cin >> u >> v;

        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    fill(best, best + N, INF);

    build(1);

    // Initially, node 1 is red.
    paintRed(1);

    while (m--) {
        int type, v;
        cin >> type >> v;

        if (type == 1) {
            paintRed(v);
        } else {
            cout << getNearestRed(v) << '\n';
        }
    }

    return 0;
}
