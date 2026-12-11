class Solution {
    public boolean canMakeSubsequence(String s, String t) {
        int sourceLength = s.length();
        int targetLength = t.length();

        if (sourceLength > targetLength) {
            return false;
        }

        // prefixPosition[i] is the earliest index in t that matches s[i]
        // after matching the preceding characters as early as possible.
        int[] prefixPosition = new int[sourceLength];
        int targetIndex = 0;

        for (int sourceIndex = 0; sourceIndex < sourceLength; sourceIndex++) {
            while (targetIndex < targetLength
                    && t.charAt(targetIndex) != s.charAt(sourceIndex)) {
                targetIndex++;
            }

            prefixPosition[sourceIndex] = targetIndex;

            if (targetIndex < targetLength) {
                targetIndex++;
            }
        }

        // Match the suffix as late as possible while scanning from the right.
        int suffixPosition = targetLength;
        int scanIndex = targetLength - 1;

        for (int sourceIndex = sourceLength - 1; sourceIndex >= 0; sourceIndex--) {
            int prefixEnd = sourceIndex == 0 ? -1 : prefixPosition[sourceIndex - 1];

            // A free position between the prefix and suffix matches can
            // host the replaced character.
            if (prefixEnd + 1 < suffixPosition) {
                return true;
            }

            while (scanIndex >= 0 && t.charAt(scanIndex) != s.charAt(sourceIndex)) {
                scanIndex--;
            }

            if (scanIndex < 0) {
                return false;
            }

            suffixPosition = scanIndex;
            scanIndex--;
        }

        return false;
    }
}