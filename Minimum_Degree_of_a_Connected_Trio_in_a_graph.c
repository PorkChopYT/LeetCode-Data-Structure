// https://leetcode.com/problems/minimum-degree-of-a-connected-trio-in-a-graph/description/?envType=problem-list-v2&envId=graph
// Iterating all possible unordered pair (i, j, k), and check if it forms a triangle.
// Since for every edge, it contribution of the total degree is 2 (total of 6 for g[i][j], g[i][k], g[j][k])
// Check min(ans, deg[i]+deg[j]+deg[k])


#define min(a, b) ((a) < (b) ? (a) : (b))

int minTrioDegree(int n, int** edges, int edgesSize, int* edgesColSize) {
    // Build the adjacency matrix.
    int **graph = malloc(n * sizeof(int*));
    for(int i = 0; i < n; i++) graph[i] = calloc(n, sizeof(int));

    // Add undirected edges to the graph.
    for(int i = 0; i < edgesSize; i++) {
        int u = edges[i][0] - 1;
        int v = edges[i][1] - 1;
        graph[u][v] = graph[v][u] = 1;
    }

    // Calculate the degree of each vertex.
    int *degree = malloc(n * sizeof(int));
    for(int i = 0; i < n; i++) {
        degree[i] = 0;
        for(int j = 0; j < n; j++)
            if(graph[i][j]) degree[i]++;
    }

    // Enumerate all possible triplets to find a connected trio.
    int ans = (int)1e9;
    for(int i = 0; i < n; i++) {
        for(int j = i+1; j < n; j++) {
            if(!graph[i][j]) continue;
            for(int k = j+1; k < n; k++) {
                if(!graph[i][k] || !graph[j][k]) continue;
                // Subtract the three internal edges counted twice.
                ans = min(ans, degree[i] + degree[j] + degree[k] - 6);
            }
        }
    }
    // Free allocated memory.
    for(int i = 0; i < n; i++) free(graph[i]);
    free(graph);
    free(degree);

    // Return -1 if no connected trio exists.
    if(ans == (int)1e9) ans = -1;
    return ans;
}
