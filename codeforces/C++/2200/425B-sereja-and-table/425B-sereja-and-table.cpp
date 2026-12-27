#include <bits/stdc++.h>
using namespace std;

#define FAST ios::sync_with_stdio(false); cin.tie(nullptr);

int n, m, k;
int a[105][105];

set<int> bad;
unordered_set<string> seen[11];

bool check(int i, int j) {
    int cnt = a[i][j] + a[i + 1][j]
            + a[i][j + 1] + a[i + 1][j + 1];

    return cnt == 1 || cnt == 3;
}

vector<int> affected(int x, int y) {
    vector<int> v;

    for (int i = max(1, x - 1); i <= min(n - 1, x); i++) {
        for (int j = max(1, y - 1); j <= min(m - 1, y); j++) {
            v.push_back((i - 1) * (m - 1) + j - 1);
        }
    }

    return v;
}

int getCell(int id, int pos) {
    int i = id / (m - 1) + 1;
    int j = id % (m - 1) + 1;

    if (pos == 0) return i * 105 + j;
    if (pos == 1) return (i + 1) * 105 + j;
    if (pos == 2) return i * 105 + j + 1;

    return (i + 1) * 105 + j + 1;
}

string makeKey(vector<int>& changed) {
    vector<int> v = changed;
    sort(v.begin(), v.end());

    string s;

    for (int x : v) {
        s += char(x & 255);
        s += char(x >> 8);
    }

    return s;
}

bool dfs(int depth, int limit, vector<int>& changed) {
    if (bad.empty()) return true;

    if (depth == limit) return false;

    string key = makeKey(changed);

    if (seen[depth].count(key)) return false;
    seen[depth].insert(key);

    int id = *bad.begin();

    int cells[4] = {
        getCell(id, 0),
        getCell(id, 1),
        getCell(id, 2),
        getCell(id, 3)
    };

    for (int p = 0; p < 4; p++) {
        int x = cells[p] / 105;
        int y = cells[p] % 105;

        int cellId = (x - 1) * m + y - 1;

        if (find(changed.begin(), changed.end(), cellId)
            != changed.end())
            continue;

        vector<int> v = affected(x, y);

        for (int z : v) {
            bad.erase(z);
        }

        a[x][y] ^= 1;
        changed.push_back(cellId);

        for (int z : v) {
            int i = z / (m - 1) + 1;
            int j = z % (m - 1) + 1;

            if (check(i, j)) bad.insert(z);
        }

        if (dfs(depth + 1, limit, changed))
            return true;

        changed.pop_back();
        a[x][y] ^= 1;

        for (int z : v) bad.erase(z);

        for (int z : v) {
            int i = z / (m - 1) + 1;
            int j = z % (m - 1) + 1;

            if (check(i, j)) bad.insert(z);
        }
    }

    return false;
}

int main() {
    FAST

    cin >> n >> m >> k;

    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {
            cin >> a[i][j];
        }
    }

    for (int i = 1; i < n; i++) {
        for (int j = 1; j < m; j++) {
            if (check(i, j)) {
                bad.insert((i - 1) * (m - 1) + j - 1);
            }
        }
    }

    if (bad.empty()) {
        cout << 0 << '\n';
        return 0;
    }

    vector<int> changed;

    for (int limit = 1; limit <= k; limit++) {
        for (int i = 0; i <= limit; i++)
            seen[i].clear();

        if (dfs(0, limit, changed)) {
            cout << limit << '\n';
            return 0;
        }
    }

    cout << -1 << '\n';

    return 0;
}