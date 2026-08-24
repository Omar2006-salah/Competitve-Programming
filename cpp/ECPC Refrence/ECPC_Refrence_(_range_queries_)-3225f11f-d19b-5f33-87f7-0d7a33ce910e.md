# Segment Tree (Update Point)
```cpp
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
```
But for Lazy Seg tree and update range
that the idea is how to 
1- handl lazy
2- update sigle point that have range
3- handle multi lazy
## lazy tree (ex : range sum , update rane)
just be carful about propgate and how to make lazy 
good luck
```
struct node
{
    int value;
    int lazy = 0;
    bool is_lazy = 0;
    node(int v)
    {
        value = v;
    };
};
node merge(const node &a, const node &b)
{
    return node(a.value + b.value);
}
struct segment
{
private:
    int size = 1;
    vector<node> tree;
    int def;
    void propgate(int x, int lx, int rx)
    {
        if(tree[x].is_lazy == false) return;
        int mid = (lx + rx) / 2;
        tree[2*x+1].is_lazy = true;
        tree[2*x+2].is_lazy = true;
        tree[2*x+1].lazy += tree[x].lazy;
        tree[2*x+2].lazy += tree[x].lazy;
        tree[2*x +1].value += (tree[x].lazy * (mid-lx+1));
        tree[2*x + 2].value += (tree[x].lazy * (rx-mid));
        tree[x].is_lazy = false;
        tree[x].lazy = 0;
    }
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
    void update(int l , int r, int val, int x, int lx, int rx)
    {
        propgate(x , lx , rx);
        if (lx > r || rx < l)
            return;
        if (lx >= l && rx <= r)
        {
            // update single point and make lazy
            tree[x].lazy += val;
            tree[x].is_lazy = true;
            tree[x].value += (val * (rx-lx+1));
            return;
        }
        int mid = (lx + rx) / 2;
        update(l , r , val , 2*x + 1 , lx , mid);
         update(l , r , val , 2*x + 2 , mid + 1 , rx);
        tree[x] = merge(tree[2 * x + 1], tree[2 * x + 2]);
    }
    node query(int l, int r, int x, int lx, int rx)
    {
        propgate(x , lx , rx);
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
    void update(int l , int r , int val)
    {
        update(l, r, val, 0 ,  0, size - 1);
    }
    int query(int l, int r)
    {
        return query(l, r, 0, 0, size - 1).value;
    }
};
```
# Sparce Taple :
very very fast for queries
build → log n
query → o(1)
```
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
    return min(a, b);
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
```

# SQRT Decomposition :
debend on splitting Array into Blocks and each Block Have Answer
## Simple sqrt for with no update for answer min answer in range :
```cpp
  // SQ --> ceil(sqrt(n))
  vector<int>block_ans(SQ , inf);
    for(int i = 0; i < n; i++){
        int b_i = i/SQ;
        block_ans[b_i] = merg(block_ans[b_i] , arr[i]);
    }
    auto query = &{
        // left
        int res = inf;
        while(l<= r && l%SQ){
            res = merg(res , arr[l]);
            l++;
        }
        // blocks
        while(l + SQ - 1 <= r){
            res = merg(res , block_ans[l/SQ]);
            l +=SQ;
        }
        // end
        while(l <= r){
            res = merg(res , arr[l]);
            l++;
        }
        return res;
    };
```
We can Use Binary Search Tricks on Sqrt decompostion it is very nice
# Mo Algorithm :
### With hilbertOrder
```
inline int64_t hilbertOrder(int x, int y, int pow = 21, int rotate = 0) {
	if (pow == 0) {
		return 0;
	}
	int hpow = 1 << (pow-1);
	int seg = (x < hpow) ? (
		(y < hpow) ? 0 : 3
	) : (
		(y < hpow) ? 1 : 2
	);
	seg = (seg + rotate) & 3;
	const int rotateDelta[4] = {3, 0, 0, 1};
	int nx = x & (x ^ hpow), ny = y & (y ^ hpow);
	int nrot = (rotate + rotateDelta[seg]) & 3;
	int64_t subSquareSize = int64_t(1) << (2*pow - 2);
	int64_t ans = seg * subSquareSize;
	int64_t add = hilbertOrder(nx, ny, pow-1, nrot);
	ans += (seg == 1 || seg == 2) ? add : (subSquareSize - add - 1);
	return ans;
}
struct query{
    int l , r , idx ; int64_t order;
    query(){

    }
    query(int le , int re , int ide){
        l=le;
        r=re;
        idx=ide;
        order = hilbertOrder(l,r);
    }
    bool operator <(const query &other)const{
        return order < other.order;
    };
};
// Try to make add at most logn
void add(int i){

}
void rmv(int i){

}
void Mo(vector<query> &qss) {
    sort(qss.begin(), qss.end());

    int L = 0, R = -1;
    vector<int> ans(qss.size());

    for (int i = 0; i < (int)qss.size(); i++) {
        int l = qss[i].l;
        int r = qss[i].r;
        
        while (L > l) add(--L);
        while (R < r) add(++R);
        while (L < l) rmv(L++);
        while (R > r) rmv(R--);

        ans[qss[i].idx] = 0; // <- replace with your current answer
    }
    // output answers
    for (auto x : ans) {
        cout << x << "\n";
    }
}
```
### if we cant to use mo algorithm with out hilpernate :
sort by sqrt then by Right asc
```
    sort(all(qs), &
         {
        if(a.blk_id != b.blk_id){
            return a.blk_id < b.blk_id;
        }
        return a.r < b.r; });
```

