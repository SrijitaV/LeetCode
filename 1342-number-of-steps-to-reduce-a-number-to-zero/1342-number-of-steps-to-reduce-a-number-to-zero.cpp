class Solution {
public:
    int numberOfSteps(int num) {
        int ans;
        if (num == 0){return 0;}
        while (num != 0) {
            if (num % 2 == 0) // even
            {
                num /= 2;
            } else // odd
            {
                num -= 1;
            }
            ans++;
        }
        return ans;
    }
};