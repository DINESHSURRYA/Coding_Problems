
#include <bits/stdc++.h>
using namespace std;

#define FAST ios::sync_with_stdio(false); cin.tie(nullptr);

using ll = long long;

const ll MOD = 1000000007;
const int N = 200005;

ll fact[N], invFact[N];

ll power(ll a, ll b) {
    ll res = 1;

    while (b > 0) {
        if (b & 1) {
            res = res * a % MOD;
        }

        a = a * a % MOD;
        b >>= 1;
    }

    return res;
}

void precompute() {
    fact[0] = 1;

    for (int i = 1; i < N; i++) {
        fact[i] = fact[i - 1] * i % MOD;
    }

    invFact[N - 1] = power(fact[N - 1], MOD - 2);

    for (int i = N - 2; i >= 0; i--) {
        invFact[i] = invFact[i + 1] * (i + 1) % MOD;
    }
}

ll nCr(int n, int r) {
    if (r < 0 || r > n) return 0;

    return fact[n] * invFact[r] % MOD
           * invFact[n - r] % MOD;
}

int main() {
    FAST

    int h, w, n;
    cin >> h >> w >> n;

    vector<pair<int, int>> blocked(n);

    for (int i = 0; i < n; i++) {
        cin >> blocked[i].first >> blocked[i].second;
    }

    sort(blocked.begin(), blocked.end());

    precompute();

    vector<ll> dp(n);

    // Calculate valid paths to every black cell.
    for (int i = 0; i < n; i++) {

        int r = blocked[i].first;
        int c = blocked[i].second;

        dp[i] = nCr(r + c - 2, r - 1);

        for (int j = 0; j < i; j++) {

            int pr = blocked[j].first;
            int pc = blocked[j].second;

            if (pr <= r && pc <= c) {

                ll paths = nCr(
                    (r - pr) + (c - pc),
                    r - pr
                );

                dp[i] = (dp[i] - dp[j] * paths % MOD + MOD) % MOD;
            }
        }
    }

    // Calculate valid paths to destination.
    ll ans = nCr(h + w - 2, h - 1);

    for (int i = 0; i < n; i++) {

        int r = blocked[i].first;
        int c = blocked[i].second;

        if (r <= h && c <= w) {

            ll paths = nCr(
                (h - r) + (w - c),
                h - r
            );

            ans = (ans - dp[i] * paths % MOD + MOD) % MOD;
        }
    }

    cout << ans << '\n';

    return 0;
}
