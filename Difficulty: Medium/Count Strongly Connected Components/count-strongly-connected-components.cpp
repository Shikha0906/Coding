class Solution {
private:
    void dfsFinishOrder(int u, const vector<vector<int>>& adj,
                        vector<bool>& visited, stack<int>& finishStack) {
        visited[u] = true;
        for (int v : adj[u]) {
            if (!visited[v]) {
                dfsFinishOrder(v, adj, visited, finishStack);
            }
        }
        finishStack.push(u);
    }

    void dfsReversed(int u, const vector<vector<int>>& adjRev,
                     vector<bool>& visited) {
        visited[u] = true;
        for (int v : adjRev[u]) {
            if (!visited[v]) {
                dfsReversed(v, adjRev, visited);
            }
        }
    }

public:
    int countSCC(vector<vector<int>>& adj) {
        int V = static_cast<int>(adj.size());
        vector<bool> visited(V, false);
        stack<int> finishStack;

        // Step 1: Order vertices by finishing time on original graph
        for (int i = 0; i < V; ++i) {
            if (!visited[i]) {
                dfsFinishOrder(i, adj, visited, finishStack);
            }
        }

        // Step 2: Build transpose (reversed) graph
        vector<vector<int>> adjRev(V);
        for (int u = 0; u < V; ++u) {
            for (int v : adj[u]) {
                adjRev[v].push_back(u);
            }
        }

        // Step 3: Process vertices in reverse finish-time order on reversed graph
        fill(visited.begin(), visited.end(), false);
        int sccCount = 0;

        while (!finishStack.empty()) {
            int node = finishStack.top();
            finishStack.pop();

            if (!visited[node]) {
                ++sccCount;
                dfsReversed(node, adjRev, visited);
            }
        }

        return sccCount;
    }
};