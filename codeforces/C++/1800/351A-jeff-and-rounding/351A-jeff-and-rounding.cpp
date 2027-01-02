#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    if (!(cin >> n)) return 0;

    long long fracSum = 0; // sum of fractional parts * 1000
    int zeros = 0;

    for (int i = 0; i < 2 * n; ++i) {
        string s;
        cin >> s;
        auto dot = s.find('.');
        long long frac = 0;
        if (dot != string::npos) {
            string f = s.substr(dot + 1);
            while (f.size() < 3) f.push_back('0');
            frac = stoll(f.substr(0, 3));
        }
        if (frac == 0) ++zeros;
        fracSum += frac;
    }

    int nonInt = 2 * n - zeros;
    // Number of non-integers that must be rounded UP (ceil) so total ceils == n
    // (zeros can be assigned to either floor or ceil, so up in [max(0, n - zeros), min(n, nonInt)])
    int lo = max(0, n - zeros);
    int hi = min(n, nonInt);

    long long best = LLONG_MAX;
    for (int up = lo; up <= hi; ++up) {
        // sum(rounded) - sum(original) = up * 1000 - fracSum
        best = min(best, llabs(up * 1000LL - fracSum));
    }

    cout << fixed << setprecision(3) << (best / 1000.0) << '\n';
    return 0;
}