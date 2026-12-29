#include <bits/stdc++.h>
using namespace std;

#define FAST ios::sync_with_stdio(false); cin.tie(nullptr);

using ll = long long;

ll a[8][3];
ll ans[8][3];

bool valid() {
    vector<array<ll, 3>> p(8);

    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 3; j++) {
            p[i][j] = ans[i][j];
        }
    }

    vector<ll> d;

    for (int i = 1; i < 8; i++) {
        ll x = p[i][0] - p[0][0];
        ll y = p[i][1] - p[0][1];
        ll z = p[i][2] - p[0][2];

        d.push_back(x * x + y * y + z * z);
    }

    sort(d.begin(), d.end());

    if (d[0] == 0) return false;

    ll side = d[0];

    if (count(d.begin(), d.end(), side) != 3)
        return false;

    if (count(d.begin(), d.end(), 2 * side) != 3)
        return false;

    if (count(d.begin(), d.end(), 3 * side) != 1)
        return false;

    for (int i = 0; i < 8; i++) {
        for (int j = i + 1; j < 8; j++) {
            ll dist = 0;

            for (int k = 0; k < 3; k++) {
                ll diff = p[i][k] - p[j][k];
                dist += diff * diff;
            }

            if (dist != side && dist != 2 * side &&
                dist != 3 * side)
                return false;
        }
    }

    return true;
}

bool dfs(int pos) {
    if (pos == 8) {
        return valid();
    }

    int b[3] = {0, 1, 2};

    do {
        for (int j = 0; j < 3; j++) {
            ans[pos][j] = a[pos][b[j]];
        }

        if (dfs(pos + 1))
            return true;

    } while (next_permutation(b, b + 3));

    return false;
}

int main() {
    FAST

    for (int i = 0; i < 8; i++) {
        cin >> a[i][0] >> a[i][1] >> a[i][2];
    }

    if (dfs(0)) {
        cout << "YES\n";

        for (int i = 0; i < 8; i++) {
            cout << ans[i][0] << " "
                 << ans[i][1] << " "
                 << ans[i][2] << '\n';
        }
    } else {
        cout << "NO\n";
    }

    return 0;
}