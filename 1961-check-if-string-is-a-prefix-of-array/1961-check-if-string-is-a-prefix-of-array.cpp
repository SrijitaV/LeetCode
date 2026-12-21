class Solution {
public:
    bool isPrefixString(string s, vector<string>& words) {

        // Saare words ko ek-ek karke concatenate karne ke liye
        string temp_words;

        // Words vector ko traverse karenge
        for (int i = 0; i < words.size(); i++) {

            // Current word ko temp_words ke end mein add karenge
            temp_words = temp_words + words[i];

            // Agar ab tak ki concatenated string s ke equal hai
            // toh humein valid prefix mil gaya
            if (temp_words == s) {
                return true;
            }

            // Agar temp_words ki length s se zyada ho gayi
            // toh aage words add karne ka koi fayda nahi hai
            // kyunki length ab sirf badhegi, kam nahi hogi
            if (temp_words.size() > s.size()) {
                return false;
            }
        }

        // Agar saare words traverse karne ke baad bhi
        // s ke equal string nahi mili toh false return karenge
        return false;

        // Time Complexity: O(N)
        // Har character ko ek baar append kar rahe hain.

        // Space Complexity: O(N)
        // Extra string temp_words use kar rahe hain.

        // N = words vector ke saare characters ki total count.
    }
};