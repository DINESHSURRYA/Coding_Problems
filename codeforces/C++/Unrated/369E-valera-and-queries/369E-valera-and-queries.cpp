
#include <bits/stdc++.h>
using namespace std;

#define FAST ios::sync_with_stdio(false); cin.tie(nullptr);

const int MAX = 1000005;

struct Segment {
    int l, r;
};

struct Gap {
    int a, b, id;
};

int bit[MAX];

void update(int i, int val)
{
    while (i < MAX)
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

    vector<Segment> seg(n);

    for (int i = 0; i < n; i++)
        cin >> seg[i].l >> seg[i].r;

    vector<Gap> gaps;
    vector<int> ans(m, 0);

    for (int i = 0; i < m; i++)
    {
        int cnt;
        cin >> cnt;

        vector<int> p(cnt);

        for (int j = 0; j < cnt; j++)
            cin >> p[j];

        // Gap before the first point
        gaps.push_back({0, p[0], i});

        // Gaps between consecutive points
        for (int j = 0; j + 1 < cnt; j++)
        {
            gaps.push_back({p[j], p[j + 1], i});
        }

        // Gap after the last point
        gaps.push_back({p[cnt - 1], MAX, i});
    }

    // Sort segments by left endpoint (descending)
    sort(seg.begin(), seg.end(),
         [](const Segment &a, const Segment &b)
         {
             return a.l > b.l;
         });

    // Sort gaps by their left boundary (descending)
    sort(gaps.begin(), gaps.end(),
         [](const Gap &a, const Gap &b)
         {
             return a.a > b.a;
         });

    int j = 0;

    for (const auto &g : gaps)
    {
        // Add segments whose left endpoint is > g.a
        while (j < n && seg[j].l > g.a)
        {
            update(seg[j].r, 1);
            j++;
        }

        // Count segments with:
        // l > g.a AND r < g.b
        int cnt = query(g.b - 1);

        ans[g.id] += cnt;
    }

    // Total segments - segments not containing any point
    for (int i = 0; i < m; i++)
    {
        cout << n - ans[i] << '\n';
    }

    return 0;
}
