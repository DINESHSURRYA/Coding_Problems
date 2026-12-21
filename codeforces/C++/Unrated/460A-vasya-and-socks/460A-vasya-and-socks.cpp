
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    int ans = n + (n - 1) / (m - 1);

    cout << ans << '\n';

    return 0;
}
