#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>

using namespace std;

struct DSU {
    vector<int> parent, sz;
    vector<long long> sum;

    DSU(int n) {
        parent.resize(n + 1);
        sz.assign(n + 1, 1);
        sum.assign(n + 1, 0);
        for (int i = 1; i <= n; ++i) {
            parent[i] = i;
        }
    }

    int find(int i) {
        if (parent[i] == i)
            return i;
        return parent[i] = find(parent[i]);
    }

    void unite(int i, int j, long long w) {
        int root_i = find(i);
        int root_j = find(j);
        if (root_i != root_j) {
            if (sz[root_i] < sz[root_j])
                swap(root_i, root_j);
            parent[root_j] = root_i;
            sz[root_i] += sz[root_j];
            sum[root_i] += sum[root_j] + w;
        } else {
            sum[root_i] += w;
        }
    }
};

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n, m, p, q;
    if (!(cin >> n >> m >> p >> q)) return 0;

    DSU dsu(n);
    for (int i = 0; i < m; ++i) {
        int u, v;
        long long l;
        cin >> u >> v >> l;
        dsu.unite(u, v, l);
    }

    // Priority queue storing {component_sum, component_root}
    priority_queue<pair<long long, int>, vector<pair<long long, int>>, greater<pair<long long, int>>> pq;
    int regions = 0;

    for (int i = 1; i <= n; ++i) {
        if (dsu.find(i) == i) {
            pq.push({dsu.sum[i], i});
            regions++;
        }
    }

    // Check if reaching q regions in p steps is possible
    if (regions < q || regions - p > q) {
        cout << "NO\n";
        return 0;
    }

    int merges_needed = regions - q;
    int extra_roads = p - merges_needed;

    // Extra roads require at least one region with >= 2 cities (possible iff q < n)
    if (extra_roads > 0 && q == n) {
        cout << "NO\n";
        return 0;
    }

    cout << "YES\n";
    vector<pair<int, int>> added_roads;

    // Step 1: Merge smallest regions until q regions remain
    for (int i = 0; i < merges_needed; ++i) {
        auto [s1, u] = pq.top(); pq.pop();
        auto [s2, v] = pq.top(); pq.pop();

        long long new_road_len = min(1000000000LL, s1 + s2 + 1);
        dsu.unite(u, v, new_road_len);

        int new_root = dsu.find(u);
        pq.push({dsu.sum[new_root], new_root});
        added_roads.push_back({u, v});
    }

    // Step 2: Find any two distinct cities in the same component for extra roads
    if (extra_roads > 0) {
        int u = -1, v = -1;
        vector<int> rep(n + 1, 0);
        for (int i = 1; i <= n; ++i) {
            int r = dsu.find(i);
            if (rep[r] != 0) {
                u = rep[r];
                v = i;
                break;
            }
            rep[r] = i;
        }
        for (int i = 0; i < extra_roads; ++i) {
            added_roads.push_back({u, v});
        }
    }

    for (auto& edge : added_roads) {
        cout << edge.first << " " << edge.second << "\n";
    }

    return 0;
}
