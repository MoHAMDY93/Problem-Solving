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
    string smallestStringWithSwaps(string s, vector<vector<int>>& pairs) {
        int n = s.size();
        DSU dsu(n);
        for (auto& pair : pairs) {
            int u = pair[0], v = pair[1];
            dsu.unite(u, v);
        }
        unordered_map<int, multiset<char>> buckets;
        for (int i=0 ; i<n ; i++) {
            buckets[dsu.find(i)].insert(s[i]);
        }
        // cout << "done" << endl;
        // for (int i=0 ; i<n ; i++) {
        //     cout << dsu.find(i) << ' ' << buckets[dsu.find(i)].size() << '\n';
        // }
        string ans;
        for (int i=0 ; i<n ; i++) {
            auto it = buckets[dsu.find(i)].begin();
            ans.push_back(*it);
            buckets[dsu.find(i)].erase(it);
        }
        return ans;
    }
};