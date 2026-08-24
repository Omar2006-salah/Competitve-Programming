# BIT

 For Range sum And Update Point
```cpp
struct BIT
{
    int n;
    vector<long long> tree;
    vector<long long> arr;

    BIT(int n)
    {
        this->n = n;
        tree.assign(n + 1, 0);
        arr.assign(n, 0);
    }

    void add(int idx, long long val)
    {
        arr[idx] += val;

        idx++;

        while(idx <= n)
        {
            tree[idx] += val;
            idx += idx & -idx;
        }
    }

    void setVal(int idx, long long val)
    {
        long long diff = val - arr[idx];
        add(idx, diff);
    }

    long long query(int idx)
    {
        idx++;

        long long sum = 0;

        while(idx > 0)
        {
            sum += tree[idx];
            idx -= idx & -idx;
        }

        return sum;
    }

    long long query(int l, int r)
    {
        return query(r) - query(l - 1);
    }
}
```

## BIT For Range Sum And Update Sum

We make it By Using 2 Bit
and Code Become

```cpp
struct RangeBIT
{
    int n;
    BIT bit1, bit2;

    RangeBIT(int n) : n(n), bit1(n), bit2(n) {}

    void add(int l, int r, long long val) // update range 
    {
        bit1.add(l, val);
        bit1.add(r + 1, -val);

        bit2.add(l, val * l);
        bit2.add(r + 1, -val * (r + 1));
    }

    long long prefixSum(int idx)
    {
        long long a = bit1.query(idx);
        long long b = bit2.query(idx);

        return a * (idx + 1) - b;
    }

    long long query(int l, int r) // ask range 
    {
        return prefixSum(r) - prefixSum(l - 1);
    }
}
```
# MonoTonic Stack
Next (Smaller , Greater)

```cpp
vector<int> monotonicStack(const vector<int>& v)
{
    int n = v.size();
    vector<int> res(n, -1);
    stack<int> st;

    for(int i = 0; i < n; i++)
    {
        // Next Smaller  -> v[i] < v[st.top()]
        // Next Greater  -> v[i] > v[st.top()]
        while(!st.empty() && /* condition */)
        {
            res[st.top()] = i;
            st.pop();
        }

        st.push(i);
    }

    return res;
}
```

Prev (Smaller Greater)

```cpp
vector<int> monotonicStack(const vector<int>& v)
{
    int n = v.size();
    vector<int> res(n, -1);
    stack<int> st;

    for(int i = 0; i < n; i++)
    {
        // Previous Smaller -> v[st.top()] >= v[i]
        // Previous Greater -> v[st.top()] <= v[i]
        while(!st.empty() && /* condition */)
            st.pop();

        if(!st.empty())
            res[i] = st.top();

        st.push(i);
    }

    return res;
}
```
# Prefix 2d

```cpp
// grid is 0 index
// put queries is 1 index
vector<vector<long long>> buildPrefix(vector<vector<int>> &grid)
{
    int n = grid.size();
    int m = grid[0].size();

    vector<vector<long long>> pre(n + 1, vector<long long>(m + 1, 0));

    for (int i = 1; i <= n; i++)
    {
        for (int j = 1; j <= m; j++)
        {
            pre[i][j] = grid[i - 1][j - 1]
                      + pre[i - 1][j]
                      + pre[i][j - 1]
                      - pre[i - 1][j - 1];
        }
    }

    return pre;
}
long long query(int x1, int y1, int x2, int y2,
                vector<vector<long long>> &pre)
{
    x1++, y1++, x2++, y2++;

    return pre[x2][y2]
         - pre[x1 - 1][y2]
         - pre[x2][y1 - 1]
         + pre[x1 - 1][y1 - 1];
}
```
