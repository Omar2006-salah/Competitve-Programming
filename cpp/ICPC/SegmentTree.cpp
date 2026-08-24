#include <bits/stdc++.h>
using namespace std;
struct node
{
    int value;
    node(int v)
    {
        value = v;
    };
};
node merge(const node &a , const node &b){
    return node(a.value + b.value);
}
struct segment
{
private:
    int size = 1;
    vector<node> tree;
    int def;
    void build(int x, int lx, int rx, vector<int> &arr)
    {
        if (lx > rx)
            return;
        if (lx == rx)
        {
            if (lx < arr.size())
            {
                tree[x].value = arr[lx];
            }
            return;
        }
        int mid = (lx + rx) / 2;
        build(2 * x + 1, lx, mid, arr);
        build(2 * x + 2, mid + 1, rx, arr);
        tree[x] = merge(tree[2 * x + 1], tree[2 * x + 2]);
    }
    void update(int point, int val, int x, int lx, int rx)
    {
        if (lx > rx)
            return;
        if (lx == rx)
        {
            tree[x].value = val;
            return;
        }
        int mid = (lx + rx) / 2;
        if (point <= mid)
        {
            update(point, val, 2 * x + 1, lx, mid);
        }
        else
        {
            update(point, val, 2 * x + 2, mid + 1, rx);
        }
        tree[x] = merge(tree[2 * x + 1], tree[2 * x + 2]);
    }
    node query(int l, int r, int x, int lx, int rx)
    {
        if (lx > r || rx < l)
            return node(def);
        if (lx >= l && rx <= r)
        {
            return tree[x];
        }
        int mid = (lx + rx) / 2;
        return merge(
            query(l, r, 2 * x + 1, lx, mid),
            query(l, r, 2 * x + 2, mid + 1, rx));
    }

public:
    segment(int n, vector<int> &arr, int def)
    {
        this->def = def;
        while (size < n)
            size *= 2;
        tree.assign(size * 4, node(def));
        build(0, 0, size - 1, arr);
    }
    void update(int idx, int val)
    {
        update(idx, val, 0, 0, size - 1);
    }
    int query(int l, int r)
    {
        return query(l, r, 0, 0, size - 1).value;
    }
};