class Solution {
  public:
    int findNthTerm(int n, vector<int>& arr) {
        static constexpr long long MOD = 1e9 + 7;
        int k = static_cast<int>(arr.size());

        if (n < k) {
            return arr[n] % MOD;
        }

        // Fast modular exponentiation: computes (base^exp) % MOD
        auto modPow = [&](long long base, long long exp) -> long long {
            long long res = 1;
            base %= MOD;
            while (exp > 0) {
                if (exp & 1) {
                    res = (res * base) % MOD;
                }
                base = (base * base) % MOD;
                exp >>= 1;
            }
            return res;
        };

        vector<long long> seq(n + 1);
        long long windowProd = 1;

        // Initialize the first k terms and their product
        for (int i = 0; i < k; ++i) {
            seq[i] = arr[i] % MOD;
            windowProd = (windowProd * seq[i]) % MOD;
        }

        // Compute F(k) .. F(n) using the sliding window product
        for (int i = k; i <= n; ++i) {
            seq[i] = windowProd;

            // Update windowProd for the next term:
            // multiply by seq[i] and divide by seq[i - k] (using Fermat's Little Theorem)
            if (i < n) {
                long long inv = modPow(seq[i - k], MOD - 2);
                windowProd = (windowProd * inv) % MOD;
                windowProd = (windowProd * seq[i]) % MOD;
            }
        }

        return static_cast<int>(seq[n]);
    }
};