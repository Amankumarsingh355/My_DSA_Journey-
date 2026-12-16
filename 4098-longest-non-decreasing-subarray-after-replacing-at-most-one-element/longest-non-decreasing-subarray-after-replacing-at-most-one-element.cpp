class Solution {
    int forward(int i, int fl, vector<int>& nums, vector<vector<int>>& dp) {
        if (i + 1 == nums.size())
            return 1;
        if (dp[i][fl] != -1)
            return dp[i][fl];
        int ans = 0;
        if (nums[i] > nums[i + 1]) {
            if (!fl)
                return 1;
            swap(nums[i], nums[i + 1]);
            ans = max(ans, forward(i + 1, 0, nums, dp) + 1);
            swap(nums[i], nums[i + 1]);
        } else
            ans = max(ans, forward(i + 1, fl, nums, dp) + 1);
        return dp[i][fl] = ans;
    }
    int backward(int i, int fl, vector<int>& nums, vector<vector<int>>& dp) {
        if (i == 0)
            return 1;
        if (dp[i][fl] != -1)
            return dp[i][fl];
        int ans = 0;
        if (nums[i] < nums[i - 1]) {
            if (!fl)
                return 1;
            swap(nums[i], nums[i - 1]);
            ans = max(ans, backward(i - 1, 0, nums, dp) + 1);
            swap(nums[i], nums[i - 1]);
        } else
            ans = max(ans, backward(i - 1, fl, nums, dp) + 1);
        return dp[i][fl] = ans;
    }

public:
    int longestSubarray(vector<int>& nums) {
        vector<vector<int>> fordp(nums.size(), vector<int>(2, -1)),
            backdp(nums.size(), vector<int>(2, -1));
        int ans = 0;
        for (int i = 0; i < nums.size(); i++) {
            ans = max(ans, forward(i, 1, nums, fordp));
            ans = max(ans, backward(nums.size() - i - 1, 1, nums, backdp));
        }
        return ans;
    }
};