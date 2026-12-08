
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<int> a(n);

    for (int i = 0; i < n; i++) {
        cin >> a[i];
    }

    int left = 0, right = n - 1;
    int sereja = 0, dima = 0;
    int turn = 0;

    while (left <= right) {
        int chosen;

        if (a[left] > a[right]) {
            chosen = a[left];
            left++;
        } else {
            chosen = a[right];
            right--;
        }

        if (turn == 0) {
            sereja += chosen;
        } else {
            dima += chosen;
        }

        turn = 1 - turn;
    }

    cout << sereja << " " << dima << '\n';

    return 0;
}
