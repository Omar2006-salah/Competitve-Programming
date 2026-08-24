#include <bits/stdc++.h>
using namespace std;
#define int long long
#define all(x) x.begin(), x.end()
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