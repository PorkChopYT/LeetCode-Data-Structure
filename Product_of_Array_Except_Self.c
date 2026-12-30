// https://leetcode.com/problems/product-of-array-except-self/description/
// Build prefix and suffix array, and observe that the answer is pre[i-1]*suf[i+1].

// Note: The returned array must be malloced, assume caller calls free().

int* productExceptSelf(int* nums, int numsSize, int* returnSize) {
    int n = numsSize;
    int *prefix = malloc(n * sizeof(int));
    int *suffix = malloc(n * sizeof(int));
    int *ans = malloc(n * sizeof(int));

    // Build prefix and suffix products.
    prefix[0] = nums[0];
    suffix[n-1] = nums[n-1];

    for(int i = 1; i < n; i++)
        prefix[i] = prefix[i-1] * nums[i];

    for(int i = n-2; i >= 0; i--)
        suffix[i] = suffix[i+1] * nums[i];

    // Calculate the product of all elements except nums[i].
    for(int i = 0; i < n; i++) {
        int left = (i == 0) ? 1 : prefix[i-1];
        int right = (i == n-1) ? 1 : suffix[i+1];
        ans[i] = left * right;
    }

    free(prefix);
    free(suffix);

    *returnSize = n;
    return ans;
}
