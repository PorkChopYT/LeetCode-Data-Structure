// https://leetcode.com/problems/kth-smallest-element-in-a-bst/description/?envType=problem-list-v2&envId=binary-search-tree
// The algorithm is presented in class.

/**
 * Definition for a binary tree node.
 * struct TreeNode {
 *     int val;
 *     struct TreeNode *left;
 *     struct TreeNode *right;
 * };
 */

// Perform inorder traversal to find the k-th smallest element.
int dfs(struct TreeNode *node, int k, int *count, int *ans) {
    if(node == NULL || *ans != -1) return 0;

    // Traverse the left subtree first.
    dfs(node->left, k, count, ans);

    if(*ans != -1) return 0;

    // Visit the current node.
    (*count)++;

    // Check whether the current node is the k-th smallest element.
    if(*count == k) {
        *ans = node->val;
        return 0;
    }

    // Traverse the right subtree.
    dfs(node->right, k, count, ans);

    return 0;
}

int kthSmallest(struct TreeNode* root, int k) {
    int count = 0;
    int ans = -1;

    dfs(root, k, &count, &ans);

    return ans;
}
