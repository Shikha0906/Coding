#include <vector>
#include <queue>
#include <utility>

using namespace std;

class Solution {
private:
    // Returns {farthestVertex, distanceInEdgesFromStart}
    pair<int, int> bfsFarthest(int start, const vector<vector<int>>& adj) {
        int n = static_cast<int>(adj.size());
        vector<int> dist(n, -1);
        queue<int> q;

        dist[start] = 0;
        q.push(start);

        int farthestNode = start;
        int maxDist = 0;

        while (!q.empty()) {
            int u = q.front();
            q.pop();

            if (dist[u] > maxDist) {
                maxDist = dist[u];
                farthestNode = u;
            }

            for (int v : adj[u]) {
                if (dist[v] == -1) {
                    dist[v] = dist[u] + 1;
                    q.push(v);
                }
            }
        }

        return {farthestNode, maxDist};
    }

public:
    int diameter(vector<vector<int>>& adj) {
        if (adj.empty()) return 0;

        auto [endpointA, _] = bfsFarthest(0, adj);
        auto [endpointB, diam] = bfsFarthest(endpointA, adj);
        return diam;
    }
};