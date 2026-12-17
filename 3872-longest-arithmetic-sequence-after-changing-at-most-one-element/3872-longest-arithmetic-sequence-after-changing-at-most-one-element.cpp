class Solution {
public:
    int longestArithmetic(vector<int>& nums) {
        int n = nums.size();

        vector<int> left(n, 2), right(n, 2);

        // Longest arithmetic subarray ending at i
        for (int i = 2; i < n; i++) {
            if (nums[i] - nums[i - 1] == nums[i - 1] - nums[i - 2]) {
                left[i] = left[i - 1] + 1;
            }
        }

        // Longest arithmetic subarray starting at i
        for (int i = n - 3; i >= 0; i--) {
            if (nums[i + 1] - nums[i] == nums[i + 2] - nums[i + 1]) {
                right[i] = right[i + 1] + 1;
            }
        }

        int ans = 2;

        // No replacement
        for (int i = 0; i < n; i++) {
            ans = max(ans, left[i]);
        }

        // Replace the first element
        for (int i = 1; i < n; i++) {
            int d = nums[i + 1 < n ? i + 1 : i] - nums[i];

            if (i + 1 < n && 
                nums[i + 1] - nums[i] == d) {
                ans = max(ans, right[i] + 1);
            }
        }

        // Replace a middle element
        for (int i = 1; i < n - 1; i++) {
            int diff = nums[i + 1] - nums[i - 1];

            if (diff % 2 == 0) {
                int d = diff / 2;

                int l = 1, r = 1;

                if (i >= 2 && nums[i - 1] - nums[i - 2] == d)
                    l = left[i - 1];

                if (i + 2 < n && nums[i + 2] - nums[i + 1] == d)
                    r = right[i + 1];

                ans = max(ans, l + 1 + r);
            }
        }

        // Replace the last element
        for (int i = 0; i < n - 1; i++) {
            ans = max(ans, left[i] + 1);
        }

        return min(ans, n);
    }
};