// https://leetcode.com/problems/group-anagrams/description/?envType=problem-list-v2&envId=hash-table
// Use trie. It is a tree structure storing the prefix of a string.
// Sort each string, if two string are the same, they will reach the same node; therefore, we can group them together.
// This could also be solved using hash.
// Without data strcture, sort every string then sort the whole array again, you can see that anagrams are automatically grouped.

/**
 * Return an array of arrays of size *returnSize.
 * The sizes of the arrays are returned as *returnColumnSizes.
 * Note: Both returned array and *returnColumnSizes must be malloced.
 */

#define max(a, b) ((a) > (b) ? (a) : (b))

// =================== Dynamic Array ====================

struct dynamic_array {
    int cap, sz;
    char **s;
};

void initialize_da(struct dynamic_array *cur) {
    cur->cap = 1;
    cur->sz = 0;
    cur->s = malloc(sizeof(char*));
}

void expand(struct dynamic_array *cur) {
    cur->cap *= 2;
    cur->s = realloc(cur->s, cur->cap * sizeof(char*));
}

void push_back(struct dynamic_array *cur, char *s) {
    if(cur->sz == cur->cap) expand(cur);
    cur->s[cur->sz++] = s;
}

// ======================= Trie =========================

int used;

struct Tree {
    int id, cnt;
    struct Tree **nxt;
};

void initialize(struct Tree *node) {
    node->id = 0;
    node->cnt = 0;
    node->nxt = calloc(26, sizeof(struct Tree*));
}

// Find or create the node corresponding to the given string.
struct Tree* insert(char *s, struct Tree *head) {
    int len = strlen(s);

    for(int i = 0; i < len; i++) {
        int cur = s[i] - 'a';

        // Create a new child if it does not exist.
        if(head->nxt[cur] == NULL) {
            head->nxt[cur] = malloc(sizeof(struct Tree));
            initialize(head->nxt[cur]);
        }

        head = head->nxt[cur];
    }

    // Assign a unique ID to each new string.
    if(!head->cnt) head->id = used++;

    // Count how many strings correspond to this node.
    head->cnt++;

    return head;
}

// Free the entire Trie.
void destroy(struct Tree *node) {
    if(node == NULL) return;

    for(int i = 0; i < 26; i++)
        destroy(node->nxt[i]);

    free(node->nxt);
    free(node);
}

// ======================================================

// Compare two characters for qsort.
int cmp(const void *a, const void *b) {
    return *(const char*)a - *(const char*)b;
}

char*** groupAnagrams(char** strs, int strsSize,
                      int* returnSize, int** returnColumnSizes) {
    int n = strsSize;
    used = 0;

    // Create sorted copies of all strings.
    char **arr = malloc(n * sizeof(char*));

    for(int i = 0; i < n; i++) {
        arr[i] = malloc((strlen(strs[i]) + 1) * sizeof(char));
        strcpy(arr[i], strs[i]);
    }

    // Sort each string to obtain its anagram key.
    for(int i = 0; i < n; i++)
        qsort(arr[i], strlen(arr[i]), sizeof(char), cmp);

    // Initialize the Trie.
    struct Tree *tree = malloc(sizeof(struct Tree));
    initialize(tree);

    // Initialize the answer groups.
    *returnSize = 0;

    struct dynamic_array *ans = malloc(n * sizeof(struct dynamic_array));

    for(int i = 0; i < n; i++)
        initialize_da(&ans[i]);

    // Group strings using their sorted representations.
    for(int i = 0; i < n; i++) {
        struct Tree *temp = insert(arr[i], tree);

        // Each Trie node corresponds to one anagram group.
        *returnSize = max(temp->id + 1, *returnSize);

        push_back(&ans[temp->id], strs[i]);
    }

    // Allocate the column sizes for the returned array.
    *returnColumnSizes = malloc(*returnSize * sizeof(int));

    for(int i = 0; i < *returnSize; i++)
        (*returnColumnSizes)[i] = ans[i].sz;

    // Transfer the dynamic arrays into the final result.
    char ***final = malloc(*returnSize * sizeof(char**));

    for(int i = 0; i < *returnSize; i++)
        final[i] = ans[i].s;

    // Free temporary resources.
    for(int i = 0; i < n; i++)
        free(arr[i]);

    free(arr);
    free(ans);
    destroy(tree);

    return final;
}
