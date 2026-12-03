class Solution {
public:
    bool backtrack(vector<int>& matchsticks, int target, vector<int>& sides, int idx) {
        if (idx == matchsticks.size()) {
            return sides[0] == target && sides[1] == target && sides[2] == target;
        }
        for (int i = 0; i < 4; i++) {
            if (sides[i] + matchsticks[idx] > target) {
                continue;
            }
            if (i > 0 && sides[i] == sides[i - 1]) {
                continue;
            }
            sides[i] += matchsticks[idx];
            if (backtrack(matchsticks, target, sides, idx + 1)) {
                return true;
            }
            sides[i] -= matchsticks[idx];
        }
        return false;
    }

    bool makesquare(vector<int>& matchsticks) {
        if (matchsticks.size() < 4) {
            return false;
        }
        int sum = 0;
        for (int len : matchsticks) {
            sum += len;
        }
        if (sum % 4 != 0) {
            return false;
        }
        int target = sum / 4;
        sort(matchsticks.rbegin(), matchsticks.rend());
        if (matchsticks[0] > target) {
            return false;
        }
        vector<int> sides(4, 0);
        return backtrack(matchsticks, target, sides, 0);
    }
};