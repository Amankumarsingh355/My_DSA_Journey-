class Solution {
public:
    bool isPrefixString(string s, vector<string>& words) {
        size_t n = s.size(), i = 0;
        for (std::string& w : words) {
            if (w.size() > n - i) return false;
            for (size_t ptr = 0; ptr < w.size(); ++ptr) {
                if (s[i + ptr] != w[ptr]) return false;
            }
            i += w.size();
            if (i == n) return true;
        }
        return false;
    }
};