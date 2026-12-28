class Solution {
public:
    int minLights(vector<int>& lights) {
        int n = static_cast<int>(lights.size());
        vector<int> diff(n + 1, 0);

        for (int i = 0; i < n; ++i) {
            int v = lights[i];
            if (v > 0) {
                int l = max(0, i - v);
                int r = min(n - 1, i + v);
                diff[l] += 1;
                diff[r + 1] -= 1;
            }
        }

        int ans = 0;
        int cur = 0;
        int gap = 0;

        for (int i = 0; i < n; ++i) {
            cur += diff[i];
            if (cur <= 0) {
                ++gap;
            } else if (gap > 0) {
                ans += (gap + 2) / 3;
                gap = 0;
            }
        }

        if (gap > 0) {
            ans += (gap + 2) / 3;
        }

        return ans;
    }
};