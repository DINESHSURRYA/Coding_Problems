
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long l, r;
    cin >> l >> r;

    for (long long a = l; a <= r; a++) {
        for (long long b = a + 1; b <= r; b++) {
            for (long long c = b + 1; c <= r; c++) {

                if (gcd(a, b) == 1 &&
                    gcd(b, c) == 1 &&
                    gcd(a, c) > 1) {

                    cout << a << " " << b << " " << c << '\n';
                    return 0;
                }
            }
        }
    }

    cout << -1 << '\n';

    return 0;
}
