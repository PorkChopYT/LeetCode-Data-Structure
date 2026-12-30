// https://leetcode.com/problems/ugly-number-ii/?envType=problem-list-v2&envId=hash-table
// Since the 1690th ugly number does not exceed 2^31-1, therefore, do recursion should be fine.

const int INT_MAX = 2147483647;

// Calculate 2^a * 3^b * 5^c.
// Return -1 if the result exceeds INT_MAX.
int cal(int a, int b, int c) {
    int ans = 1;

    for(int i = 0; i < a; i++) {
        if(ans > INT_MAX / 2) return -1;
        ans *= 2;
    }

    for(int i = 0; i < b; i++) {
        if(ans > INT_MAX / 3) return -1;
        ans *= 3;
    }

    for(int i = 0; i < c; i++) {
        if(ans > INT_MAX / 5) return -1;
        ans *= 5;
    }

    return ans;
}

// Compare two integers for qsort.
int cmp(const void *a, const void *b) {
    int x = *(const int*)a;
    int y = *(const int*)b;

    return (x > y) - (x < y);
}

int nthUglyNumber(int n) {
    int *arr = malloc(9000 * sizeof(int));
    int size = 0;

    // Enumerate all possible combinations of 2^a * 3^b * 5^c.
    for(int a = 0; a <= 31; a++) {
        for(int b = 0; b <= 19; b++) {
            for(int c = 0; c <= 13; c++) {
                int cur = cal(a, b, c);

                // Further increasing c will only cause overflow.
                if(cur == -1) break;

                arr[size++] = cur;
            }
        }
    }

    // Sort all generated Ugly Numbers.
    qsort(arr, size, sizeof(int), cmp);

    int ans = arr[n-1];
    free(arr);

    return ans;
}
