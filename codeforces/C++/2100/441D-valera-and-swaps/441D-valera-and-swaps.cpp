
#include <bits/stdc++.h>
using namespace std;

#define FAST ios::sync_with_stdio(false); cin.tie(nullptr);

struct DSU {
    vector<int> p;

    DSU(int n) {
        p.resize(n + 1);
        iota(p.begin(), p.end(), 0);
    }

    int find(int x) {
        if (p[x] != x) p[x] = find(p[x]);
        return p[x];
    }

    void unite(int x, int y) {
        x = find(x);
        y = find(y);
        if (x != y) p[x] = y;
    }
};

int main() {
    FAST

    int n;
    cin >> n;

    vector<int> a(n + 1);
    for (int i = 1; i <= n; i++) {
        cin >> a[i];
    }

    int m;
    cin >> m;

    vector<int> vis(n + 1, 0);
    vector<vector<int>> cycles;

    for (int i = 1; i <= n; i++) {
        if (vis[i]) continue;

        vector<int> cy;
        int u = i;

        while (!vis[u]) {
            vis[u] = 1;
            cy.push_back(u);
            u = a[u];
        }

        cycles.push_back(cy);
    }

    int f = n - (int)cycles.size();
    int need = abs(f - m);

    cout << need << '\n';

    if (f < m) {
        DSU dsu(n);

        for (auto &cy : cycles) {
            for (int j = 1; j < (int)cy.size(); j++) {
                dsu.unite(cy[0], cy[j]);
            }
        }

        while (need--) {
            int x = -1, y = -1;

            for (int i = 1; i <= n && x == -1; i++) {
                for (int j = i + 1; j <= n; j++) {
                    if (dsu.find(i) != dsu.find(j)) {
                        x = i;
                        y = j;
                        break;
                    }
                }
            }

            cout << x << ' ' << y << '\n';
            dsu.unite(x, y);
        }
    }
    else if (f > m) {
        while (need--) {
            fill(vis.begin(), vis.end(), 0);

            vector<vector<int>> curCycles;

            for (int i = 1; i <= n; i++) {
                if (vis[i]) continue;

                vector<int> cy;
                int u = i;

                while (!vis[u]) {
                    vis[u] = 1;
                    cy.push_back(u);
                    u = a[u];
                }

                curCycles.push_back(cy);
            }

            pair<int, int> best = {n + 1, n + 1};

            for (auto &cy : curCycles) {
                if (cy.size() < 2) continue;

                sort(cy.begin(), cy.end());
                best = min(best, make_pair(cy[0], cy[1]));
            }

            int x = best.first;
            int y = best.second;

            cout << x << ' ' << y << '\n';

            swap(a[x], a[y]);
        }
    }

    return 0;
}
