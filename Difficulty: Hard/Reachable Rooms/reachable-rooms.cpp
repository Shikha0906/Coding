class Solution {
public:
    void dfs1(int u, const vector<vector<int>>& adj, vector<bool>& vis, stack<int>& st) {
        vis[u] = true;
        for (int v : adj[u]) {
            if (!vis[v]) {
                dfs1(v, adj, vis, st);
            }
        }
        st.push(u);
    }

    void dfs2(int u, int cid, const vector<vector<int>>& revAdj, vector<int>& compId, int& compSize) {
        compId[u] = cid;
        compSize++;
        for (int v : revAdj[u]) {
            if (compId[v] == -1) {
                dfs2(v, cid, revAdj, compId, compSize);
            }
        }
    }

    int reachableRooms(int n, vector<vector<int>>& gates) {
        vector<vector<int>> adj(n + 1), revAdj(n + 1);
        for (const auto& g : gates) {
            int u = g[0], v = g[1];
            adj[u].push_back(v);
            revAdj[v].push_back(u);
        }

        vector<bool> vis(n + 1, false);
        stack<int> st;
        for (int i = 1; i <= n; ++i) {
            if (!vis[i]) {
                dfs1(i, adj, vis, st);
            }
        }

        vector<int> compId(n + 1, -1);
        vector<int> compSizes;
        int cid = 0;

        while (!st.empty()) {
            int u = st.top();
            st.pop();
            if (compId[u] == -1) {
                int sz = 0;
                dfs2(u, cid, revAdj, compId, sz);
                compSizes.push_back(sz);
                cid++;
            }
        }

        vector<int> outDeg(cid, 0);
        for (const auto& g : gates) {
            int cu = compId[g[0]];
            int cv = compId[g[1]];
            if (cu != cv) {
                outDeg[cu]++;
            }
        }

        int sinkCount = 0;
        int answer = 0;
        for (int c = 0; c < cid; ++c) {
            if (outDeg[c] == 0) {
                sinkCount++;
                answer = compSizes[c];
            }
        }

        return (sinkCount == 1) ? answer : 0;
    }
};