class Solution {
private:
    int dfs(std::unordered_set<int>& s, const int i, const int n) {

        if (i == n) { 
            return !s.empty();
        }

        bool f = false;
        for (int j : s) {
            if (m_forbidden[j].contains(i)) {
                f = true;
                break;
            }
        }

        int res = 0;

        if (!f) {
            s.emplace(i);
            res += dfs(s, i + 1, n);
            s.erase(i);
        }

        res += dfs(s, i + 1, n);

        return res;
    }

    std::unordered_map<int, std::unordered_set<int>> m_forbidden{};

public:
    int beautifulSubsets(vector<int>& nums, int k) {
        const int n = nums.size();

        for (int i = 0; i < n; ++i) {
            m_forbidden.emplace(std::make_pair(i, std::unordered_set<int>{}));
            for (int j = i + 1; j < n; ++j) {
                if (std::abs(nums[i] - nums[j]) == k) {
                    m_forbidden[i].emplace(j);
                }
            }
        }

        std::unordered_set<int> s{};
        return dfs(s, 0, n);
    }
};
