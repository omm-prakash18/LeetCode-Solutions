class Solution {
public:
    vector<int> findMinHeightTrees(int n, vector<vector<int>>& edges) {
        unordered_map<int, vector<int>> adj;
        if(n==1) return {0};
        vector<int> indegree(n,0);
        for (auto& vec : edges) {
            int a = vec[0];
            int b = vec[1];
            adj[a].push_back(b);
            adj[b].push_back(a);
            indegree[a]++;
            indegree[b]++;
        }
        vector<int>result;
        queue<int>q;
        for(int i=0;i<n;i++)
        {
            if(indegree[i]==1)
            {
                q.push(i);
            }
        }
        while(n>2)
        {
            int size=q.size();
            n -=size;
            while(size--)
            {
                int u = q.front(); 
                q.pop();

                for (int& v : adj[u]) {
                    indegree[v]--;
                    if (indegree[v] == 1) {
                        q.push(v); 
                    }
                }
            }
        }
        while(!q.empty())
        {
            result.push_back(q.front());
            q.pop();
        }
        return result;
    }
};