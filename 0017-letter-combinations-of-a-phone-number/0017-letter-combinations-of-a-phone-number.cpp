class Solution {
public:
    void backtrack(string &digits, unordered_map<char, string> &mp, string &temp, vector<string> &result, int idx) {
        if (idx == digits.size()) {
            result.push_back(temp);
            return;
        }
        char ch = digits[idx];
        string str = mp[ch];
        for (int i = 0; i < str.size(); i++) {
            temp.push_back(str[i]);
            backtrack(digits, mp, temp, result, idx + 1);
            temp.pop_back();
        }
    }

    vector<string> letterCombinations(string digits) {
        if (digits.size() == 0) {
            return {};
        }
        vector<string> result;
        unordered_map<char, string> mp;
        mp['2'] = "abc";
        mp['3'] = "def";
        mp['4'] = "ghi";
        mp['5'] = "jkl";
        mp['6'] = "mno";
        mp['7'] = "pqrs";
        mp['8'] = "tuv";
        mp['9'] = "wxyz";
        string temp = "";
        backtrack(digits, mp, temp, result, 0);
        return result;
    }
};