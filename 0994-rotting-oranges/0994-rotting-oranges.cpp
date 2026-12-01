class Solution {
public:
    int orangesRotting(vector<vector<int>>& grid) {
        if (grid.empty()) return 0;
        
        int rows = grid.size();
        int cols = grid[0].size();
        
        queue<pair<int, int>> q;
        int freshCount = 0;
       
        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                if (grid[i][j] == 2) {
                    q.push({i, j});
                } else if (grid[i][j] == 1) {
                    freshCount++;
                }
            }
        }
        
    
        if (freshCount == 0) return 0;
        
        int minutes = 0;
        vector<pair<int, int>> directions = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};
        
        
        while (!q.empty()) {
            int levelSize = q.size();
            bool rottedThisMinute = false;
            
            for (int i = 0; i < levelSize; i++) {
                auto [r, c] = q.front();
                q.pop();
                
                
                for (auto dir : directions) {
                    int nr = r + dir.first;
                    int nc = c + dir.second;
                    
                   
                    if (nr >= 0 && nr < rows && nc >= 0 && nc < cols && grid[nr][nc] == 1) {
                        grid[nr][nc] = 2; 
                        freshCount--;    
                        q.push({nr, nc});
                        rottedThisMinute = true;
                    }
                }
            }
            
            if (rottedThisMinute) {
                minutes++;
            }
        }
        
        
        return freshCount == 0 ? minutes : -1;
    }
};
