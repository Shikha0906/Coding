class Solution {
    public int minLights(int[] lights) {
        int n = lights.length;
        int[] lit = new int[n + 1];
        for (int i = 0; i < n; i++) {
            int v = lights[i];
            if (v > 0) {
                lit[Math.max(0, i - v)]++;
                lit[Math.min(n, i + v + 1)]--;
            }
        }

        Arrays.parallelPrefix(lit, Integer::sum);  // from the two ends to bulbs per cell
        int ans = 0;
        for (int i = 0; i < n;)
            if (lit[i] > 0) {
                i++;
            } else {  // dark: a new bulb at i + 1 lights i, i + 1, i + 2
                ans++;
                i += 3;
            }
        return ans;
    }
}