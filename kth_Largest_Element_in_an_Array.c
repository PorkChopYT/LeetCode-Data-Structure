// https://leetcode.com/problems/kth-largest-element-in-an-array/description/?envType=problem-list-v2&envId=array
// Using binary search on answer to solve this problem.
// Observe that for f(x) = number of element s.t. a[i] >= x, it is monotonically decreasing.
// Therefore, we can binary search on f(x) to find the largest x, and it should be our answer.

int count(int cand, int *nums, int *numsSize){
    // counting how many elements satisfy a_i >= candidate.
    int total = 0; 
    for(int i = 0; i < *numsSize; i++) if(nums[i] >= cand) total++;
    return total;
}

int findKthLargest(int* nums, int numsSize, int k) {
    int l_bound= = -10000, r_bound = 10000;
    while(l_bound < r_bound){
        int mid = l_bound+(r_bound-l_bound)/2;
        if(count(mid, nums, &numsSize) >= k) l_bound = mid+1; 
        else r_bound = mid;
    }
    return l_bound-1;
}
