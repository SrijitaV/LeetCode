class Solution {
public:
    vector<string> summaryRanges(vector<int>& nums) {
        vector<string> ans;
        int start = 0;
        for (int i = 0; i < nums.size(); i++) {
            if (i == nums.size() - 1 || nums[i + 1] != (long long)nums[i] + 1) {
                string temp;
                if(start == i) { temp = to_string(nums[start]); }
                else {
                    temp = to_string(nums[start]) + "->" + to_string(nums[i]);
                }
                ans.push_back(temp);
                start = i + 1;
            }
        }
        return ans;
    }
};