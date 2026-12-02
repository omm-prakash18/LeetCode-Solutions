class Solution {
public:
    char turnRight(char c) {
        return (c == '9' ? '0' : c + 1);
    }
    
    char turnLeft(char c) {
        return (c == '0' ? '9' : c - 1);
    }
    
    vector<string> nextOptions(string s) {
        vector<string> ans;
        for (int i = 0; i < 4; i++) {
            string copy = s;
            copy[i] = turnLeft(s[i]);
            ans.push_back(copy);
            
            copy[i] = turnRight(s[i]);
            ans.push_back(copy);
        }
        return ans;
    }
    
    int openLock(vector<string>& deadends, string target) {
        unordered_set<string> deadendSet(deadends.begin(), deadends.end());
        
       
        if (deadendSet.count("0000")) return -1;
        
        queue<string> q;
        unordered_map<string, bool> vis;
        
        q.push("0000");
        vis["0000"] = true;
        int level = 0;
        
        while (!q.empty()) {
            int size = q.size();
            while (size--) {
                string curr = q.front();
                q.pop();
                
                if (curr == target) return level;
                
                for (string& next : nextOptions(curr)) {
                    if (!vis[next] && !deadendSet.count(next)) {
                        vis[next] = true;
                        q.push(next);
                    }
                }
            }
            level++;
        }
        
        return -1;
    }
};