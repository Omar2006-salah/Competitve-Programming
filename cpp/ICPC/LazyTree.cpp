#include <bits/stdc++.h>
using namespace std;
// query range sum , add range
struct node
{
    int value;
    int lazy;
    bool is_lazy;
    node(int v)
    {
        value = v;
        lazy=0;
        is_lazy=false;
    };
    // make node lazy
    // very impostant ( Hard State)
    // think about update onde singel node that have range 4 
    void make_lazy(int lx,int rx , int val){
        lazy = val;
        value += ((rx-lx)+1)*val;
        is_lazy=true;
    }
    void cancel_lazy(){
        lazy=0;
        is_lazy=false;
    }
};
struct segment
{
private:
    int size = 1;
    vector<node> tree;
    int def;
    function<node(const node &a, const node &b)> merge;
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
    void propagate(int x , int lx,int rx){
        if(lx==rx || !tree[x].is_lazy){
            return;
        }
        // push lazy
        int mid = (rx+lx)/2;
        tree[2*x+1].make_lazy(lx,mid,tree[x].lazy);
        tree[2*x+2].make_lazy(mid+1,rx,tree[x].lazy);
        tree[x].cancel_lazy();
    }
    void update(int l , int r  , int val, int x, int lx, int rx)
    {
        propagate(x,lx,rx);
        if (lx > r || rx < l) return;
        if (lx >= l && rx <= r){
        tree[x].make_lazy(lx,rx,val);
        return;
        }
        else{
            int mid = (lx+rx)/2;
            // update left
            update(l,r,val,2*x+1,lx,mid);
            // update right
             update(l,r,val,2*x+2,mid+1,rx);
        }
        // backtrack merge
        tree[x] = merge(tree[2*x+1] , tree[2*x+2]);
    }
    node query(int l, int r, int x, int lx, int rx)
    {
        propagate(x,lx,rx);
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
    segment(vector<int> &arr, function<node(const node &a, const node &b)> op, int def)
    {
        int n = arr.size();
        this->def = def;
        merge = op;
        while (size < n)
            size *= 2;
        tree.assign(size * 4, node(def));
        build(0, 0, size - 1, arr);
    }
    void update(int l , int r ,  int val)
    {
        update(l,r, val, 0, 0, size - 1);
    }
    int query(int l, int r)
    {
        return query(l, r, 0, 0, size - 1).value;
    }
};