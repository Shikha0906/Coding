class Solution {
  public:
    int findCheapestCost(int V, vector<vector<int>>& edges, int src, int dst, int k) {
        // Initialize distances to infinity
        vector<int> dist(V, 1e9);
        dist[src] = 0;

        // At most k intermediate nodes means at most k + 1 edges
        for (int i = 0; i <= k; i++) {
            vector<int> temp = dist;
            for (const auto& edge : edges) {
                int u = edge[0];
                int v = edge[1];
                int w = edge[2];

                if (dist[u] != 1e9 && dist[u] + w < temp[v]) {
                    temp[v] = dist[u] + w;
                }
            }
            dist = temp;
        }

        return dist[dst] == 1e9 ? -1 : dist[dst];
    }
};