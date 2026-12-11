
class Solution {
public:
    bool canMakeSubsequence(string s, string t) {
        int n = s.size();
        int m = t.size();

        if (n > m) return false;

        vector<int> pre(n + 1, 0);
        vector<int> suf(n + 1, 0);

        // Match s from left to right
        int j = 0;
        for (int i = 0; i < n; i++) {
            while (j < m && s[i] != t[j]) {
                j++;
            }

            if (j < m) {
                pre[i + 1] = j + 1;
                j++;
            } else {
                pre[i + 1] = m + 1;
            }
        }

        // Match s from right to left
        j = m - 1;
        for (int i = n - 1; i >= 0; i--) {
            while (j >= 0 && s[i] != t[j]) {
                j--;
            }

            if (j >= 0) {
                suf[i] = j;
                j--;
            } else {
                suf[i] = -1;
            }
        }

        // Try replacing each character of s
        for (int i = 0; i < n; i++) {
            if (pre[i] < m && 
                (i == n - 1 || suf[i + 1] > pre[i])) {
                return true;
            }
        }

        return false;
    }
};
