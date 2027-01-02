class Solution {
public:
    int secondHighest(string s) {

        // Answer ko initially -1 se initialize karenge
        int ans = -1;

        // Set unique elements ko automatically sorted order
        // mein store karta hai
        set<int> num;

        // Poori string ko traverse karenge
        for (int i = 0; i < s.length(); i++) {

            // Check karenge ki current character digit hai ya nahi
            if (s[i] >= '0' && s[i] <= '9') {

                // Character ko integer mein convert karke
                // set mein insert karenge
                // Duplicate digits automatically ignore ho jayenge
                num.insert(s[i] - '0');
            }
        }

        // Agar 2 se kam unique digits hain toh
        // second largest digit exist nahi karega
        if (num.size() < 2) {
            return -1;
        }

        // rbegin() largest element par point karega
        // next() second largest element par le jayega
        // * us position ki actual value dega
        ans = *next(num.rbegin());

        // Second largest distinct digit return karenge
        return ans;

        /*
        Time Complexity: O(n)

        - Poori string ko traverse karne mein O(n) time lagega.
        - Set mein insertion ki complexity O(log k) hoti hai,
        jahan k set mein present unique elements ki sankhya hai.
        - Maximum 10 unique digits possible hain (0-9).
        - Isliye insertion O(log 10) = O(1) hoga.
        - Second largest element access karne mein O(1) lagega.
        - Total TC = O(n * log 10) = O(n)


        Auxiliary Space Complexity: O(1)

        - Set mein maximum 10 unique digits hi store ho sakte hain.
        - Chahe input string kitni bhi badi ho, set ka maximum
        size 10 hi rahega.
        - Baaki variables constant space lenge.
        - Total SC = O(10) = O(1)
        */
    }
};

/*
appraoh - vector + sorting 
    int secondHighest(string s) {
        vector<int> num;

        // Saare digits extract karke vector mein store karenge
        for (char ch : s) {
            if (ch >= '0' && ch <= '9') {
                num.push_back(ch - '0');
            }
        }

        // Ascending order mein sort karenge
        sort(num.begin(), num.end());

        int n = num.size();

        // Agar 2 se kam digits hain
        if (n < 2) return -1;

        // Peeche se traverse karke largest se
        // chhota pehla element find karenge
        for (int i = n - 2; i >= 0; i--) {
            if (num[i] != num[n - 1]) {
                return num[i];
            }
        }

        return -1;
    }
*/

/*
approach - frequency array / hashing 
    int secondHighest(string s) {

        // Har digit ki frequency store karenge
        int freq[10] = {0};

        // String ko traverse karenge
        for (char ch : s) {
            if (ch >= '0' && ch <= '9') {

                // Corresponding digit ki frequency badhayenge
                freq[ch - '0']++;
            }
        }

        int count = 0;

        // Largest digit se smallest ki taraf traverse karenge
        for (int i = 9; i >= 0; i--) {

            // Agar digit string mein present hai
            if (freq[i] > 0) {
                count++;
            }

            // Second distinct largest digit mil gaya
            if (count == 2) {
                return i;
            }
        }

        return -1;
    }
*/
