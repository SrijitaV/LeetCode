class Solution {
public:
    int scoresSum(vector<int>& nums) {

        int ans = 0;

        // Har integer ka individual score store karne ke liye vector
        vector<int> scores;

        // nums ke har integer ko traverse karenge
        for (int i = 0; i < nums.size(); i++) {

            // 0 se 9 tak ke digits ki frequency store karne ke liye array
            // Har naye integer ke liye frequency reset ho jayegi
            int arr[10] = {0};

            // Integer ko string mein convert karenge
            // Taaki har digit ko individually access kar sakein
            string s = to_string(nums[i]);

            // String ke har character ko traverse karenge
            for (int j = 0; j < s.size(); j++) {

                // Character ko integer digit mein convert karenge
                // Example: '7' - '0' = 7
                int digit = s[j] - '0';

                // Current digit ki frequency increment karenge
                arr[digit]++;
            }

            // Current integer ka score initially 0 rakhenge
            int val = 0;

            // Frequency array ko 0 se 9 tak traverse karenge
            for (int k = 0; k < 10; k++) {

                // Agar koi digit 2 ya usse zyada baar appear hui hai
                if (arr[k] >= 2) {

                    // Digit ko uski frequency se multiply karke
                    // current score mein add karenge
                    // Example: 777 -> 3 * 7 = 21
                    val += arr[k] * k;
                }
            }

            // Current integer ka final score vector mein store karenge
            ans += val; 
        }

        // Final answer return karenge
        return ans;

        /*
        TIME COMPLEXITY: O(n * d)

        n = nums array ka size
        d = Ek integer mein maximum number of digits

        1. Outer loop n baar chalega -> O(n)
        2. Integer to string conversion -> O(d)
        3. String traversal -> O(d)
        4. Frequency array traversal -> O(10) = O(1)
        5. Final scores vector traversal -> O(n)

        Total TC = O(n * (d + d + 10) + n)
                 = O(n * d)

        Given constraints ke according nums[i] <= 10^9 hai,
        isliye maximum 10 digits possible hain.
        Hence, d constant hai.

        Final Time Complexity: O(n)


        SPACE COMPLEXITY: O(n)

        1. Scores vector n scores store karega -> O(n)
        2. Frequency array ka fixed size 10 hai -> O(1)
        3. String maximum d digits store karegi -> O(d)
        4. Remaining variables constant space lenge -> O(1)

        Total SC = O(n + 10 + d)
                 = O(n), since d <= 10

        Final Auxiliary Space Complexity: O(n)
        */
    }
};