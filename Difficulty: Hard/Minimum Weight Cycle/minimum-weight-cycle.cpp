class Solution {
  public:
    int findMinCycle(vector<vector<vector<int>>>& adj) {
        int V = adj.size();
        const int INF = 1e9;

        // graph[u][v] stores direct edge weight, dist[u][v] stores shortest path
        vector<vector<int>> graph(V, vector<int>(V, INF));
        vector<vector<int>> dist(V, vector<int>(V, INF));

        for (int u = 0; u < V; u++) {
            graph[u][u] = 0;
            dist[u][u] = 0;
            for (auto& edge : adj[u]) {
                int v = edge[0];
                int w = edge[1];
                // Handle potential parallel edges by keeping the minimum weight
                graph[u][v] = min(graph[u][v], w);
                dist[u][v] = min(dist[u][v], w);
            }
        }

        int minCycle = INF;

        for (int k = 0; k < V; k++) {
            // Check all pairs (i, j) with i < j < k to form a cycle through k
            for (int i = 0; i < k; i++) {
                for (int j = i + 1; j < k; j++) {
                    if (dist[i][j] != INF && graph[i][k] != INF && graph[k][j] != INF) {
                        minCycle = min(minCycle, dist[i][j] + graph[i][k] + graph[k][j]);
                    }
                }
            }

            // Standard Floyd-Warshall shortest path update
            for (int i = 0; i < V; i++) {
                for (int j = 0; j < V; j++) {
                    if (dist[i][k] != INF && dist[k][j] != INF) {
                        dist[i][j] = min(dist[i][j], dist[i][k] + dist[k][j]);
                    }
                }
            }
        }

        return minCycle;
    }
};