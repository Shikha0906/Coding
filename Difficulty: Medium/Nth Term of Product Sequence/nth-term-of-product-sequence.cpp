
class Solution {
    static const long long MOD = 1000000007;

    long long modpow(long long a, long long b) {
        long long res = 1;

        while (b > 0) {
            if (b & 1)
                res = (res * a) % MOD;

            a = (a * a) % MOD;
            b >>= 1;
        }

        return res;
    }

public:
    int findNthTerm(int n, vector<int>& arr) {
        int k = arr.size();

        vector<long long> dp(n + 1);
        long long prod = 1;

        for (int i = 0; i < k; i++) {
            dp[i] = arr[i] % MOD;
            prod = (prod * dp[i]) % MOD;
        }

        for (int i = k; i <= n; i++) {
            dp[i] = prod;

            long long inv = modpow(dp[i - k], MOD - 2);

            prod = (prod * inv) % MOD;
            prod = (prod * dp[i]) % MOD;
        }

        return dp[n];
    }
};
