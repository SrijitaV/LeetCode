class Solution {
public:
    vector<int> arrayChange(vector<int>& nums, vector<vector<int>>& operations) {

        unordered_map<int, int> mp;

        for (int i = 0; i < nums.size(); i++) {
            mp[nums[i]] = i;
        }

        for (int i = 0; i < operations.size(); i++) {

            int oldNum = operations[i][0];
            int newNum = operations[i][1];

            int index = mp[oldNum];

            nums[index] = newNum;

            mp.erase(oldNum);
            mp[newNum] = index;
        }

        return nums;
    }
};