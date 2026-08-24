
# Important Code

```cpp
vector<int> getDivisors(int n)
{
    vector<int> divisors;
    for (int i = 1; i * i <= n; ++i)
    {
        if (n % i == 0)
        {
            divisors.push_back(i);
            if (i * i != n)
            {
                divisors.push_back(n / i);
            }
        }
    }
    return divisors;
}
bool is_prime(int n)
{
    if (n < 2)
        return false;
    for (int i = 2; i * i <= n; ++i)
    {
        if (n % i == 0)
            return false;
    }
    return true;
}
vector<int> prime_factors(int n)
{
    vector<int> v;
    for (int i = 2; i * i <= n; ++i)
    {
        while (n % i == 0)
        {
            v.push_back(i);
            n /= i;
        }
    }
    if (n > 1)
        v.push_back(n);
    return v;
}
vector<bool> my_sieve()
{
    int n = 100000000;
    vector<bool> v(n + 1, true);
    v[0] = v[1] = false;
    for (int i = 2; i * i <= n; i++)
    {
        if (v[i])
        {
            for (int j = i * i; j <= n; j += i)
            {
                v[j] = false;
            }
        }
    }
    return v;
}
ll fast_power(int n, int b, ll Mod)
{
    ll res = 1;
    ll base = n % Mod;
    while (b > 0)
    {
        if (b % 2 == 1)
            res = (res * base) % Mod;
        base = (base * base) % Mod;
        b /= 2;
    }
    return res;
}
ll fast_power(int n, int b)
{
    ll res = 1;
    ll base = n;
    while (b > 0)
    {
        if (b % 2 == 1)
            res = (res * base);
        base = (base * base);
        b /= 2;
    }
    return res;
}
void seive_ln()
{
    const int N = 10000000;
    vector<int> lp(N + 1); // small prime divide x
    vector<int> pr; // primes
    for (int i = 2; i <= N; ++i)
    {
        if (lp[i] == 0)
        {
            lp[i] = i;
            pr.push_back(i);
        }
        for (int j = 0; i * pr[j] <= N; ++j)
        {
            lp[i * pr[j]] = pr[j];
            if (pr[j] == lp[i])
            {
                break;
            }
        }
    }
}
```
## Chicken McNugget Theorem
The Last Number is X * Y - X - Y
as X and Y are Coprime