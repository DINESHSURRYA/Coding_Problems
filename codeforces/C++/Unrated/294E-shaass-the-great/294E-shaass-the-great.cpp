
#include <bits/stdc++.h>
using namespace std;

#define FAST ios::sync_with_stdio(false); cin.tie(nullptr);
#define ll long long

const int N = 5005;

struct Edge {
    int to, w, id;
};

vector<Edge> adj[N];

int U[N], V[N], W[N];

int par[N], sub[N], pw[N];
ll distRoot[N], dp[N];

struct Result {
    int sz;
    ll pairSum;
    ll minSum;
};

// Calculate information about one component
// while ignoring the removed edge.
Result solveComponent(int start, int blocked)
{
    vector<int> order;
    order.reserve(N);

    // Iterative DFS
    stack<int> st;

    par[start] = 0;
    distRoot[start] = 0;

    st.push(start);

    while (!st.empty())
    {
        int u = st.top();
        st.pop();

        order.push_back(u);

        for (auto e : adj[u])
        {
            int v = e.to;

            if (e.id == blocked || v == par[u])
                continue;

            par[v] = u;
            pw[v] = e.w;

            distRoot[v] = distRoot[u] + e.w;

            st.push(v);
        }
    }

    int k = (int)order.size();

    // Calculate subtree sizes
    // and sum of pairwise distances.
    ll pairSum = 0;

    for (int u : order)
        sub[u] = 1;

    for (int i = k - 1; i >= 0; i--)
    {
        int u = order[i];

        if (par[u] != 0)
        {
            pairSum += 1LL * pw[u] * sub[u] * (k - sub[u]);

            sub[par[u]] += sub[u];
        }
    }

    // Calculate sum of distances from the root.
    ll rootSum = 0;

    for (int u : order)
        rootSum += distRoot[u];

    dp[start] = rootSum;

    // Rerooting DP
    ll minSum = rootSum;

    for (int u : order)
    {
        minSum = min(minSum, dp[u]);

        for (auto e : adj[u])
        {
            int v = e.to;

            if (e.id == blocked || par[v] != u)
                continue;

            dp[v] = dp[u] + 1LL * e.w * (k - 2LL * sub[v]);
        }
    }

    return {k, pairSum, minSum};
}

int main()
{
    FAST

    int n;
    cin >> n;

    for (int i = 1; i < n; i++)
    {
        int a, b, w;
        cin >> a >> b >> w;

        U[i] = a;
        V[i] = b;
        W[i] = w;

        adj[a].push_back({b, w, i});
        adj[b].push_back({a, w, i});
    }

    ll ans = LLONG_MAX;

    // Try removing every edge.
    for (int i = 1; i < n; i++)
    {
        // First component
        Result A = solveComponent(U[i], i);

        // Second component
        Result B = solveComponent(V[i], i);

        ll a = A.sz;
        ll b = B.sz;
        ll w = W[i];

        // Minimum total pairwise distance
        ll cur = A.pairSum + B.pairSum
               + b * A.minSum
               + a * B.minSum
               + a * b * w;

        ans = min(ans, cur);
    }

    cout << ans << '\n';

    return 0;
}
