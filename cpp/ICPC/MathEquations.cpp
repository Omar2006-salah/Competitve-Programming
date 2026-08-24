#include <iostream>
#include <cmath>
#include<vector>
using namespace std;
#define MOD 1000000007
typedef long long ll;
long long Get_Position_Term_inArthimitec(long long first, long long diff, long long count) {
    return first + (count - 1) * diff;
}
long long GetSum(long long first, long long diff, long long count)
{
    long long last = Get_Position_Term_inArthimitec(first, diff, count);

    if (count % 2 == 0)
        return (count / 2) * (first + last);
    else
        return count * ((first + last) / 2);
}
// Fast Sum of first n natural numbers = n * (n + 1) / 2
long long Fast_Sum_Natural_Numbers(long long n) {
    return n * (n + 1) / 2;
}
long long NumberOFTermsInArthimiticSequeancr(long long first, long long diff, long long last) {
    return ((last - first) / diff) + 1;
}
// Gemotry Formulas: [a ,  a*r , a*r^2 , .... , a*r^(n-1)]
// the nth term = a * r^(n-1)
long long Get_position_term_in_geomtry(long long first, long long diff , long long count){
    return first * pow(diff , count - 1);
}
// Get Sum 
long long geometricSum(long long a, long long r, long long n)
{
    if (r == 1)
        return a * n;
    long long sum = a * (1 - pow(r, n)) / (1 - r);

    return sum;
}
string multiply_ll(long long a, long long b)
{
    
    bool neg = false;
    if (a < 0) neg = !neg, a = -a;
    if (b < 0) neg = !neg, b = -b;

    string s = to_string(a);
    string t = to_string(b);

    int n = s.size(), m = t.size();
    vector<int> res(n + m, 0);

   
    for (int i = n - 1; i >= 0; i--)
    {
        for (int j = m - 1; j >= 0; j--)
        {
            int mul = (s[i] - '0') * (t[j] - '0');
            int sum = mul + res[i + j + 1];

            res[i + j + 1] = sum % 10;
            res[i + j] += sum / 10;
        }
    }

    string ans = "";
    int i = 0;
    while (i < res.size() && res[i] == 0) i++;

    if (i == res.size()) return "0";

    if (neg) ans.push_back('-');
    for (; i < res.size(); i++)
        ans.push_back(res[i] + '0');

    return ans;
}

long long SumSqueries(int n){
    return (1ll * n * (n + 1) * (2 * n + 1)) / 6;
}
// Distance between two points in 2D plane
int Distance_between_two_points(int x1, int y1, int x2, int y2) {
    return sqrt(pow(x2 - x1, 2) + pow(y2 - y1, 2));
}
inline int modmul(int a, int b) {
    return (a * b) % MOD;
}
struct Matrix {
    int a[2][2];
 
    Matrix() {
        a[0][0] = a[0][1] = a[1][0] = a[1][1] = 0;
    }
 
    Matrix(int aa, int ab, int ba, int bb) {
        a[0][0] = (aa % MOD + MOD) % MOD;
        a[0][1] = (ab % MOD + MOD) % MOD;
        a[1][0] = (ba % MOD + MOD) % MOD;
        a[1][1] = (bb % MOD + MOD) % MOD;
    }
 
    static Matrix identity() {
        return Matrix(1, 0, 0, 1);
    }
 
    Matrix operator*(const Matrix &o) const {
        Matrix res;
        res.a[0][0] = (modmul(a[0][0], o.a[0][0]) + modmul(a[0][1], o.a[1][0])) % MOD;
        res.a[0][1] = (modmul(a[0][0], o.a[0][1]) + modmul(a[0][1], o.a[1][1])) % MOD;
        res.a[1][0] = (modmul(a[1][0], o.a[0][0]) + modmul(a[1][1], o.a[1][0])) % MOD;
        res.a[1][1] = (modmul(a[1][0], o.a[0][1]) + modmul(a[1][1], o.a[1][1])) % MOD;
        return res;
    }
 
    void print() const {
        cout << a[0][0] << " " << a[0][1] << "\n";
        cout << a[1][0] << " " << a[1][1] << "\n";
    }
};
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