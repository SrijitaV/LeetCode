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
        // SC: O(n) - Worst case mein saare elements unique honge aur hashmap
        // mein store honge
    }
};

/*

// APPROACH 1: BRUTE FORCE

// Intuition:
// Har element ko subarray ka starting point maanenge.
// Phir uske aage usi element ka next occurrence dhundhenge.
// Jaise hi same element milega, answer increment karke break kar denge.
// Break isliye kyunki hume exactly 2 occurrences chahiye.
// Agar aage aur same element mila toh 3 occurrences ho jayenge.

class Solution {
public:
    int countSubarrays(vector<int>& nums) {
        int ans = 0;

        // Starting element select karenge
        for(int i = 0; i < nums.size(); i++) {

            // Next same element dhundhenge
            for(int j = i + 1; j < nums.size(); j++) {

                // Valid subarray mil gaya
                if(nums[i] == nums[j]) {
                    ans++;
                    break;
                }
            }
        }

        return ans;
    }
};

// TC: O(n²) - Worst case mein dono loops pura chalenge (TLE possible)
// SC: O(1) - Koi extra data structure use nahi kiya

*/

/*
// APPROACH 2: SORTING

// Intuition:
// Agar koi element k baar occur hota hai toh usse k-1
// valid subarrays banenge.
// Array sort karne se saare same elements adjacent aa jayenge.
// Har adjacent duplicate ke liye answer increment karenge.
// Sorting se original order change hoga lekin frequency same rahegi,
// isliye total answer bhi same rahega.

// Example:
// nums = [1,2,1,2,1]
// Sorted = [1,1,1,2,2]
// 1 ki frequency = 3 -> 3-1 = 2
// 2 ki frequency = 2 -> 2-1 = 1
// Answer = 2+1 = 3

class Solution {
public:
    int countSubarrays(vector<int>& nums) {
        int ans = 0;

        // Same elements ko adjacent laane ke liye sort karenge
        sort(nums.begin(), nums.end());

        for(int i = 1; i < nums.size(); i++) {

            // Current aur previous element same hai toh ans badhao
            if(nums[i] == nums[i-1]) {
                ans++;
            }
        }

        return ans;
    }
};

// TC: O(n log n) - Sorting O(n log n) + Traversal O(n)
// SC: O(log n) - Sorting ka recursion stack
*/

/*
// APPROACH 3: HASHING USING UNORDERED_SET (OPTIMAL)

// Intuition:
// Agar koi element k baar occur hota hai toh usse k-1
// valid subarrays banenge kyunki sirf consecutive occurrences
// hi valid subarray bana sakte hain.

// Mathematical Observation:
// nums = [1,2,1,2,1]
// Answer = (3-1) + (2-1)
//        = (3+2) - (1+1)
//        = 5 - 2
//        = 3

// Formula:
// Answer = Total elements - Total unique elements

// Unordered_set use karenge kyunki ye sirf unique elements
// store karta hai aur duplicates ko ignore kar deta hai.

class Solution {
public:
    int countSubarrays(vector<int>& nums) {

        // Unique elements store karne ke liye set banaya
        unordered_set<int> st;

        // Puri array ko ek baar traverse karenge
        for(int i = 0; i < nums.size(); i++) {

            // Duplicate elements automatically ignore ho jayenge
            st.insert(nums[i]);
        }

        // nums.size() -> Total elements
        // st.size()   -> Total unique elements

        return nums.size() - st.size();
    }
};

// TC: O(n) average - Har insertion average O(1) mein hota hai
// SC: O(n) - Worst case mein saare elements unique honge
*/
