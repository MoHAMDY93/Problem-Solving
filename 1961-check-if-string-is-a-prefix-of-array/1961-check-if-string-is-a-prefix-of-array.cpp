class Solution {
public:
    bool isPrefixString(string s, vector<string>& words) {
        string t;
        for (auto& w : words) {
            t.append(w);
            if (s == t) return true;
            if (t.size() > s.size()) break;
        }   
        return false;
    }
};