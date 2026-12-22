
class Solution {
  public:
    vector<int> pointCounts(int n, vector<vector<int>>& intervals) {
        vector<int> diff(n + 1, 0);

        for (auto &q : intervals) {
            int l = q[0];
            int r = q[1];
            int val = q[2];

            diff[l] += val;
            diff[r + 1] -= val;
        }

        vector<int> ans(n);
        int sum = 0;

        for (int i = 0; i < n; i++) {
            sum += diff[i];
            ans[i] = sum;
        }

        return ans;
    }
};
