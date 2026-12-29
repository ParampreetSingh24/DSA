#include <vector>
#include <algorithm>

using namespace std;

class Solution {
public:
    int maxProfit(int n, vector<vector<int>>& edges, vector<int>& score) {
        int prereq[22] = {0};
        for (const auto& e : edges) {
            prereq[e[1]] |= (1 << e[0]);
        }

        int totalMasks = 1 << n;
        vector<int> dp(totalMasks, -1);
        dp[0] = 0;

        int fullMask = totalMasks - 1;

        for (int mask = 0; mask < fullMask; ++mask) {
            if (dp[mask] == -1) continue;

            int pos = __builtin_popcount(mask) + 1;
            int currentProfit = dp[mask];

            int remaining = fullMask ^ mask;
            while (remaining) {
                int i = __builtin_ctz(remaining);
                remaining &= remaining - 1;

                if ((mask & prereq[i]) == prereq[i]) {
                    int nextMask = mask | (1 << i);
                    int nextProfit = currentProfit + score[i] * pos;
                    if (nextProfit > dp[nextMask]) {
                        dp[nextMask] = nextProfit;
                    }
                }
            }
        }

        return dp[fullMask];
    }
};