#include <bits/stdc++.h>
using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n;
    cin >> n;

    vector<int> a(n + 1);
    vector<int> p1(n + 1, 0), p2(n + 1, 0);

    for (int i = 1; i <= n; i++) {
        cin >> a[i];

        p1[i] = p1[i - 1] + (a[i] == 1);
        p2[i] = p2[i - 1] + (a[i] == 2);
    }

    int total1 = p1[n];
    int total2 = p2[n];

    vector<pair<int, int>> ans;

    for (int t = 1; t <= n; t++) {
        int pos = 0;
        int sets1 = 0, sets2 = 0;

        while (pos < n) {
            int need1 = p1[pos] + t;
            int need2 = p2[pos] + t;

            int nextPos = n + 1;

            if (need1 <= total1) {
                int x = lower_bound(
                    p1.begin() + pos + 1,
                    p1.end(),
                    need1
                ) - p1.begin();

                nextPos = min(nextPos, x);
            }

            if (need2 <= total2) {
                int x = lower_bound(
                    p2.begin() + pos + 1,
                    p2.end(),
                    need2
                ) - p2.begin();

                nextPos = min(nextPos, x);
            }

            if (nextPos > n)
                break;

            if (a[nextPos] == 1)
                sets1++;
            else
                sets2++;

            pos = nextPos;
        }

        if (pos == n && sets1 != sets2) {
            int winner = (sets1 > sets2 ? 1 : 2);
            int s = max(sets1, sets2);

            if (a[n] == winner) {
                ans.push_back({s, t});
            }
        }
    }

    sort(ans.begin(), ans.end());

    cout << ans.size() << '\n';

    for (auto [s, t] : ans) {
        cout << s << ' ' << t << '\n';
    }

    return 0;
}