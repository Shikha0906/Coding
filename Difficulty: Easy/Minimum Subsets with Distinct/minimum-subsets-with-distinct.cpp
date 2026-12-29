class Solution {
  public:
    int minSubsets(vector<int>& arr) {
        unordered_map<int, int> mp;
        int ans = 0;

        for (int x : arr) {
            mp[x]++;
            ans = max(ans, mp[x]);
        }

        return ans;
    }
};