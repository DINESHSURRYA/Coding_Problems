
#include <bits/stdc++.h>
using namespace std;

#define FAST ios::sync_with_stdio(false); cin.tie(nullptr);
typedef long long BIG;

const int N = 200005;

int bit[N];
int p[N], pos[N];

struct Event {
    int y, id, sign;
};

vector<Event> events[N];

BIG ans[N];

void update(int i, int val)
{
    while (i < N)
    {
        bit[i] += val;
        i += i & -i;
    }
}

int query(int i)
{
    int sum = 0;

    while (i > 0)
    {
        sum += bit[i];
        i -= i & -i;
    }

    return sum;
}

int main()
{
    FAST

    int n, m;
    cin >> n >> m;

    for (int i = 1; i <= n; i++)
    {
        cin >> p[i];
        pos[p[i]] = i;
    }

    for (int i = 0; i < m; i++)
    {
        int l, r;
        cin >> l >> r;

        // F(r, r)
        events[r].push_back({r, i, 1});

        // F(l-1, l-1)
        events[l - 1].push_back({l - 1, i, 1});

        // -F(l-1, r)
        events[l - 1].push_back({r, i, -1});

        // -F(r, l-1)
        events[r].push_back({l - 1, i, -1});
    }

    // Process events with X = 0
    for (auto e : events[0])
        ans[e.id] += 1LL * e.sign * query(e.y);

    // Sweep through array positions
    for (int i = 1; i <= n; i++)
    {
        int d = p[i];

        // Add all pairs (d, multiple of d)
        for (int x = d; x <= n; x += d)
        {
            update(pos[x], 1);
        }

        // Answer queries whose first coordinate <= i
        for (auto e : events[i])
        {
            ans[e.id] += 1LL * e.sign * query(e.y);
        }
    }

    for (int i = 0; i < m; i++)
    {
        cout << ans[i] << '\n';
    }

    return 0;
}
