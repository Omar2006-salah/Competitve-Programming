#pragma once
#include <bits/stdc++.h>
using namespace std;

/*
    All functions assume:
    - vector is sorted
    - 0-based indexing
*/

namespace BS {

    // ========= BASIC =========

    // first index with value >= x
    int first_ge(const vector<int>& v, int x) {
        int l = 0, r = (int)v.size() - 1, ans = v.size();
        while (l <= r) {
            int mid = l + (r - l) / 2;
            if (v[mid] >= x) {
                ans = mid;
                r = mid - 1;
            } else {
                l = mid + 1;
            }
        }
        return ans;
    }

    // first index with value > x
    int first_gt(const vector<int>& v, int x) {
        int l = 0, r = (int)v.size() - 1, ans = v.size();
        while (l <= r) {
            int mid = l + (r - l) / 2;
            if (v[mid] > x) {
                ans = mid;
                r = mid - 1;
            } else {
                l = mid + 1;
            }
        }
        return ans;
    }

    // last index with value <= x
    int last_le(const vector<int>& v, int x) {
        int l = 0, r = (int)v.size() - 1, ans = -1;
        while (l <= r) {
            int mid = l + (r - l) / 2;
            if (v[mid] <= x) {
                ans = mid;
                l = mid + 1;
            } else {
                r = mid - 1;
            }
        }
        return ans;
    }

    // last index with value < x
    int last_lt(const vector<int>& v, int x) {
        int l = 0, r = (int)v.size() - 1, ans = -1;
        while (l <= r) {
            int mid = l + (r - l) / 2;
            if (v[mid] < x) {
                ans = mid;
                l = mid + 1;
            } else {
                r = mid - 1;
            }
        }
        return ans;
    }

    // ========= COUNTS =========

    // count numbers == x
    int count_equal(const vector<int>& v, int x) {
        return first_gt(v, x) - first_ge(v, x);
    }

    // count numbers < x
    int count_less(const vector<int>& v, int x) {
        return first_ge(v, x);
    }

    // count numbers <= x
    int count_less_equal(const vector<int>& v, int x) {
        return first_gt(v, x);
    }

    // count numbers > x
    int count_greater(const vector<int>& v, int x) {
        return v.size() - first_gt(v, x);
    }

    // count numbers >= x
    int count_greater_equal(const vector<int>& v, int x) {
        return v.size() - first_ge(v, x);
    }

    // ========= NEAREST =========

    // nearest element to x
    int nearest(const vector<int>& v, int x) {
        int idx = first_ge(v, x);
        if (idx == 0) return v[0];
        if (idx == (int)v.size()) return v.back();
        if (abs(v[idx] - x) < abs(v[idx - 1] - x))
            return v[idx];
        return v[idx - 1];
    }

    // nearest smaller or equal
    int nearest_le(const vector<int>& v, int x) {
        int idx = last_le(v, x);
        if (idx == -1) return -1;
        return v[idx];
    }

    // nearest greater or equal
    int nearest_ge(const vector<int>& v, int x) {
        int idx = first_ge(v, x);
        if (idx == (int)v.size()) return -1;
        return v[idx];
    }

    // ========= RANGE =========

    // count elements in range [l, r]
    int count_in_range(const vector<int>& v, int l, int r) {
        if (l > r) return 0;
        return first_gt(v, r) - first_ge(v, l);
    }

    // check if x exists
    bool exists(const vector<int>& v, int x) {
        int idx = first_ge(v, x);
        return idx < (int)v.size() && v[idx] == x;
    }

    // ========= SPECIAL =========

    // first index where v[i] >= i (0-based)
    int first_ge_index(const vector<int>& v) {
        int l = 0, r = (int)v.size() - 1, ans = -1;
        while (l <= r) {
            int mid = (l + r) / 2;
            if (v[mid] >= mid) {
                ans = mid;
                r = mid - 1;
            } else {
                l = mid + 1;
            }
        }
        return ans;
    }

    // maximum element <= x, return value
    int max_le(const vector<int>& v, int x) {
        int idx = last_le(v, x);
        return (idx == -1 ? -1 : v[idx]);
    }

    // minimum element >= x, return value
    int min_ge(const vector<int>& v, int x) {
        int idx = first_ge(v, x);
        return (idx == (int)v.size() ? -1 : v[idx]);
    }

}
