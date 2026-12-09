class Solution {
public:
    void dfs(unordered_map<string, vector<pair<string, double>>>& adj,
             string src, string dst, unordered_set<string>& visited,
             double product, double& ans) {
        if (visited.count(src)) return;
        visited.insert(src);

        if (src == dst) {
            ans = product;
            return;
        }

        for (auto& [neighbor, weight] : adj[src]) {
            if (!visited.count(neighbor)) {
                dfs(adj, neighbor, dst, visited, product * weight, ans);
                if (ans != -1.0) return; 
            }
        }
    }

    vector<double> calcEquation(vector<vector<string>>& equations,
                                vector<double>& values,
                                vector<vector<string>>& queries) {
        int n = equations.size();
        unordered_map<string, vector<pair<string, double>>> adj;

       
        for (int i = 0; i < n; i++) {
            string u = equations[i][0];
            string v = equations[i][1];
            double val = values[i];

            adj[u].push_back({v, val});
            adj[v].push_back({u, 1.0 / val});
        }

        vector<double> result;
        result.reserve(queries.size());

        for (const auto& q : queries) {
            string src = q[0];
            string dst = q[1];

            if (!adj.count(src) || !adj.count(dst)) {
                result.push_back(-1.0);
                continue;
            }

            double ans = -1.0;
            unordered_set<string> visited;
            dfs(adj, src, dst, visited, 1.0, ans);
            result.push_back(ans);
        }

        return result;
    }
};