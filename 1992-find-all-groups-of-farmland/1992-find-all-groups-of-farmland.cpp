class Solution {
public:
    vector<vector<int>> findFarmland(vector<vector<int>>& land) {
        int m = land.size(), n = land[0].size();
        vector<vector<int>> result;

        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                if (land[i][j] == 0) {
                    continue;
                }

                // top left ka point already pata hai jo ki hai i aur j
                // qki wahi par 1 mila tab hi traversal kar k c1 aur r1 dhundhna
                // chah rahe ha i

                // ab neeche bottom right corner ka point find out karna jare

                // find the right most column of the current group
                // abhi k liye maan k chal re haiki jo j hai vo right most
                // column hai
                int c1 = j;
                // i fix matlab row fix hai ,
                // c1 change ho ra aur c1 ki value max n tak ho sakti hai
                // bas ye hai ki c1 1 hona chahiye tab hi aage right most mein
                // jate rehna hai c1++ hora matlab column change hora ham right
                // size move kar re
                while (c1 < n && land[i][c1] == 1) {
                    c1++;
                }

                // find the bottom most row of the current group
                // maan lete hai ki current wala row hi bottom most ow hai
                int r1 = i;
                // j fix matlab column fix hai ,
                // r1 hai row mein move kar ra neeche neeche jab tak 1 hai
                while (r1 < m && land[r1][j] == 1) {
                    r1++;
                }

                // agar c1 0 k equal raha toh wahi reh jaega, wahi bottom right
                // column reh jaega aur agar aisa ni hua toh c1 - 1 hoga qki ya
                // toh c1 = n ho jaega ya land[i][c1] hi 0 hogya hoag tab hi
                // waha se bahr nikale honge matlab c1 k aage badh chuka hoga
                // isliye -1 karre
                c1 = c1 == 0 ? c1 : c1 - 1;

                // similarly r1 tab break hoga jab vo m k barabar ho chuka hoga
                // ya toh land[r1][j] khud 0 k baranar ho chuka hoga agar r1
                // barabar hai 0 k toh r1 nahi toh r1 - 1
                r1 = r1 == 0 ? r1 : r1 - 1;

                result.push_back({i, j, r1, c1});

                // mark al the in between 1s to 0s
                // k <= r1, bottom wale row tak ja re
                for (int k = i; k <= r1; k++) {
                    for (int l = j; l <= c1; l++) {
                        land[k][l] = 0; // visited
                    }
                }
            }
        }
        return result;
    }
};