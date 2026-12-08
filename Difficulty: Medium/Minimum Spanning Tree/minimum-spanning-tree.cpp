class Solution {
  public:
    int primMST(vector<vector<vector<int>>> &adj) {
        int V = adj.size();
        // Min-heap storing {weight, vertex}
        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;
        vector<bool> visited(V, false);

        int mstWeight = 0;
        pq.push({0, 0}); // {weight, start_node}

        while (!pq.empty()) {
            auto [wt, u] = pq.top();
            pq.pop();

            // Skip if vertex is already included in the MST
            if (visited[u]) continue;

            visited[u] = true;
            mstWeight += wt;

            // Explore adjacent vertices
            for (const auto &edge : adj[u]) {
                int v = edge[0];
                int edgeWt = edge[1];
                if (!visited[v]) {
                    pq.push({edgeWt, v});
                }
            }
        }

        return mstWeight;
    }
};