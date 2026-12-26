class Solution {
public:
    vector<int> toggleLightBulbs(vector<int>& bulbs) {
        sort(bulbs.begin(), bulbs.end());
        for (int i = 0; i + 1 < bulbs.size(); ) {
            if (bulbs[i] == bulbs[i + 1]) {

                // bulbs.erase(bulbs.begin() + i);
                // bulbs.erase(bulbs.begin() + i);

                // ek saath hatane k liye 
                bulbs.erase(bulbs.begin() + i, bulbs.begin() + i + 2);
            }
            else
            {
                i++; 
            }
        }
        return bulbs;
    }
};