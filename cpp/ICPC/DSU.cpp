#include <bits/stdc++.h>
using namespace std;

// ============ TYPEDEFS & MACROS ============
#define int long long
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
struct dsu
{
    int n;
    vector<int> leds, sizes;
    dsu(int sz)
    {
        n = sz;
        leds = vector<int>(n + 5, 0);
        sizes = leds;
        for (int i = 0; i < leds.size(); i++)
        {
            leds[i] = i;
            sizes[i] = 1;
        }
    }
    int get_leader(int node)
    {
        int dirct = leds[node];
        if (dirct == node)
        {
            return node;
        }
        else
        {
            return leds[node] = get_leader(dirct);
        }
    }
    bool merg(int u, int v)
    {
        int r1 = get_leader(u);
        int r2 = get_leader(v);
        if (r1 == r2)
            return 0;
        if (sizes[r1] > sizes[r2])
        {
            swap(r1, r2);
        }
        sizes[r2] += sizes[r1];
        leds[r1] = r2;
        return 1;
    }
};