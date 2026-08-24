
# Hashing 

Base Important Code For hashing

```cpp
int add(int a, int b) { return (a % MOD + b % MOD) % MOD; } 

int sub(int a, int b) { return ((a % MOD - b % MOD) + MOD) % MOD; }

int mul(int a, int b) { return ((a % MOD) * (b % MOD)) % MOD; }
int power(int a, int b)
{
    int res = 1;
    while (b)
    {
        if (b & 1) res = mul(res, a);
        a = mul(a, a);
        b >>= 1;
    }
    return res;
}

int inv(int a) { return power(a, MOD - 2); }

int divide(int a, int b) { return mul(a, inv(b)); }
mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());
int base = uniform_int_distribution<int>(256, MOD - 2)(rng);
```
# Polly hash
if we have Word Like "ABC"

Forward Hash --> A * Base power 0 + B * Base Power 1 + C * Base Power 2

Reverse Hash --> A * Base power 2 + B * Base Power 1 + C * Base Power 0

## Code Polly Hash

```cpp
// Forward Hash for string
int hash(string &a){
    int res = 0;
    int n = a.size();
    for(int i = 0; i < n; i++){
        int vl = mul(a[i]  , power(base , i) );
        res = add(res , vl);
    }
    return res;
}
```

# Sliding Window Hash for Pattern

```cpp
int count_pattern(string &s, string &pattern) {
    int n = pattern.size();

    int original_hash = hash(pattern);
    int l = 0, r = n - 1;

    string win = s.substr(0, n);
    int win_hash = hash(win);
    int count = 0;
    while (true) {
        // check current window
        if (win_hash == original_hash)
            count++;
        // no more windows
        if (r == s.size() - 1)
            break;
        // remove first character
        win_hash = sub(
            win_hash,
            mul(s[l], power(base, 0))
        );

        l++;

        // shift positions
        r++;

        // divide by base
        win_hash = divide(win_hash, base);

        // add new character
        win_hash = add(
            win_hash,
            mul(s[r], power(base, n - 1))
        );
    }
    return count;
}
```
# Prefix Hash And Get Range Hash

```cpp
// ==================== PREFIX HASH ====================

// 0-based indexing
// pref[i] = hash of s[0 ... i]

vector<long long> pref;

// pref[i] = s[0] * base^0
//         + s[1] * base^1
//         + ...
//         + s[i] * base^i

void build_hash(string &s)
{
    int n = s.size();

    pref.resize(n);

    pref[0] = s[0];

    for (int i = 1; i < n; i++)
    {
        pref[i] = add(
            pref[i - 1],
            mul(s[i], power(base, i))
        );
    }
}


// ==================== GET RANGE HASH ====================

// get hash of s[l ... r]
// returns hash as if the substring starts from power 0

long long get_hash(int l, int r)
{
    long long h = pref[r];

    if (l > 0)
    {
        h = sub(
            h,
            pref[l - 1]
        );
    }

    // currently:
    // s[l] * base^l + s[l+1] * base^(l+1) + ...

    // shift it back to:
    // s[l] * base^0 + s[l+1] * base^1 + ...

    h = divide(h, power(base, l));

    return h;
}
```

 For Palindrom You can Use reverse string and compare hashing 
 # Strong Hash (K Hash)
 We Just Using More Mods And More Bases For Hashing

 Example For Prefix Hashing In K Hash

```cpp
const int K = 4;
int Mods[K] = [
    1e9 + 9 ,
    1e9 + 11 , 
    1e9 + 13 ,
    1e9 + 17
];
int Bases[K] = [
    uniform_int_distribution<int>(256, MOD - 2)(rng) ,
    uniform_int_distribution<int>(256, MOD - 2)(rng) , 
    uniform_int_distribution<int>(256, MOD - 2)(rng) , 
    uniform_int_distribution<int>(256, MOD - 2)(rng)
];
vector<vector<long long>> pref(K , vector<long long>);
void build_hash(string &s)
{
    for(int j = 0; j < K; j++){
            int n = s.size();

    pref[j].resize(n);

    pref[j][0] = s[0];

    for (int i = 1; i < n; i++)
    {
        MOD = Mods[j];
        pref[j][i] = add(
            pref[j][i - 1],
            mul(s[i], power(Bases[j], i)) // change Mod Here
            // Mod will not be const
        );
    }
    }

}
// get hash of the k hash
long long get_hash(int l, int r , int k)
{
    long long h = pref[k][r];
    MOD = Mods[k];
    if (l > 0)
    {
        h = sub(
            h,
            pref[l - 1]
        );
    }

    h = divide(h, power(Bases[K], l));

    return h;
}
```
