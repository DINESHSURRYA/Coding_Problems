#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m, b, mod;
    cin >> n >> m >> b >> mod;

    vector<int> a(n);
    for (int i = 0; i < n; i++) {
        cin >> a[i];
    }

    vector<vector<int>> dp(m + 1, vector<int>(b + 1, 0));

    dp[0][0] = 1;

    for (int i = 0; i < n; i++) {
        vector<vector<int>> ndp(m + 1, vector<int>(b + 1, 0));

        for (int lines = 0; lines <= m; lines++) {
            for (int bugs = 0; bugs <= b; bugs++) {
                if (dp[lines][bugs] == 0) continue;

                for (int k = 0; lines + k <= m; k++) {
                    int newBugs = bugs + k * a[i];

                    if (newBugs > b) break;

                    ndp[lines + k][newBugs] =
                        (ndp[lines + k][newBugs] + dp[lines][bugs]) % mod;
                }
            }
        }

        dp = ndp;
    }

    int ans = 0;

    for (int bugs = 0; bugs <= b; bugs++) {
        ans = (ans + dp[m][bugs]) % mod;
    }

    cout << ans << '\n';

    return 0;
}