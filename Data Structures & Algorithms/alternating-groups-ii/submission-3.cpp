class Solution {
public:
    int numberOfAlternatingGroups(std::vector<int>& colors, int k) {
        int n = colors.size();
        if (n < k) { return 0; }

        for (int i = 0; i < k - 1; ++i) {
            colors.emplace_back(colors[i]);
        }
        n = colors.size();

        int res = 0;

        int l = 0;
        int r = 0;

        while (r < n - 1) {
            if (colors[r] == colors[r + 1]) {
                res += std::max(0, r - l - k + 2);
                l = r + 1;
            }
            r++;
        }

        res += std::max(0, r - l - k + 2);

        // if (colors[r] != colors[0]) {
        //     r = 0;
        //     while (r < k - 1 && colors[r] != colors[r + 1]) {
        //         r++;
        //     }
        //     // if (n - l + r + 1 >= k) {
        //     //     res += r;
        //     // }
        //     res += std::max(0, n - l + r - k + 2);
        // }
        // else {
        // }

        return res;
    }
};