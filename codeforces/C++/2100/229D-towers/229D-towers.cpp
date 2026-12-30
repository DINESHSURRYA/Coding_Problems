#include <bits/stdc++.h>
using namespace std;

#define FAST ios::sync_with_stdio(false); cin.tie(nullptr);
using ll = long long;

const int INF = 1e9;

int main() {
    FAST

    int n;
    cin >> n;

    vector<ll> h(n + 1), pref(n + 1, 0);
    vector<ll> last(n + 1, LLONG_MAX);
    vector<int> dp(n + 1, INF);

    for (int i = 1; i <= n; i++) {
        cin >> h[i];
        pref[i] = pref[i - 1] + h[i];
    }

    dp[0] = 0;
    last[0] = 0;

    for (int i = 1; i <= n; i++) {
        for (int j = 0; j < i; j++) {

            ll sum = pref[i] - pref[j];

            if (sum >= last[j]) {

                int cost = dp[j] + (i - j - 1);

                if (cost < dp[i]) {
                    dp[i] = cost;
                    last[i] = sum;
                }
                else if (cost == dp[i]) {
                    last[i] = min(last[i], sum);
                }
            }
        }
    }

    cout << dp[n] << '\n';

    return 0;
}