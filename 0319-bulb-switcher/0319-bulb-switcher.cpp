class Solution {
// private:
//     int find_num(int n) {
//         for (int i = n; i >= 1; i--) {
//             int root = sqrt(i);
//             if (root * root == i) {
//                 return root;
//             }
//         }
//         return n; 
//     }

public:
    int bulbSwitch(int n) {
        if (n == 0 || n == 1) {
            return n;
        }
        return floor(sqrt(n));
        // find the largest perfect square less than or equal to n
        // int ans = find_num(n);
        // return ans;
    }
};