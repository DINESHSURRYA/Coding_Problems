#include <bits/stdc++.h>
using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n, k;
    cin >> n >> k;

    vector<int> a(n);
    for (int i = 0; i < n; i++) {
        cin >> a[i];
    }

    vector<pair<int, int>> operations;

    while (k--) {
        int mn = min_element(a.begin(), a.end()) - a.begin();
        int mx = max_element(a.begin(), a.end()) - a.begin();

        if (a[mx] - a[mn] <= 1)
            break;

        a[mx]--;
        a[mn]++;

        operations.push_back({mx + 1, mn + 1});
    }

    int mn = *min_element(a.begin(), a.end());
    int mx = *max_element(a.begin(), a.end());

    cout << mx - mn << " " << operations.size() << '\n';

    for (auto [x, y] : operations) {
        cout << x << " " << y << '\n';
    }

    return 0;
}