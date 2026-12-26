#include <bits/stdc++.h>
using namespace std;

const int MAXN = 300005;

int parent[MAXN];
int ans[MAXN];

int find(int x) {
    if (parent[x] == x)
        return x;

    return parent[x] = find(parent[x]);
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n, m;
    cin >> n >> m;

    for (int i = 1; i <= n + 1; i++) {
        parent[i] = i;
    }

    while (m--) {
        int l, r, x;
        cin >> l >> r >> x;

        int i = find(l);

        while (i <= r) {
            if (i != x) {
                ans[i] = x;
                parent[i] = find(i + 1);
            } else {
                i = find(i + 1);
            }

            i = find(i);
        }
    }

    for (int i = 1; i <= n; i++) {
        cout << ans[i] << " ";
    }

    cout << '\n';

    return 0;
}