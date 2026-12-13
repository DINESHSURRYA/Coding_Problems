
#include <bits/stdc++.h>
using namespace std;

#define FAST ios::sync_with_stdio(false); cin.tie(nullptr);

const int N = 100005;
const int LOG = 20;

int n, m;
int tin[N], tout[N], timer = 0;
int up[N][LOG];
int depth[N];

vector<int> adj[N];

int parent[N], bossTime[N];
int packetReceiver[N], packetTime[N];
bool ans[N];

struct Query {
    int x, packet, id;
};

vector<Query> queries[N];

void dfs(int u, int p)
{
    tin[u] = ++timer;
    up[u][0] = p;

    for (int j = 1; j < LOG; j++)
        up[u][j] = up[up[u][j - 1]][j - 1];

    for (int v : adj[u])
    {
        if (v == p) continue;
        depth[v] = depth[u] + 1;
        dfs(v, u);
    }

    tout[u] = timer;
}

int main()
{
    FAST

    cin >> n >> m;

    vector<int> roots;
    vector<int> packetReceiver(1);
    vector<int> packetTime(1);

    struct Event {
        int t, x, y;
    };

    vector<Event> events(m + 1);

    for (int i = 1; i <= m; i++)
    {
        int t;
        cin >> t;

        if (t == 1)
        {
            int x, y;
            cin >> x >> y;

            events[i] = {t, x, y};
            parent[x] = y;
            bossTime[x] = i;
            adj[y].push_back(x);
        }
        else if (t == 2)
        {
            int x;
            cin >> x;

            packetReceiver.push_back(x);
            packetTime.push_back(i);

            events[i] = {t, x, 0};
        }
        else
        {
            int x, k;
            cin >> x >> k;

            events[i] = {t, x, k};
        }
    }

    for (int i = 1; i <= n; i++)
        if (parent[i] == 0)
            roots.push_back(i);

    for (int r : roots)
        dfs(r, 0);

    int packet = 0;

    for (int i = 1; i <= m; i++)
    {
        if (events[i].t == 2)
        {
            packet++;
        }
        else if (events[i].t == 3)
        {
            int x = events[i].x;
            int k = events[i].y;

            int receiver = packetReceiver[k];
            int time = packetTime[k];

            bool ok = false;

            int u = receiver;

            while (u != 0)
            {
                if (u == x)
                {
                    ok = true;
                    break;
                }

                if (bossTime[u] > time)
                    break;

                u = parent[u];
            }

            cout << (ok ? "YES" : "NO") << '\n';
        }
    }

    return 0;
}
