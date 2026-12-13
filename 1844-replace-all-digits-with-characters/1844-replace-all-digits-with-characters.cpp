class Solution {
private:
    char shift(char prev, char skip) {
        int digit = skip - '0'; // skip karne wale digit ko character se number bana re hai 
        int temp = prev + digit;
        return temp;
    }

public:
    string replaceDigits(string s) {
        for (int i = 1; i < s.length(); i = i + 2) {
            int temp = shift(s[i - 1], s[i]);
            s[i] = temp;
        }
        return s;
    }
};