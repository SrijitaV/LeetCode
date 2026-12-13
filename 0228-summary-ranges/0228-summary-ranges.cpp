class Solution {
public:
    vector<string> summaryRanges(vector<int>& nums) {

        // Intuition yaad rakhne ke liye:

        // start ko wahi rakho aur i ko aage badhate raho jab tak consecutive
        // elements mil rahe hain. Jaise hi consecutive sequence break ho ya
        // array khatam ho, range ko answer mein store karo aur start ko next
        // index pe shift kar do.

        vector<string> ans; // Final ranges store karne ke liye

        int start = 0; // Current range ka starting index

        // Array ke har element ko traverse karenge
        for (int i = 0; i < nums.size(); i++) {

            // Range kab end hogi?
            // 1. Jab hum last element pe pahuch jayenge
            // 2. Jab next element consecutive nahi hoga
            // long long use kiya hai integer overflow avoid karne ke liye
            if (i == nums.size() - 1 || nums[i + 1] != (long long)nums[i] + 1) {

                string temp; // Current range ko string mein store karenge

                // Agar start aur i same index pe hain,
                // matlab range mein sirf ek hi element hai
                // Eg: [7] --> "7"
                if (start == i) {
                    temp = to_string(nums[start]);
                }

                // Agar start aur i alag indices pe hain,
                // matlab range mein multiple consecutive elements hain
                // Eg: [2,3,4] --> "2->4"
                else {
                    temp = to_string(nums[start]) + "->" + to_string(nums[i]);
                }

                // Current range ko final answer mein add kar diya
                ans.push_back(temp);

                // Purani range complete ho gayi,
                // ab next element se nayi range start hogi
                start = i + 1;
            }

            // Agar elements consecutive hain toh kuch nahi karenge,
            // bas i aage badhega aur start wahi rahega
        }

        return ans;

        // Time Complexity: O(n) - Array ko ek hi baar traverse kar rahe hain
        // Auxiliary Space Complexity: O(1) - Answer vector ko exclude karke
        // Output Space Complexity: O(n) - Answer store karne ke liye
    }
};
