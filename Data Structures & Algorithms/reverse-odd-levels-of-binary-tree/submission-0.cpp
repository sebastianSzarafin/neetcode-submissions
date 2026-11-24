/**
 * Definition for a binary tree node.
 * struct TreeNode {
 *     int val;
 *     TreeNode *left;
 *     TreeNode *right;
 *     TreeNode() : val(0), left(nullptr), right(nullptr) {}
 *     TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
 *     TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
 * };
 */

class Solution {
public:
    TreeNode* reverseOddLevels(TreeNode* root) {
        if (!root) { return nullptr; }
        
        int level = 0;
        int processed = 0;
        int required = 1;
        std::deque<TreeNode*> q1{};
        std::deque<TreeNode*> q2{};
        q1.push_back(root);

        while (!q1.empty()) {
            auto node = q1.front();

            if (node->left) { q1.push_back(node->left); }
            if (node->right) { q1.push_back(node->right); }

            q1.pop_front();
            q2.push_back(node);

            processed++;

            if (processed == required) {
                level++;
                if (level % 2 == 0) {
                    for (int i = 0; i < q2.size() / 2; ++i) {
                        std::swap(q2[i]->val, q2[q2.size() - 1 - i]->val);
                    }
                }
                q2.clear();
                
                processed = 0;
                required *= 2;
            }
        }
        
        return root;
    }
};
