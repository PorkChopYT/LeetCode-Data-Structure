// https://leetcode.com/problems/is-graph-bipartite/?envType=problem-list-v2&envId=graph
// Regular 2-color algorithm, using the definition of a bipartite graph.

void dfs(int u, int **graph, int *has_ans, int *degree,
         int *visited, int *color, int cur_color) {
    if(!(*has_ans)) return;

    // Mark the current vertex as visited and assign its color.
    visited[u] = 1;
    color[u] = cur_color;

    // Traverse all adjacent vertices.
    for(int i = 0; i < degree[u]; i++) {
        int v = graph[u][i];

        // Adjacent vertices must have different colors.
        if(color[v] == cur_color) {
            *has_ans = 0;
            return;
        }

        // Visit unvisited neighbors with the opposite color.
        if(!visited[v])
            dfs(v, graph, has_ans, degree, visited, color, (cur_color+1)%2);
    }
}

bool isBipartite(int** graph, int graphSize, int* graphColSize) {
    int n = graphSize;
    int has_ans = 1;

    int *visited = calloc(n, sizeof(int));
    int *color = malloc(n * sizeof(int));

    // Initialize all vertices as uncolored.
    for(int i = 0; i < n; i++)
        color[i] = -1;

    // Check every connected component of the graph.
    for(int i = 0; i < n; i++) {
        if(!visited[i])
            dfs(i, graph, &has_ans, graphColSize, visited, color, 0);
    }

    free(visited);
    free(color);

    return has_ans;
}
