class Solution {
public:
    int countSubarrays(vector<int>& nums) {

        // Har element ki frequency store karne ke liye hashmap
        unordered_map<int, int> mp;

        // Puri array ko ek baar traverse karenge
        for (int i = 0; i < nums.size(); i++) {

            // Current element ki frequency 1 se badhayenge
            mp[nums[i]]++;
        }

        // Agar koi element k baar aata hai,
        // toh usse k-1 valid subarrays banenge

        // nums.size() = Total number of elements
        // mp.size() = Total number of unique elements

        // Total elements - Unique elements = Valid subarrays
        return nums.size() - mp.size();

        // TC: O(n) average - Array ko sirf ek baar traverse kar rahe hain
// SC: O(n) - Worst case mein saare elements unique honge aur hashmap mein store honge
    }
};