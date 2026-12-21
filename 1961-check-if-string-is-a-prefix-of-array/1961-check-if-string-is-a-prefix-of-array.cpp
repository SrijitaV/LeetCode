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

/*
========================================================
APPROACH 3: USING STL compare() FUNCTION
========================================================

IDEA:
- Manually character-by-character compare karne ki jagah
  C++ ka inbuilt compare() function use karenge.
- Ek variable pos maintain karenge jo batayega ki string
  s mein next comparison kis index se start karna hai.
- Har successful comparison ke baad pos ko current word
  ki length jitna aage badha denge.
- Agar kisi bhi point par mismatch mila toh false.
- Agar poori string s match ho gayi toh true.

SYNTAX:

s.compare(position, length, string_to_compare)

- position: Kis index se comparison start karna hai.
- length: Maximum kitne characters compare karne hain.
- string_to_compare: Kiske saath compare karna hai.

RETURN VALUES:

0  -> Dono strings equal hain.
<0 -> Pehli string lexicographically smaller hai.
>0 -> Pehli string lexicographically greater hai.

EXAMPLE:

string s = "iloveleetcode";

s.compare(0, 1, "i");        // Returns 0
s.compare(1, 4, "love");     // Returns 0
s.compare(5, 8, "leetcode"); // Returns 0
s.compare(1, 4, "hate");     // Returns non-zero

CODE:

class Solution {
public:
    bool isPrefixString(string s, vector<string>& words) {

        int pos = 0; // String s ka starting index

        // Words vector ko traverse karenge
        for (int i = 0; i < words.size(); i++) {

            // String s mein pos index se current word ki
            // length jitne characters compare karenge
            // Agar result non-zero hai toh mismatch hai
            if (s.compare(pos, words[i].size(), words[i]) != 0) {
                return false;
            }

            // Word match ho gaya toh pos ko current
            // word ki length jitna aage badhayenge
            pos += words[i].size();

            // Agar poori string s match ho gayi
            if (pos == s.size()) {
                return true;
            }
        }

        // Saare words traverse ho gaye lekin s complete nahi hui
        return false;
    }
};

IMPORTANT:
- compare() equal hone par 0 return karta hai.
- Agar remaining string current word se chhoti hai
  toh compare() automatically mismatch detect kar lega.
- Extra substring create karne ki zarurat nahi hai.

TIME COMPLEXITY: O(N)
- compare() current word ki length ke according kaam
  karta hai aur successful comparison ke baad pos aage
  badh jaata hai.

SPACE COMPLEXITY: O(1) auxiliary space
- Sirf pos aur i variables use kar rahe hain.
- Koi extra string ya data structure nahi bana rahe.

N = Words vector mein present characters ki total count.

NOTE FOR BOTH APPROACHES:
- Auxiliary space mein input parameters ko count nahi
  kiya gaya hai.
- string s pass-by-value hone ki wajah se input copy
  ka additional O(s.size()) space lag sakta hai.

========================================================
*/