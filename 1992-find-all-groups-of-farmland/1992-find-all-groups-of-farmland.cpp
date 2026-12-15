class Solution {
public:
    vector<vector<int>> findFarmland(vector<vector<int>>& land) {
        int n = land.size(), m = land[0].size();
        vector<vector<int>> ans;
        vector<vector<bool>> vis(n, vector<bool>(m , false));
        for (int i=0 ; i<n ; i++) {
            for (int j=0 ; j<m ; j++) {
                if (vis[i][j] || !land[i][j]) continue;
                int rs = i, cs = j, re, ce;
                queue<pair<int , int>> q;
                q.push({i, j});
                vis[i][j] = true;
                while (!q.empty()) {
                    auto [x, y] = q.front(); q.pop();
                    re = x, ce = y;
                    if (0 <= x+1 && x+1 < n && !vis[x+1][y] && land[x+1][y]) {
                        vis[x+1][y] = true;
                        q.push({x+1, y});
                    }
                    if (0 <= y+1 && y+1 < m && !vis[x][y+1] && land[x][y+1]) {
                        vis[x][y+1] = true;
                        q.push({x, y+1});
                    }
                }
                ans.push_back({rs, cs, re, ce});
            }
        }
        return ans;
    }
};