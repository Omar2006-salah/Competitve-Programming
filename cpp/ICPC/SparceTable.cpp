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
// ============ MAIN SOLUTION ============
const int N = 2e5 + 5;
ll LOG[N];
void pre_count()
{
    LOG[1] = 0;
    for (int i = 2; i < N; i++)
    {
        LOG[i] = LOG[i >> 1] + 1;
    }
}
int merge(int a, int b)
{
    return max(a, b);
}
vector<vector<int>> buildSp(const vector<int> &nums)
{
    pre_count();
    int n = nums.size();
    int maxLog = __lg(n) + 1;

    vector<vector<int>> SP(maxLog, vector<int>(n));
    SP[0] = nums;

    for (int bit = 1; bit < maxLog; bit++)
    {
        for (int i = 0; i + (1 << bit) <= n; i++)
        {
            SP[bit][i] = merge(
                SP[bit - 1][i],
                SP[bit - 1][i + (1 << (bit - 1))]
            );
        }
    }

    return SP;
}
// Sparce Table Ends Here And Start Querying
int query(int l, int r, vector<vector<int>> &sp)
{
    int pw = LOG[r - l + 1];
    return merge(sp[pw][l], sp[pw][r - (1ll << pw) + 1]);
}