#include <bits/stdc++.h>
using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n, m, b, mod;
    cin >> n >> m >> b >> mod;

    vector<int> a(n);
    for (int i = 0; i < n; i++) {
        cin >> a[i];
    }

    vector<vector<int>> dp(m + 1, vector<int>(b + 1, 0));
    vector<vector<int>> ndp(m + 1, vector<int>(b + 1, 0));

    dp[0][0] = 1;

    for (int i = 0; i < n; i++) {

        for (int j = 0; j <= m; j++) {
            for (int k = 0; k <= b; k++) {

                long long ways = dp[j][k];

                if (j > 0 && k >= a[i]) {
                    ways += ndp[j - 1][k - a[i]];
                }

                ndp[j][k] = ways % mod;
            }
        }

        dp.swap(ndp);

        for (int j = 0; j <= m; j++) {
            fill(ndp[j].begin(), ndp[j].end(), 0);
        }
    }

    int ans = 0;

    for (int k = 0; k <= b; k++) {
        ans = (ans + (long long)dp[m][k]) % mod;
    }

    cout << ans << '\n';

    return 0;
}