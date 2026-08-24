#define _CRT_SECURE_NO_WARNINGS
#include <bits/stdc++.h>
using namespace std;

// ============ TYPEDEFS & MACROS ============
#define int long long
#define all(x) x.begin(), x.end()
#define ln "\n"
#define Omar_Salah               \
    ios::sync_with_stdio(false); \
    cin.tie(NULL);
const int MOD = 1e9 + 7;
const int inf = 1e18;
//           D   U   L   R RU   RD   LU  LD
int dx[] = {+0, +0, -1, +1, +1, +1, -1, -1};
int dy[] = {-1, +1, +0, +0, +1, -1, +1, -1};
// ============ MAIN SOLUTION ============
void solve()
{
    int n;
    cin >> n;
    vector<vector<int>> adj(n + 1);
    for(int i=2;i<=n;i++){
        int u,v; cin >>u>>v;
        adj[v].push_back(u);
        adj[u].push_back(v);
    }
    int log = 30;
    vector<vector<int>>ancs(n+1,vector<int>(log,0));
    vector<int>lvl(n+1,0);
    auto dfs = [&](auto &&dfs,int root , int parent) -> void {
        lvl[root]=lvl[parent]+1;
        ancs[root][0]=parent;
        for(int i = 1; i<log;i++){
            int p = ancs[root][i-1];
            ancs[root][i]=ancs[p][i-1];
        }
        for(auto &near : adj[root]){
            if(near != parent){
                dfs(dfs,near,root);
            }
        }
    };
    dfs(dfs,1,0);
    auto get_k = [&](int node , int k){
        for(int i =log-1;i>=0;i--){
            if((1<<i)&k){
                node=ancs[node][i];
            }
        }
        return node;
    };
    auto lca = [&](int u,int v){
        if(lvl[u]>lvl[v])swap(u,v);
        v = get_k(v,lvl[v]-lvl[u]);
        if(u == v)return u;
        // same level
        for(int i = log-1;i>=0;i--){
            if(ancs[u][i] != ancs[v][i]){
                u = ancs[u][i];
                v = ancs[v][i];
            }
        }
        return ancs[u][0]; // under the lca direct
    };
}
void read()
{
#ifndef ONLINE_JUDGE
    freopen("input.txt", "r", stdin);
    freopen("output.txt", "w", stdout);
#endif
}
signed main()
{
    Omar_Salah;
    // read();
    int t = 1;
    // cin >> t;
    while (t--)
    {
        solve();
    }

    return 0;
}