class Solution {
public:
    bool matchReplacement(string s, string sub, vector<vector<char>>& mappings) {
        bool can[128][128] = {};
        for (auto v : mappings) {
            can[v[0]][v[1]] = true;
        }
        int n = s.size(), m = sub.size();
        for (int i = 0 ; i + m <= n ; i++) {
            bool ok = true;
            for (int j = 0 ; j < m ; j++) {
                if (s[i + j] == sub[j] || can[sub[j]][s[i + j]]) continue;
                ok = false;
                break;
            }
            if (ok) return true;
        }
        return false;
    }
};