class Solution {
public:
    vector<int> arrayChange(vector<int>& nums,
                            vector<vector<int>>& operations) {
        unordered_map<int, int> mp;
        for (int i = 0; i < nums.size(); i++)
            mp[nums[i]] = i;
        for (auto& op : operations) {
            int u = op[0], v = op[1];
            nums[mp[u]] = v;
            mp[v] = mp[u];
            mp.erase(u);
            // for (auto i : nums) cout << i << ' ';
            // cout << '\n';
        }
        return nums;
    }
};