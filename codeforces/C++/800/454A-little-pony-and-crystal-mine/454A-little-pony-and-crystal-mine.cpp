
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    int mid = n / 2;

    for (int i = 0; i < n; i++) {
        int stars = abs(mid - i);
        int diamonds = n - 2 * stars;

        for (int j = 0; j < stars; j++) {
            cout << '*';
        }

        for (int j = 0; j < diamonds; j++) {
            cout << 'D';
        }

        for (int j = 0; j < stars; j++) {
            cout << '*';
        }

        cout << '\n';
    }

    return 0;
}
