class Solution {
public:
    bool isPrefixString(string s, vector<string>& words) {

        string temp_words;
        for (int i = 0; i < words.size(); i++) {

            temp_words = temp_words + words[i];

            if (temp_words == s)
        {
            return true; 
        }

        if (temp_words.size() > s.size())
        {
            return false;
        }
        }
        
        

        return false;
    }
};