class Solution {
public:
    int minLights(vector<int>& lights) {
        int n = lights.size();
        vector<int> reach(n, -1);
        for (int i = 0; i < n; i++) {
            if (lights[i]) {
                int l = max(0, i - lights[i]);
                int r = min(n - 1, i + lights[i]);
                reach[l] = max(reach[l], r);
            }
        }
        int covered = -1, cnt = 0;
        for (int i = 0; i < n; i++) {
            covered = max(covered, reach[i]);
            if (i > covered) {
                cnt++;
                covered = min(n - 1, i + 2);
            }
        }
        return cnt;
    }
};