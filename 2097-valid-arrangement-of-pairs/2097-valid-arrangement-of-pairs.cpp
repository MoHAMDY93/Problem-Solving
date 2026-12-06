class Solution {
public:
    vector<vector<int>> validArrangement(vector<vector<int>>& pairs) {
        unordered_map<int, vector<int>> adj;
        unordered_map<int, int> out, in;
        for (auto& p : pairs) {
            int u = p[0], v = p[1];
            adj[u].push_back(v);
            out[u]++, in[v]++;
        }
        int start = pairs[0][0];
        for (auto& [u, deg] : out) {
            if (deg - in[u] == 1) {
                start = u;
                break;
            }
        }
        vector<vector<int>> ans;
        auto dfs = [&](this auto&& dfs, int u) -> void {
            while (!adj[u].empty()) {
                int v = adj[u].back();
                adj[u].pop_back();
                dfs(v);
                ans.push_back({u, v});
            }
        };
        dfs(start);
        reverse(ans.begin(), ans.end());
        return ans;
    }
};