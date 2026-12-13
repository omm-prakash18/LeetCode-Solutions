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
        for (int i = 0; i < n; ++i) {
            for (int j = 1; j < static_cast<int>(accounts[i].size()); ++j) {
                auto [it, inserted] = emailToAcc.emplace(accounts[i][j], i);
                if (!inserted) {
                    dsu.unite(i, it->second);
                }
            }
        }

       
        vector<vector<string>> rootToEmails(n);
        for (const auto& [email, accIdx] : emailToAcc) {
            rootToEmails[dsu.find(accIdx)].push_back(email);
        }

        
        vector<vector<string>> res;
        for (int i = 0; i < n; ++i) {
            if (rootToEmails[i].empty()) continue;

            sort(rootToEmails[i].begin(), rootToEmails[i].end());

            vector<string> merged;
            merged.reserve(rootToEmails[i].size() + 1);
            merged.push_back(accounts[i][0]);
            merged.insert(
                merged.end(),
                make_move_iterator(rootToEmails[i].begin()),
                make_move_iterator(rootToEmails[i].end())
            );
            res.push_back(move(merged));
        }

        return res;
    }
};