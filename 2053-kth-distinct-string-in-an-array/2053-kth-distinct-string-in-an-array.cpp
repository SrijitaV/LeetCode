class Solution {
public:
    string kthDistinct(vector<string>& arr, int k) {

        // Har string ki frequency store karne ke liye unordered_map banaya
        unordered_map<string, int> count;

        // Array traverse karke har string ki frequency calculate ki
        for (int i = 0; i < arr.size(); i++) {
            count[arr[i]]++;
        }

        // Original order maintain karne ke liye array ko dobara traverse kiya
        for (int i = 0; i < arr.size(); i++) {

            // Agar string ki frequency 1 hai, toh woh distinct hai
            if (count[arr[i]] == 1) {

                // Har distinct string milne par k ko decrement kiya
                k--;

                // Agar k zero ho gaya, toh kth distinct string mil gayi
                if (k == 0) {
                    return arr[i];
                }
            }
        }

        // Agar k se kam distinct strings hain, toh empty string return karo
        return "";

        // Time Complexity: O(n) on average
        // Pehle loop mein frequency calculate ki -> O(n)
        // Dusre loop mein kth distinct string find ki -> O(n)
        // Unordered_map mein insertion aur lookup average O(1) hai
        // Assuming bounded string lengths
        // Total = O(n) + O(n) = O(2n) = O(n)

        // Space Complexity: O(n)
        // Worst case mein agar saari strings unique hain,
        // toh unordered_map mein n entries store hongi.
        // Baaki variables constant space O(1) lete hain.
        // Total = O(n) + O(1) = O(n)
    }
};

/*
    optimized solution 

        for (int i = 0; i < arr.size(); i++) {
            int count = 0;

            // Current string ki frequency check karo
            for (int j = 0; j < arr.size(); j++) {
                if (arr[i] == arr[j]) {
                    count++;
                }

                // Duplicate milte hi loop break karo
                if (count > 1) {
                    break;
                }
            }

            // Agar string distinct hai toh k decrement karo
            if (count == 1) {
                k--;

                if (k == 0) {
                    return arr[i];
                }
            }
        }

        return "";

        Time Complexity: 
        - Nested loops
        - O(n²)

        Auxiliary Space
		- O(1)
*/