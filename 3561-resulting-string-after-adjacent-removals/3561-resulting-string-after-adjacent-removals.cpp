class Solution {
public:
    string resultingString(string s) {
        string stack;
        for (char c : s) {
            if (stack.empty()) 
                stack.push_back(c);
            else {
                if (((c - 'a') + 1) % 26 == stack.back() - 'a' || ((stack.back() - 'a') + 1) % 26 == c - 'a') 
                    stack.pop_back();
                else 
                    stack.push_back(c);
            }
        }
        return stack;
    }
};