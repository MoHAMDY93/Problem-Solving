class Solution {
public:
    bool matchReplacement(string s, string sub, vector<vector<char>>& mappings) {
        bool can[128][128] = {};
        for (auto v : mappings) {
            can[v[0]][v[1]] = true;
        }
        // for (auto[c, v] : mp) {
        //     cout << c << '\n';
        //     for (auto i : v) cout << i << ' ';
        //     cout << '\n'; 
        // }
        int n = s.size(), m = sub.size();
        vector<vector<bool>> memo(n, vector<bool>(m, false));
        auto vis = memo;
        auto dp = [&](this auto&& dp, int i, int j) -> bool {
            if (j == m) return true;
            if (i == n) return false;
            
            if (vis[i][j]) return memo[i][j];
            vis[i][j] = true;

            bool ret = false;

            // check if there is a match
            if (s[i] == sub[j] || can[sub[j]][s[i]]) ret |= dp(i+1, j+1);

            return memo[i][j] = ret;
        };
        for (int i=0 ; i<n ; i++) {
            if (dp(i, 0)) return true;
        }
        return false;
    }
};