
class Solution {
public:
    int findKthSmall(vector<int>& arr, int k) {
        sort(arr.begin(), arr.end());

        int low = 0, high = arr.size();

        while (low < high) {
            int mid = low + (high - low) / 2;

            int missing = arr[mid] - (mid + 1);

            if (missing < k)
                low = mid + 1;
            else
                high = mid;
        }

        return low + k;
    }
};
