class Solution {
public:
    vector<int> closestPrimes(int left, int right) {
        std::vector<bool> isPrime(right - left + 1, true);
        if (left == 1) { isPrime[0] = false; }
        for (int i = 2; i * i <= right; ++i) {
            int j = i * i;
            if (j < left) {
                j = left;
                if (left % i != 0) { j = j - left % i + i; }
            } 
            while (j <= right) {
                isPrime[j - left] = false;
                j += i;
            }
        }

        std::vector<int> primes{};
        for (int i = 0; i < isPrime.size(); ++i) {
            if (isPrime[i]) { primes.emplace_back(left + i); }
        }

        int minDiff = INT_MAX;
        int r = -1;
        for (int i = 0; i < (int)primes.size() - 1; ++i) {
            int diff = std::abs(primes[i] - primes[i + 1]);
            if (diff < minDiff) {
                minDiff = diff;
                r = i;
            }
        }

        if (r >= 0) {
            return {primes[r], primes[r + 1]};
        }
        return {-1, -1};
    }
};
