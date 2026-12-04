class Solution {
public:
    int maxi = INT_MIN;

    int maxGain(TreeNode* root) {
        if (!root) return 0;

        int left = max(0, maxGain(root->left));
        int right = max(0, maxGain(root->right));
        maxi = max(maxi, root->val + left + right);
        return root->val + max(left, right);
    }

    int maxPathSum(TreeNode* root) {
        maxGain(root);
        return maxi;
    }
};