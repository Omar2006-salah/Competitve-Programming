#include <bits/stdc++.h>
using namespace std;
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
int main()
{

    return 0;
}