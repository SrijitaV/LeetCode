class Solution {
public:
    int maxProfit(vector<int>& prices) {

        int left = 0;  // Stock khareedne ka din (Buy)
        int right = 1; // Stock bechne ka din (Sell)
        int ans = 0;   // Ab tak ka maximum profit

        while (right < prices.size()) {

            // Agar selling price, buying price se zyada hai
            // toh profit calculate karo
            if (prices[right] > prices[left]) {

                // Current profit aur previous maximum profit
                // mein se maximum store karo
                ans = max(ans, prices[right] - prices[left]);

            } else {

                // Agar current price kam ya equal hai,
                // toh ab isi din stock khareedna better hoga
                left = right;
            }

            // Agle din ka selling price check karo
            right++;
        }

        // Agar profit possible nahi hai toh 0 return hoga
        return ans;
    }
};

/*
Time Complexity - O(n)
- right pointer poore array ko sirf ek baar traverse karta hai.
- Har iteration mein comparison aur max() operation O(1) lete hain.
- Total operations = (n - 1) * O(1) = O(n).

Space Complexity - O(1)
- Sirf 3 variables left, right aur ans use kiye hain.
- Koi extra data structure use nahi kiya hai.

Core Intuition:
- Ab tak ke minimum price par stock khareedo aur har aane
  wale din check karo ki bechne par kitna maximum profit
  mil sakta hai.
*/