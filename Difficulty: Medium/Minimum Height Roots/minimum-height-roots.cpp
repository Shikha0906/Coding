class Solution {
  public:
    vector<int> minHeightRoot(vector<vector<int>>& adj) {
        int V = adj.size();
        if (V == 1) return {0};

        vector<int> degree(V, 0);
        queue<int> leaves;

        // Calculate degrees and find initial leaves
        for (int i = 0; i < V; i++) {
            degree[i] = adj[i].size();
            if (degree[i] == 1) {
                leaves.push(i);
            }
        }

        int remainingNodes = V;

        // Trim leaves layer by layer until 1 or 2 centroids remain
        while (remainingNodes > 2) {
            int leafCount = leaves.size();
            remainingNodes -= leafCount;

            for (int i = 0; i < leafCount; i++) {
                int curr = leaves.front();
                leaves.pop();

                for (int neighbor : adj[curr]) {
                    degree[neighbor]--;
                    if (degree[neighbor] == 1) {
                        leaves.push(neighbor);
                    }
                }
            }
        }

        vector<int> result;
        while (!leaves.empty()) {
            result.push_back(leaves.front());
            leaves.pop();
        }

        return result;
    }
};