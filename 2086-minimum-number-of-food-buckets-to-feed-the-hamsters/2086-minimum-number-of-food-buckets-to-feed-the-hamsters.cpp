class Solution {
public:
    int minimumBuckets(string hamsters) {
        int n = hamsters.size();
        vector<vector<int>> memo(n, vector<int> (2, -1));
        auto dp = [&](this auto&& dp, int i, int before) -> int {
            if (i >= n) return 0;
            auto& ret = memo[i][before];
            if (~ret) return ret;
            /*
                if this is an empty cell:
                    then we will have two options:
                        either put food there and go to next with before = 1
                        or leave it empty
                else:
                    there is a hamster that must be fed here,
                    then if before is already has food "
                        so that is ok, no need to put extra food
                    else :
                        we should check is the next cell is empty:
                            if so we put food there and move to the cell after next with set before
                        else:
                            that is a dead end already
            */

            if (hamsters[i] == '.')
                ret = min(1 + dp(i+1, 1), dp(i+1, 0));
            else {
                if (before) ret = dp(i+1, 0);
                else {
                    if (i+1 >= n || hamsters[i+1] != '.') return INT_MAX / 4;
                    ret = 1 + dp(i+2, 1);
                }
            } 
            return ret;
        };
        int ans = dp(0, 0);
        return ans >= INT_MAX / 4 ? -1 : ans;
    }
};