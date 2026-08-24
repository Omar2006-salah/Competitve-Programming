#include <bits/stdc++.h>
using namespace std;

// ============ TYPEDEFS & MACROS ============
typedef long long ll;
#define all(x) x.begin(), x.end()
#define ln "\n"
#define Omar_Salah               \
    ios::sync_with_stdio(false); \
    cin.tie(NULL);
#define read                          \
    freopen("input.txt", "r", stdin); \
    freopen("output.txt", "w", stdout);
const int MOD = 1e9 + 7;
int dx[] = {1, -1, 0, 0};
int dy[] = {0, 0, 1, -1};
// ============ MAIN SOLUTION ============
void solve()
{
    vector<vector<pair<int, int>>> adj;
    vector<int> dis;
    auto dijkstra = [&](int src )
    {
        priority_queue<pair<ll, int>, vector<pair<ll, int>>, greater<pair<ll, int>>> pq;
        pq.push({0, src});
        dis[src] = 0;
        while (!pq.empty())
        {
            auto [cost, node] = pq.top();
            pq.pop();
            if(cost > dis[node]) continue;
            for (auto &[near, value] : adj[node])
            {
                if (dis[near] > value + cost)
                {
                    dis[near] = value + cost;
                    pq.push({dis[near], near});
                }
            }
        }
    };
    auto zero_one_bfs = [&](int src)
    {
        deque<int> pq;
        pq.push_front(src);
        dis[src] = 0;
        while (!pq.empty())
        {
            int node = pq.front();
            pq.pop_front();
            for (auto [near, cost] : adj[node])
            {
                if (dis[near] > dis[node] + cost)
                {
                    dis[near] = dis[node] + cost;
                    if (cost)
                    {
                        pq.push_back(near);
                    }
                    else
                    {
                        pq.push_front(near);
                    }
                }
            }
        }
    };
}
int main()
{
    Omar_Salah;
    // read
    int t = 1;
    // cin >> t;
    while (t--)
    {
        solve();
    }

    return 0;
}