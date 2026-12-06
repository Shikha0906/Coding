class Solution {
  private:
    void dfs(int curr, int target, const vector<vector<int>>& revAdj,
             vector<bool>& visited, vector<int>& ancestors) {
        visited[curr] = true;
        if (curr != target) {
            ancestors.push_back(curr);
        }

        for (int prev : revAdj[curr]) {
            if (!visited[prev]) {
                dfs(prev, target, revAdj, visited, ancestors);
            }
        }
    }

  public:
    vector<vector<int>> findAncestors(vector<vector<int>>& adj) {
        int V = static_cast<int>(adj.size());
        vector<vector<int>> revAdj(V);

        for (int u = 0; u < V; ++u) {
            for (int v : adj[u]) {
                revAdj[v].push_back(u);
            }
        }

        vector<vector<int>> ans(V);
        for (int v = 0; v < V; ++v) {
            vector<bool> visited(V, false);
            dfs(v, v, revAdj, visited, ans[v]);
            sort(ans[v].begin(), ans[v].end());
        }

        return ans;
    }
};