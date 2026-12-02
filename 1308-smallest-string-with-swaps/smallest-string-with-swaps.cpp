class Solution {
public:
    string smallestStringWithSwaps(string s, vector<vector<int>>& pairs) {
        int n = s.size();
        vector<int> p(n);
        iota(p.begin(), p.end(), 0);

        function<int(int)> find = [&](int x) {
            return p[x] == x ? x : p[x] = find(p[x]);
        };

        for (auto &v : pairs) {
            int a = find(v[0]), b = find(v[1]);
            p[a] = b;
        }

        map<int, vector<int>> mp;
        for (int i = 0; i < n; i++)
            mp[find(i)].push_back(i);

        for (auto &[root, idx] : mp) {
            string t;
            for (int i : idx) t += s[i];
            sort(t.begin(), t.end());

            for (int i = 0; i < idx.size(); i++)
                s[idx[i]] = t[i];
        }

        return s;
    }
};
