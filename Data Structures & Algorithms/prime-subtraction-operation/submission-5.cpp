class Solution {
public:
    bool primeSubOperation(vector<int>& nums) {
        const int n = nums.size();
        if (n < 2) { return true; }

        const int greatest = std::ranges::max(nums);
        
        std::vector<bool> isPrime(greatest + 1, true);
        isPrime[0] = false;
        isPrime[1] = false;
        for (int i = 2; (long long)i * i <= greatest; ++i) {
            if (!isPrime[i]) { continue; }
            for (long long j = (long long)i * i; j <= greatest; j += i) {
                isPrime[j] = false;
            }
        }
        
        std::vector<int> primes{};
        for (int i = 2; i <= greatest; ++i) {
            if (isPrime[i]) {
                primes.emplace_back(i);
            }
        }

        auto it = std::ranges::lower_bound(primes, nums[0]);
        if (it != primes.begin()) { 
            nums[0] -= *std::prev(it);
        }
        if (nums[0] >= nums[1]) { return false; }

        for (int i = 1; i < n; ++i) {
            auto it = std::lower_bound(primes.begin(), primes.end(), nums[i]);

            if (it != primes.begin()) {
                auto p = std::prev(it);

                while (true) {
                    if (nums[i - 1] < nums[i] - *p) {
                        nums[i] -= *p;
                        break;
                    }

                    if (p == primes.begin()) {
                        break;
                    }
                    --p;
                }
            }

            if (nums[i - 1] >= nums[i]) {
                return false;
            }
        }

        return true;
    }
};
