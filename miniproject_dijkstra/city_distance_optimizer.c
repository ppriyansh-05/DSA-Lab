#include <stdio.h>
#include <string.h>
#define INF 9999
#define MAX 100   // Increased limit to allow more cities

char cities[MAX][20] = {
    "Pune", "Mumbai", "Nashik", "Nagpur", "Delhi", "Jaipur",
    "Surat", "Ahmedabad", "Indore", "Bhopal", "Chennai",
    "Bengaluru", "Hyderabad", "Kolkata", "Patna",
    "Lucknow", "Chandigarh", "Coimbatore", "Vadodara", "Rajkot"
};

int cityCount = 20; // Current number of cities

// Function to get index of a city by name
int getCityIndex(char name[]) {
    for (int i = 0; i < cityCount; i++) {
        if (strcasecmp(cities[i], name) == 0)
            return i;
    }
    return -1;
}

// Dijkstra’s Algorithm
void dijkstra(int G[MAX][MAX], int n, int startnode, int endnode) {
    int cost[MAX][MAX], distance[MAX], pred[MAX];
    int visited[MAX], count, mindistance, nextnode, i, j;

    for (i = 0; i < n; i++)
        for (j = 0; j < n; j++)
            cost[i][j] = (G[i][j] == 0) ? INF : G[i][j];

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
        for (i = 0; i < n; i++)
            if (distance[i] < mindistance && !visited[i]) {
                mindistance = distance[i];
                nextnode = i;
            }

        visited[nextnode] = 1;

        for (i = 0; i < n; i++)
            if (!visited[i])
                if (mindistance + cost[nextnode][i] < distance[i]) {
                    distance[i] = mindistance + cost[nextnode][i];
                    pred[i] = nextnode;
                }

        count++;
    }

    if (distance[endnode] == INF) {
        printf("\nNo path exists between %s and %s.\n", cities[startnode], cities[endnode]);
        return;
    }

    printf("\nShortest distance from %s to %s: %d km\n",
           cities[startnode], cities[endnode], distance[endnode]);

    printf("Path: ");
    int path[MAX], k = 0;
    j = endnode;
    while (j != startnode) {
        path[k++] = j;
        j = pred[j];
    }
    path[k] = startnode;

    for (int m = k; m >= 0; m--) {
        printf("%s", cities[path[m]]);
        if (m != 0)
            printf(" -> ");
    }
    printf("\n");
}

// Add a new city and its distances
void addCity(int G[MAX][MAX]) {
    if (cityCount >= MAX) {
        printf("\nCannot add more cities! Limit reached (%d cities).\n", MAX);
        return;
    }

    char newCity[20];
    printf("\nEnter name of new city: ");
    scanf("%s", newCity);

    // Check if already exists
    if (getCityIndex(newCity) != -1) {
        printf("City already exists!\n");
        return;
    }

    strcpy(cities[cityCount], newCity);

    printf("Enter distances from %s to other %d cities:\n", newCity, cityCount);
    for (int i = 0; i < cityCount; i++) {
        printf("Distance to %s (0 if no direct road): ", cities[i]);
        scanf("%d", &G[cityCount][i]);
        G[i][cityCount] = G[cityCount][i]; // symmetric distance
    }

    // Initialize new city's distance to itself as 0
    G[cityCount][cityCount] = 0;

    cityCount++;
    printf("\nCity '%s' added successfully! Total cities: %d\n", newCity, cityCount);
}

int main() {
    int G[MAX][MAX] = {0};

    // Initialize base 20-city matrix
    int initial[20][20] = {
        {0,150,210,720,1470,1240,420,660,620,780,910,850,560,2050,1700,1400,1550,980,720,780},
        {150,0,160,780,1420,1140,300,500,580,740,1030,980,620,1950,1650,1350,1450,1050,650,700},
        {210,160,0,720,1300,1000,320,560,580,700,980,950,640,1800,1500,1200,1400,1000,580,640},
        {720,780,720,0,1040,900,880,820,460,350,1050,1100,500,1300,1000,900,1200,1400,880,820},
        {1470,1420,1300,1040,0,270,1180,950,810,780,2200,2150,1550,1500,1100,500,250,2300,950,900},
        {1240,1140,1000,900,270,0,950,720,720,700,1950,1900,1400,1300,1050,650,500,2100,850,780},
        {420,300,320,880,1180,950,0,260,600,780,970,950,670,1800,1550,1250,1350,1000,300,200},
        {660,500,560,820,950,720,260,0,540,720,940,920,650,1700,1450,1150,1250,950,130,150},
        {620,580,580,460,810,720,600,540,0,200,1100,1080,700,1300,1000,800,1000,1200,550,500},
        {780,740,700,350,780,700,780,720,200,0,1150,1120,650,1250,950,700,950,1250,600,520},
        {910,1030,980,1050,2200,1950,970,940,1100,1150,0,330,520,1650,2000,1900,2150,500,920,940},
        {850,980,950,1100,2150,1900,950,920,1080,1120,330,0,570,1600,1950,1850,2100,400,900,920},
        {560,620,640,500,1550,1400,670,650,700,650,520,570,0,1450,1750,1600,1700,750,640,660},
        {2050,1950,1800,1300,1500,1300,1800,1700,1300,1250,1650,1600,1450,0,600,900,1200,1800,1600,1500},
        {1700,1650,1500,1000,1100,1050,1550,1450,1000,950,2000,1950,1750,600,0,500,800,2000,1450,1400},
        {1400,1350,1200,900,500,650,1250,1150,800,700,1900,1850,1600,900,500,0,350,1800,1150,1100},
        {1550,1450,1400,1200,250,500,1350,1250,1000,950,2150,2100,1700,1200,800,350,0,2300,1150,1080},
        {980,1050,1000,1400,2300,2100,1000,950,1200,1250,500,400,750,1800,2000,1800,2300,0,950,980},
        {720,650,580,880,950,850,300,130,550,600,920,900,640,1600,1450,1150,1150,950,0,120},
        {780,700,640,820,900,780,200,150,500,520,940,920,660,1500,1400,1100,1080,980,120,0}
    };

    // Copy initial matrix into G
    for (int i = 0; i < cityCount; i++)
        for (int j = 0; j < cityCount; j++)
            G[i][j] = initial[i][j];

    int choice;
    char source[20], destination[20];

    do {
        printf("\n====== CITY PATH FINDER MENU ======\n");
        printf("1. Find shortest path between two cities\n");
        printf("2. Show all available city names\n");
        printf("3. Add a new city and its distances\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("\nEnter source city: ");
                scanf("%s", source);
                printf("Enter destination city: ");
                scanf("%s", destination);

                int src = getCityIndex(source);
                int dest = getCityIndex(destination);

                if (src == -1 || dest == -1) {
                    printf("Invalid city name entered! Try again.\n");
                    break;
                }

                dijkstra(G, cityCount, src, dest);
                break;

            case 2:
                printf("\nAvailable cities:\n");
                for (int i = 0; i < cityCount; i++)
                    printf("%d. %s\n", i + 1, cities[i]);
                break;

            case 3:
                addCity(G);
                break;

            case 4:
                printf("\nExiting program. Goodbye!\n");
                break;

            default:
                printf("Invalid choice! Please try again.\n");
        }

    } while (choice != 4);

    return 0;
}
