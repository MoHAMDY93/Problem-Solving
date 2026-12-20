class Solution {
public:
    long long extremumRatioSum(vector<int>& nums) {
        long long ans = 0, cnt = 0;
        int prev = nums[0];
        for (int i : nums) {
            if (i == prev) cnt++;
            else {
                ans += cnt * (cnt + 1) / 2;
                cnt = 1, prev = i;
            }
        } 
        ans += cnt * (cnt + 1) / 2;
        return ans;
    }
};