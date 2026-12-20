
class Solution {
public:
    long long subArrayRanges(vector<int>& nums) {
        int n = nums.size();

        long long sumMax = 0;
        long long sumMin = 0;

        stack<int> st;

        // Calculate contribution as maximum
        for (int i = 0; i <= n; i++) {

            while (!st.empty() &&
                   (i == n || nums[st.top()] <= nums[i])) {

                int mid = st.top();
                st.pop();

                int left = st.empty() ? -1 : st.top();

                long long l = mid - left;
                long long r = i - mid;

                sumMax += (long long)nums[mid] * l * r;
            }

            st.push(i);
        }

        while (!st.empty()) st.pop();

        // Calculate contribution as minimum
        for (int i = 0; i <= n; i++) {

            while (!st.empty() &&
                   (i == n || nums[st.top()] >= nums[i])) {

                int mid = st.top();
                st.pop();

                int left = st.empty() ? -1 : st.top();

                long long l = mid - left;
                long long r = i - mid;

                sumMin += (long long)nums[mid] * l * r;
            }

            st.push(i);
        }

        return sumMax - sumMin;
    }
};
