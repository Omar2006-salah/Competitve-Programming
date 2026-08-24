#include <bits/stdc++.h>
using namespace std;
// ============ TYPEDEFS & MACROS ============
typedef long long ll;
#define all(x) x.begin(), x.end()
#define ln "\n"
const int MOD = 1e9 + 7;
const ll inf = 1e18;
//           D   U   L   R RU   RD   LU  LD
int dx[] = {+0, +0, -1, +1, +1, +1, -1, -1};
int dy[] = {-1, +1, +0, +0, +1, -1, +1, -1};
// ============ Modlus Equations ============
ll add(ll a, ll b) { return (a % MOD + b % MOD) % MOD; }

ll sub(ll a, ll b) { return ((a % MOD - b % MOD) + MOD) % MOD; }

ll mul(ll a, ll b) { return ((a % MOD) * (b % MOD)) % MOD; }
ll power(ll a, ll b)
{
    ll res = 1;
    while (b)
    {
        if (b & 1) res = mul(res, a);
        a = mul(a, a);
        b >>= 1;
    }
    return res;
}

ll inv(ll a) { return power(a, MOD - 2); }

ll divide(ll a, ll b) { return mul(a, inv(b)); }
// ========= factors , ncr , npr =========
const int N = 1e5 + 5;
ll fact[N], invfact[N];
void factorial()
{
    fact[0] = 1;
    for (int i = 1; i < N; i++)
        fact[i] = mul(i, fact[i - 1]);
    
    invfact[N - 1] = inv(fact[N - 1]);

    for (int i = N - 2; i >= 0; i--)
        invfact[i] = mul(invfact[i + 1], i + 1);
}

ll ncr(int n, int r)
{
    if (r > n || r < 0)
        return 0;

    return mul(mul(fact[n], invfact[r]), invfact[n - r]);
}

ll npr(int n, int r)
{
    if (r > n || r < 0)
        return 0;

    return mul(fact[n], invfact[n - r]);
}
// 