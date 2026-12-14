class Solution {
public:
    unordered_map<string, vector<string>> adj;
    vector<string> result;

    void dfs(string u) {
        auto& edges = adj[u];
        while (!edges.empty()) {
            string v = edges.back();
            edges.pop_back();
            dfs(v);
        }
        result.push_back(u);
    }

    vector<string> findItinerary(vector<vector<string>>& tickets) {
        for (auto& t : tickets) {
            string u = t[0];
            string v = t[1];
            adj[u].push_back(v);
        }
        for (auto& edges : adj) {
            sort(edges.second.rbegin(), edges.second.rend());
        }

        dfs("JFK");
        reverse(result.begin(), result.end());
        return result;
    }
};