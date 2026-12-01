class Solution {
public:
    int nthUglyNumber(int n, int a, int b, int c) {
        long long ab = lcm(1LL * a, b);
        long long ac = lcm(1LL * a, c);
        long long bc = lcm(1LL * b, c);
        long long abc = lcm(1LL * a, bc);
        auto count_ugly_less = [&](long long x) -> long long {
            long long cnt = (x / a) + (x / b) + (x / c);
            cnt -= ((x / ab) + (x / bc) + (x / ac));
            cnt += (x / abc);
            return cnt;
        };
        long long lo = 1, hi = 2e9, ans = 0;
        while (lo <= hi) {
            long long mid = lo + (hi - lo) / 2;
            if (count_ugly_less(mid) >= n) ans = mid, hi = mid - 1;
            else lo = mid + 1;
        }
        cout << count_ugly_less(ans) << '\n';
        return ans;
    }
};