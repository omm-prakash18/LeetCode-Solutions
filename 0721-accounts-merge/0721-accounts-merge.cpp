class DSU {
    vector<int> parent, rank_;

public:
    explicit DSU(int n) : parent(n), rank_(n, 0) {
        iota(parent.begin(), parent.end(), 0);
    }

    int find(int x) {
        if (parent[x] != x) {
            parent[x] = find(parent[x]); 
        }
        return parent[x];
    }

    void unite(int x, int y) {
        int rx = find(x), ry = find(y);
        if (rx == ry) return;

        
        if (rank_[rx] < rank_[ry]) {
            parent[rx] = ry;
        } else if (rank_[rx] > rank_[ry]) {
            parent[ry] = rx;
        } else {
            parent[ry] = rx;
            rank_[rx]++;
        }
    }
};

class Solution {
public:
    vector<vector<string>> accountsMerge(vector<vector<string>>& accounts) {
        int n = accounts.size();
        DSU dsu(n);

        unordered_map<string, int> emailToAcc;
        for (int i = 0; i < n; i++) {
            for (int j = 1; j < accounts[i].size(); j++) {
                string email = accounts[i][j];
                if (emailToAcc.count(email)) {
                    dsu.unite(i, emailToAcc[email]);
                } else {
                    emailToAcc[email] = i;
                }
            }
        }

        vector<vector<string>> groupedEmails(n);
        for (auto& [email, idx] : emailToAcc) {
            int root = dsu.find(idx);
            groupedEmails[root].push_back(email);
        }

        vector<vector<string>> ans;
        for (int i = 0; i < n; i++) {
            if (groupedEmails[i].empty()) continue;

            sort(groupedEmails[i].begin(), groupedEmails[i].end());

            vector<string> merged = {accounts[i][0]};
            for (const string& email : groupedEmails[i]) {
                merged.push_back(email);
            }
            ans.push_back(merged);
        }

        return ans;
    }
};