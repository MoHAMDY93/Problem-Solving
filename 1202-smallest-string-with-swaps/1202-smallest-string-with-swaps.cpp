class Solution {
private:
    vector<vector<int>> adj;
    vector<bool> vis;
    string s; 
    void dfs(int u, set<int>& comp) {
        vis[u] = true;
        comp.insert(u);
        for (auto& v : adj[u]) {
            if (!vis[v])
                dfs(v, comp);
        }        
    }
    
public:
    string smallestStringWithSwaps(string s, vector<vector<int>>& pairs) {
        int n = s.size();
        adj.resize(n);
        for (auto& p : pairs) {
            int u = p[0], v = p[1];
            adj[u].push_back(v);
            adj[v].push_back(u);
        }
        vis.assign(n, false);
        string ans(n, ' ');
        for (int u=0 ; u<n ; u++) {
            if (vis[u]) continue;
            set<int> comp;
            dfs(u, comp);
            multiset<int> chars;
            for (int i : comp) chars.insert(s[i]);
            for (int i : comp) {
                ans[i] = (*chars.begin());
                chars.erase(chars.begin());
            }
        }
        return ans;
    }
};