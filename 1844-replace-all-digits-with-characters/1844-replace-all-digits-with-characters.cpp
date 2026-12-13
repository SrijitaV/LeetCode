class Solution {
private:
    char shift(char prev, char skip) {
        // skip karne wale digit ko character se number bana rahe hai
        int digit = skip - '0';

        // previous character ki ASCII value me digit add kar rahe hai
        int temp = prev + digit;

        // shifted character return kar rahe hai
        return temp;
    }

public:
    string replaceDigits(string s) {
        // sirf odd indices pe digits hai isliye i = 1 se start karenge
        // aur har iteration me i ko 2 se increment karenge
        for (int i = 1; i < s.length(); i = i + 2) {

            // previous character aur current digit ko shift function me pass kar rahe hai
            int temp = shift(s[i - 1], s[i]);

            // current digit ko shifted character se replace kar rahe hai
            s[i] = temp;
        }

        // modified string return kar rahe hai
        return s;
    }
};

// # Complexity

// - Time complexity: $$O(n)$$

//   - We are traversing only the odd indices of the string.
//   - The loop runs approximately $$n/2$$ times.
//   - Each call to the `shift()` function takes $$O(1)$$ time.

//   Therefore, $$O(n/2) = O(n)$$.

// - Space complexity: $$O(1)$$ — Auxiliary Space

//   - We are modifying the string directly.
//   - We are only using a few variables that occupy constant space.
//   - No additional data structure is required.