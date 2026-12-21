class Solution {
    string a, b;
    int n, m;
    bitset<41 * 41 * 2000> seen;

    bool dfs(int i, int j, int d) {  // d > 0: a is d hidden letters ahead of b
        if (i == n && j == m) return d == 0;
        int key = (i * 41 + j) * 2000 + d + 999;
        if (seen[key]) return false;
        seen[key] = true;
        // only the side that is behind may read a number
        if (d <= 0 && i < n && isdigit(a[i])) {
            for (int k = i, v = 0; k < n && isdigit(a[k]); k++) {
                v = v * 10 + a[k] - '0';
                if (dfs(k + 1, j, d + v)) return true;
            }
            return false;
        }
        if (d >= 0 && j < m && isdigit(b[j])) {
            for (int k = j, v = 0; k < m && isdigit(b[k]); k++) {
                v = v * 10 + b[k] - '0';
                if (dfs(i, k + 1, d - v)) return true;
            }
            return false;
        }
        if (d > 0) return j < m && dfs(i, j + 1, d - 1);
        if (d < 0) return i < n && dfs(i + 1, j, d + 1);
        return i < n && j < m && a[i] == b[j] && dfs(i + 1, j + 1, 0);
    }

public:
    bool possiblyEquals(string s1, string s2) {
        a = s1;
        b = s2;
        n = a.size();
        m = b.size();
        seen.reset();
        return dfs(0, 0, 0);
    }
};