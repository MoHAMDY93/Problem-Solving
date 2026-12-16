class Solution {
public:
    int longestSubarray(vector<int>& nums) {
        int n = nums.size();
        int ans = 1;
        int p_elem = nums[0], cnt = 0;
        int p_seg_end = INT_MIN, p_seg_second_last = INT_MIN;
        int p_cnt = 0, c_seg_start = nums[0], c_seg_second = INT_MIN;
        for (int idx = 0; idx < n; idx++) {
            int i = nums[idx];
            if (i >= p_elem) {
                cnt++;
            }
            else {
                ans = max(ans, cnt);
                ans = max(ans, cnt + 1);
                if (p_seg_end != INT_MIN) {
                    if (p_seg_end <= c_seg_second ||
                        p_seg_second_last <= c_seg_start) {
                        ans = max(ans, cnt + p_cnt);
                    }
                }

                p_seg_end = p_elem;
                p_seg_second_last = (cnt >= 2 ? nums[idx - 2] : INT_MIN);
                p_cnt = cnt;
                c_seg_start = i;
                c_seg_second = (idx + 1 < n ? nums[idx + 1] : INT_MIN);
                cnt = 1;
            }
            p_elem = i;
        }
        ans = max(ans, cnt);
        if (cnt < n) ans = max(ans, cnt + 1);
        if (p_seg_end != INT_MIN) {
            if (p_seg_end <= c_seg_second ||
                p_seg_second_last <= c_seg_start) {
                ans = max(ans, cnt + p_cnt);
            }
        }
        return ans;
    }
};