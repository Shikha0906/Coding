
class Solution {
  public:
    vector<int> shortestPath(vector<vector<vector<int>>> &adj, int src, int dest) {
        int V = adj.size();

        vector<long long> dist(V + 1, LLONG_MAX);

        priority_queue<
            pair<long long, int>,
            vector<pair<long long, int>>,
            greater<pair<long long, int>>
        > pq;

        dist[dest] = 0;
        pq.push({0, dest});

        while (!pq.empty()) {
            auto [d, u] = pq.top();
            pq.pop();

            if (d != dist[u])
                continue;

            for (auto &edge : adj[u - 1]) {
                int v = edge[0];
                int w = edge[1];

                if (d + w < dist[v]) {
                    dist[v] = d + w;
                    pq.push({dist[v], v});
                }
            }
        }

        if (dist[src] == LLONG_MAX)
            return {-1};

        vector<int> ans;
        int u = src;

        ans.push_back(u);

        while (u != dest) {
            int next = -1;

            for (auto &edge : adj[u - 1]) {
                int v = edge[0];
                int w = edge[1];

                if (dist[v] != LLONG_MAX &&
                    dist[u] == dist[v] + w) {

                    if (next == -1 || v < next)
                        next = v;
                }
            }

            if (next == -1)
                return {-1};

            u = next;
            ans.push_back(u);
        }

        return ans;
    }
};
