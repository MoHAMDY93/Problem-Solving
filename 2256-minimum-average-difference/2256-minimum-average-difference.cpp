class Solution {
public:
    int minimumAverageDifference(vector<int>& nums) {
        int n = nums.size();
        vector<long long> pref(nums.begin(), nums.end());
        for (int i=1 ; i<n ; i++) pref[i] += pref[i-1];
        long long mn = INT_MAX, ans = -1;
        for (int i=0 ; i<n ; i++) {
            long long p_avg = (pref[i] / (i+1));
            long long s_avg = (i == n - 1 ? 0 : ((pref[n-1] - pref[i]) / (n - i - 1)));
            // cout << pref[n-1] << ' ' << pref[i] << ' ' << (n - i - 1) << '\n';
            long long val = abs(p_avg - s_avg);
            // cout << p_avg << ' ' << s_avg << '\n'; 
            if (val < mn) mn = val, ans = i;
        }
        return ans;
    }
};