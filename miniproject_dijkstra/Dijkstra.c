#include <stdio.h>
#define INF 9999
#define MAX 10

void dijkstra(int G[MAX][MAX], int n, int startnode) {
    int cost[MAX][MAX], distance[MAX], pred[MAX];
    int visited[MAX], count, mindistance, nextnode, i, j;

    // Create cost matrix
    for (i = 0; i < n; i++)
        for (j = 0; j < n; j++)
            if (G[i][j] == 0)
                cost[i][j] = INF;
            else
                cost[i][j] = G[i][j];

    // Initialize
    for (i = 0; i < n; i++) {
        distance[i] = cost[startnode][i];
        pred[i] = startnode;
        visited[i] = 0;
    }

    distance[startnode] = 0;
    visited[startnode] = 1;
    count = 1;

    while (count < n - 1) {
        mindistance = INF;

        // Find next node with minimum distance
        for (i = 0; i < n; i++)
            if (distance[i] < mindistance && !visited[i]) {
                mindistance = distance[i];
                nextnode = i;
            }

        visited[nextnode] = 1;

        // Update distances
        for (i = 0; i < n; i++)
            if (!visited[i])
                if (mindistance + cost[nextnode][i] < distance[i]) {
                    distance[i] = mindistance + cost[nextnode][i];
                    pred[i] = nextnode;
                }

        count++;
    }

    // Print shortest distances and paths
    printf("\nShortest distances from city %d:\n", startnode);
    for (i = 0; i < n; i++) {
        if (i != startnode) {
            printf("\nCity %d → %d : %d", startnode, i, distance[i]);

            // Print path in forward order
            int path[MAX], k = 0;
            j = i;
            while (j != startnode) {
                path[k++] = j;
                j = pred[j];
            }
            path[k] = startnode;

            printf("\nPath: ");
            for (int m = k; m >= 0; m--) {
                printf("%d", path[m]);
                if (m != 0)
                    printf(" -> ");
            }
            printf("\n");
        }
    }
}

int main() {
    int G[MAX][MAX], i, j, n, u;

    printf("Enter number of cities: ");
    scanf("%d", &n);

    printf("Enter the adjacency matrix:\n");
    for (i = 0; i < n; i++)
        for (j = 0; j < n; j++)
            scanf("%d", &G[i][j]);

    printf("Enter the starting city: ");
    scanf("%d", &u);

    dijkstra(G, n, u);

    return 0;
}
