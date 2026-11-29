class DSU {
  private:
	vector<int> parents;
	vector<int> sizes;

  public:
	DSU(int size) : parents(size), sizes(size, 1) {
		for (int i = 0; i < size; i++) { parents[i] = i; }
	}

	/** @return the "representative" node in x's component */
	int find(int x) { return parents[x] == x ? x : (parents[x] = find(parents[x])); }

	/** @return whether the merge changed connectivity */
	bool unite(int x, int y) {
		int x_root = find(x);
		int y_root = find(y);
		if (x_root == y_root) { return false; }

		if (sizes[x_root] < sizes[y_root]) { swap(x_root, y_root); }
		sizes[x_root] += sizes[y_root];
		parents[y_root] = x_root;
		return true;
	}

	/** @return whether x and y are in the same connected component */
	bool connected(int x, int y) { return find(x) == find(y); }
};

class Solution {
public:
    vector<bool> friendRequests(int n, vector<vector<int>>& restrictions, vector<vector<int>>& requests) {
        DSU dsu(n);
        vector<bool> ans;
        for (auto& req : requests) {
            int u = dsu.find(req[0]), v = dsu.find(req[1]);
            bool ok = true;
            for (auto& res : restrictions) {
                int x = dsu.find(res[0]);
                int y = dsu.find(res[1]);
                if ((x == u && y == v) ||
                    (x == v && y == u)) {
                    ok = false;
                    break;
                }
            }
            ans.push_back(ok);
            if (ok) dsu.unite(u, v);
        }
        return ans;
    }
};