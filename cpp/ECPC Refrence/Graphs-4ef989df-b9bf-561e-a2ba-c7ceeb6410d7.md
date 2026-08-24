# DSU and MST
: DSU to connect component
```
struct dsu

{
    int n;
    vector<int> leaders, sizes;
    dsu(int sz)

    {
        n = sz;
        leaders = vector<int>(n + 1, 0);
        for (int i = 0; i <= n; i++)
        {
            leaders[i] = i;
            sizes[i] = 1;
        }
    }
    int get_leader(int node)
    {
        int dirct = leaders[node];
        if (dirct == node)
        {
            return node;
        }
        else
        {
            return leaders[node] = get_leader(dirct);
        }
    }
    bool merg(int u, int v)
    {
        int leader_x = get_leader(u);
        int leader_y = get_leader(v);
        if (leader_x == leader_y)
            return 0;
        if (sizes[u] > sizes[v])
        {
            swap(u, v);
        }
        sizes[v] += sizes[u];
        leaders[leader_x] = leader_y;
        return 1;
    }
};
```
Mst :
is to convert graph —> to tree with minimum or maximum edges
Steps → 
1- sort all edges as you want
2- loop for edges is 2 vertices in the edge is connected continue otherwise connect
this code is just example
```
    sort(all(adj) , [](const tuple<int,int,int> &a , const tuple<int,int,int> &b){
        auto [c1 , u1 , v1] = a;
        auto [c2 , u2 , v2] = b;
        return c1 > c2;
    });
    vector<int> ans(n + 1 , 0);
    int sum = 0;
    vector<vector<int>> tree(n + 1);
    for(auto [c , u , v] : adj){
        if(ds.same_group(u,v))continue;
        ds.merg(u,v);
        sum+=c;
        tree[u].push_back(v);
        tree[v].push_back(u);
    }
```
# LCA and Binary Lifting
```
    vector<vector<int>>ancs(n+1 , vector<int>(30 , 0))
    // 30 here is the log it should me  _lg(n) + 1 ot 18 at most
    auto dfs = [&](auto &&dfs,int root , int parent) -> void {
        lvl[root]=lvl[parent]+1;
        ancs[root][0]=parent;
        // build power of 2 ancestors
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
    // just jump by the bits  ones in the number k
    auto get_k = [&](int node , int k){
        for(int i =log-1;i>=0;i--){
            if((1<<i)&k){
                node=ancs[node][i];
            }
        }
        return node;
    };
    // make them in the same lvl
    
    auto lca = [&](int u,int v){
        if(lvl[u]>lvl[v])swap(u,v); // make  the u is down 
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
```
## Sparce Table Trick in LCA :
to get the max , min , gcd , lcm , or , xor , and , in path using lca
it is like LCA exatly
```cpp
//just like build ancsectors 
auto dfs = & -> void
    {
        lvl[root] = lvl[parent] + 1;
        ancs[root][0] = parent;
        if (parent == 0)
        {
            mx[root][0] = -inf;
            mn[root][0] = inf;
        }
        else
        {
            mx[root][0] = mn[root][0] = wight;
        }
        for (int i = 1; i <= log; i++)
        {
            int p = ancs[root][i - 1];
            ancs[root][i] = ancs[p][i - 1];
            mx[root][i] = max(mx[root][i - 1], mx[p][i - 1]); // merge
            mn[root][i] = min(mn[root][i - 1], mn[p][i - 1]); // merge
        }
        for (auto &[near, cost] : adj[root])
        {
            if (near != parent)
            {
                dfs(dfs, near, root , cost);
            }
        }
    };
    // and then to get the max or the min up to k using k ancesto it is easy
    auto get_info = & -> pair<int, int>
    {
        int min_res = inf;
        int max_res = -inf;
        for (int bit = log; bit >= 0; bit--)
        {
            if ((1 << bit) & k)
            {
                max_res = max(max_res, mx[node][bit]);
                min_res = min(min_res, mn[node][bit]);
                node = ancs[node][bit];
            }
        }
        return {min_res, max_res};
    };
```
this photo is very nice 
![](lca_ph.png)
## DFS Order :
it is flatting tree and convert tree into array based in time in and time out
![](dfs_order.png)
```cpp
    vector<int> flatt(n + 1, -1);
    int timer = 0;
    vector<pair<int,int>>info(n+1);
    auto dfs = & -> void
    {
        vis[root] = true;
        info[root].first = timer;
        flatt[timer++] = root;
        for (auto &near : adj[root])
        {
            if (!vis[near])
            {
                dfs(dfs, near);
            }
        }
        info[root].second = timer;
    };
```

# Shortest Paths:
1- Dijkstra :
Steps :
you should be carful for detect the state for dijkstra
very easy dijkstra for shortest path jus sum of wights
```
 auto dijkstra = &
    {
        priority_queue<pair<ll, int>, vector<pair<ll, int>>, greater<pair<ll, int>>> pq;
        pq.push({0, src});
        while (!pq.empty())
        {
            auto [cost, node] = pq.top();
            pq.pop();
            if (vis[node])
                continue;
            vis[node] = true;
            dis[node] = cost;
            for (auto &[near, value] : adj[node])
            {
                if (!vis[near])
                {
                    pq.push({cost + value, near});
                }
            }
        }
    };
```
You shold be carful about some state like you want to count the shortest path but some nodes like be bad
so you want t sort by dist then sort by bad nodes like this question :
```
 vector<pair<int, int>> best(n + 1, {inf, inf});
    auto dijkstra = &
    {
        priority_queue<tuple<int, int, int>,vector<tuple<int, int, int>>, greater<tuple<int, int, int>>> pq;
        best[src] = {good[src] == 0, 0};
        pq.push({good[src] == 0, 0, src});
        while (!pq.empty())
        {
            auto [cnt, dist, node] = pq.top();
            pq.pop();
            if (make_pair(cnt, dist) != best[node]) // was calced before
                continue;
            for (auto &near : adj[node])
            {
                int new_cnt = cnt + (good[near] == 0);
                int new_dist = dist + 1;
                if (make_pair(new_cnt, new_dist) < best[near])
                {
                    best[near] = {new_cnt, new_dist};
                    pq.push({new_cnt, new_dist, near});
                }
            }
        }
    };
```
## Bellman Ford : (( Directed Graph))
main target is to detect the negtive cycle for any graph or to detect for long path between to nodes
```
void solve()
{
    int n;
    vector<tuple<int, int, int>> edges;
    vector<int> dis(n + 1, inf);
    int scr = 0; // may be changeing
    bool cycle = false;
    function<void()> bellman_ford = [&]()
    {
        // loop for edges (n-1) times and updates distance
        for (int i = 1; i <= n - 1; i++)
        {
            for (auto &[u, v, w] : edges)
            {
                if (dis[v] != inf && dis[v] < dis[u] + w)
                {
                    dis[v] = dis[u] + w;
                }
            }
        }
        // loop exatly one more if happend
        // so there is negtive cyle if no there is no negtive cycle
        for (auto &[u, v, w] : edges)
        {
            if (dis[v] != inf && dis[v] < dis[u] + w)
            {
                dis[v] = dis[u] + w;
                cycle = true;
                break;
            }
        }
    };
}
```
## Detect Negtive And Affective Negtive nodes
After check the graph has negtive cycle
just make vector<int> parent for each node 
```
void solve()
{
    int n;
    cin >> n;
    int mtx[n + 1][n + 1];
    vector<tuple<int, int, int>> edges;
    for (int i = 1; i <= n; i++)
    {
        for (int j = 1; j <= n; j++)
        {
            cin >> mtx[i][j];
            if (mtx[i][j] != 100000)
            {
                edges.push_back({i, j, mtx[i][j]});
            }
        }
    }
    // make bellman ford
    vector<int> dis(n + 2, 0);
    vector<int> parent(n + 2, 0);
    for (int i = 1; i <= n - 1; i++)
    {
        for (auto [u, v, w] : edges)
        {
            if (dis[u] + w < dis[v])
            {
                dis[v] = dis[u] + w;
                parent[v] = u;
            }
        }
    }
    // make another relax
    int cycl = -1;
    for (auto [u, v, w] : edges)
    {
        if (dis[u] + w < dis[v])
        {
            dis[v] = dis[u] + w;
            parent[v] = u;
            cycl = v;
        }
    }
    if (cycl == -1)
    {
        cout << "NO" << ln;
        return;
    }
    for (int i = 0; i < n; i++)
    {
        cycl = parent[cycl];
    }

    vector<int> cycle;
    int cur = cycl;
    do
    {
        cycle.push_back(cur);
        cur = parent[cur];
    } while (cur != cycl);

    reverse(all(cycle));
    cout << "YES" << ln;
    cout << cycle.size() << ln;
    for(auto it : cycle){
        cout << it << " ";
    }
}
```
## Detetc Affected Negtive Cycle Using BFS:
```cpp
    // make bellman ford (n-1) * m
    for (int i = 1; i <= n - 1; i++)
    {
        for (auto &[u, v, w] : edges)
        {
            if ( dis[u] != inf && dis[v] > dis[u] + w)
            {
                dis[v] = dis[u] + w;
                parent[v] = u;
            }
        }
    }
    // detect if there is affected nodes and put them in queue
    // affected nodes means (nodes that shortest path from  src is -inf
    int x = -1;
    queue<int>q;
    for (auto &[u, v, w] : edges)
    {
        if ( dis[u] != inf && dis[v] > dis[u] + w)
        {
            dis[v] = dis[u] + w;
            parent[v] = u;
            x = v;
          q.push(x);
        }
    }
    if(x == -1){
        cout << -1 * dis[n] << ln;
        return;
    }
    // make bfs
    vector<bool>affected(n+2,false);
    while(!q.empty()){
        int node = q.front();
        affected[node] = true;
        q.pop();
        for(auto &near : adj[node]){
            if(!affected[near]){
                q.push(near);
            }
        }
    }
```
# SSC : ((Direced Graph))
Steps —>
1- make dfs and put nodes in stack
2- make rev adj
3- make dfs depend on rev adj from stack
then you can got the count of ssc
or you can mark each component by id
```
int GenerateScc(int &n , vector<vector<int>> &adj){
    vector<int>vis(n+1,false);
    // make dfs and stack for finish
    stack<int>st;
    auto dfs = [&](auto && dfs , int root) -> void{
        vis[root] = true;
        for(auto &near : adj[root]){
            if(!vis[near]){
                dfs(dfs,near);
            }
        }
        st.push(root);
    };
    for(int i = 1; i<=n;i++){
        if(!vis[i]){
            dfs(dfs,i);
        }
    }
    // reverse edges
    vector<vector<int>>rev_adj(n+1);
    for(int i = 1; i<=n;i++){
        for(auto &it : adj[i]){
            rev_adj[it].push_back(i);
        }
    }
    // then make another dfs starting from st
    vis.assign(n+1,false);
    auto dfs2 = [&](auto && dfs2 , int root) -> void{
        vis[root] = true;
        for(auto &near : rev_adj[root]){
            if(!vis[near]){
                dfs2(dfs2,near);
            }
        }
    };
    int count = 0;
    while(!st.empty()){
        int node = st.top();
        st.pop();
        if(!vis[node]){
            dfs2(dfs2 , node);
        }
    }
    return count;
}
```
## Floyed Warshall :
Easy Shortest path but not from single source
it calc the shortest path from all nodes
```
int n, m;
const int N = 505;
int dis[N][N];
void solve()
{
    cin >> n >> m;
    for (int i = 1; i <= n; i++)
    {
        for (int j = 1; j <= n; j++)
        {
            dis[i][j] = inf;
        }
    }
    // direct
    for (int i = 0; i < m; i++)
    {
        int u, v, w;
        cin >> u >> v >> w;
        dis[u][v] = w;
    }
    for (int node = 1; node <= n; node++)
    {
        for (int i = 1; i <= n; i++)
        {
            for (int j = 1; j <= n; j++)
            {
                if(dis[i][j] > dis[i][node] + dis[node][j]){
                    dis[i][j] = dis[i][node] + dis[node][j];
                }
            }
        }
    }
}
```