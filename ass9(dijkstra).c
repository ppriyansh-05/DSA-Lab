#include <stdio.h>
#include <limits.h>

#define MAX 20
#define INF 9999

void dijkstra(int graph[MAX][MAX], int n, int start) {
    int cost[MAX][MAX], dist[MAX], visited[MAX], count, minDist, nextNode, i, j;

    // Create cost matrix (INF if no direct edge)
    for(i = 0; i < n; i++)
        for(j = 0; j < n; j++)
            if(graph[i][j] == 0)
                cost[i][j] = INF;
            else
                cost[i][j] = graph[i][j];

    // Initialize distance and visited arrays
    for(i = 0; i < n; i++) {
        dist[i] = cost[start][i];
        visited[i] = 0;
    }

    dist[start] = 0;
    visited[start] = 1;
    count = 1;

    // Find shortest path for all nodes
    while(count < n - 1) {
        minDist = INF;

        // Find unvisited node with smallest distance
        for(i = 0; i < n; i++)
            if(dist[i] < minDist && !visited[i]) {
                minDist = dist[i];
                nextNode = i;
            }

        visited[nextNode] = 1;

        // Update distances of neighbors of nextNode
        for(i = 0; i < n; i++)
            if(!visited[i])
                if(minDist + cost[nextNode][i] < dist[i])
                    dist[i] = minDist + cost[nextNode][i];

        count++;
    }

    // Print results
    printf("\nShortest distances from source vertex %d:\n", start);
    for(i = 0; i < n; i++) {
        if(dist[i] == INF)
            printf("%d -> %d = INF (Not Reachable)\n", start, i);
        else
            printf("%d -> %d = %d\n", start, i, dist[i]);
    }
}

int main() {
    int graph[MAX][MAX], n, start, i, j;

    printf("Enter number of vertices: ");
    scanf("%d", &n);

    printf("Enter adjacency matrix (0 if no edge):\n");
    for(i = 0; i < n; i++)
        for(j = 0; j < n; j++)
            scanf("%d", &graph[i][j]);

    printf("Enter starting vertex: ");
    scanf("%d", &start);

    dijkstra(graph, n, start);

    return 0;
}
