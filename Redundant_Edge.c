// https://leetcode.com/problems/redundant-connection/description/?envType=problem-list-v2&envId=union-find
// Use DSU, and for find(v) = find(u), it forms a cycle, and just report that edge.


/**
 * Note: The returned array must be malloced, assume caller calls free().
 */

int *parent, *size;

// Find the root of the set and apply path compression.
int find(int u) {
    if(parent[u] == u) return u;
    return parent[u] = find(parent[u]);
}

// Merge two sets using union by size.
void unite(int u, int v) {
    u = find(u);
    v = find(v);

    // Both vertices already belong to the same set.
    if(u == v) return;

    // Always merge the smaller set into the larger set.
    if(size[u] < size[v]) {
        int temp = u;
        u = v;
        v = temp;
    }

    parent[v] = u;
    size[u] += size[v];
}

int* findRedundantConnection(int** edges, int edgesSize,
                             int* edgesColSize, int* returnSize) {
    parent = malloc(1001 * sizeof(int));
    size = malloc(1001 * sizeof(int));

    // Initialize each vertex as an independent set.
    for(int i = 0; i <= 1000; i++) {
        parent[i] = i;
        size[i] = 1;
    }

    int u = 0, v = 0;

    // Process each edge and check whether it creates a cycle.
    for(int i = 0; i < edgesSize; i++) {
        u = edges[i][0];
        v = edges[i][1];

        // If both vertices have the same root, this edge creates a cycle.
        if(find(u) == find(v)) break;

        unite(u, v);
    }

    // Return the edge that creates the cycle.
    int *ans = malloc(2 * sizeof(int));
    ans[0] = u;
    ans[1] = v;
    *returnSize = 2;

    free(parent);
    free(size);

    return ans;
}
