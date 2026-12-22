class Solution {
public:
    int minDeletion(string s, int k) {
        int freq[26]{};
        int distinct = 0;
        for (char c : s) {
            freq[c - 'a']++;
            if (freq[c - 'a'] == 1) distinct++;
        }
        if (distinct <= k) return 0;
        int ans = 0;
        sort(freq , freq + 26);
        for (int c = 0 ; distinct > k ; c++) {
            if (freq[c]) ans += freq[c], distinct--;
        }
        return ans;
    }
};