
class Solution {
public:
    long long countSubarrays(vector<int>& arr, int k) {
        long long ans = 0;
        long long cnt = 0;

        for (int x : arr) {
            if (x <= k) {
                cnt++;
            } else {
                cnt = 0;
            }
            ans += cnt;
        }

        return ans;
    }

    long long countSubarrays(vector<int>& arr, int l, int r) {
        return countSubarrays(arr, r) - countSubarrays(arr, l - 1);
    }
};
