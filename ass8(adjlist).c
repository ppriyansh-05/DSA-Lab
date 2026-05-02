#include <stdio.h>
#include <stdlib.h>

struct Node {
    int vertex;
    struct Node* next;
};

struct Graph {
    int numVertices;
    struct Node** adjLists;  // array of linked list pointers
};

// Function to create a new node
struct Node* createNode(int v) {
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    newNode->vertex = v;
    newNode->next = NULL;
    return newNode;
}

// Function to create a graph
struct Graph* createGraph(int vertices) {
    struct Graph* graph = (struct Graph*)malloc(sizeof(struct Graph));
    graph->numVertices = vertices;
    graph->adjLists = (struct Node**)malloc(vertices * sizeof(struct Node*));

    for(int i = 0; i < vertices; i++)
        graph->adjLists[i] = NULL;

    return graph;
}

// Function to add edge (directed)
void addEdge(struct Graph* graph, int src, int dest) {
    struct Node* newNode = createNode(dest);
    newNode->next = graph->adjLists[src];
    graph->adjLists[src] = newNode;
}

// Function to delete a node (vertex)
void deleteNode(struct Graph* graph, int vertex) {
    if(vertex >= graph->numVertices) {
        printf("Invalid vertex!\n");
        return;
    }

    // Delete all edges from this vertex
    struct Node* temp = graph->adjLists[vertex];
    while(temp != NULL) {
        struct Node* toDelete = temp;
        temp = temp->next;
        free(toDelete);
    }
    graph->adjLists[vertex] = NULL;

    // Delete all edges TO this vertex
    for(int i = 0; i < graph->numVertices; i++) {
        struct Node *curr = graph->adjLists[i], *prev = NULL;
        while(curr != NULL) {
            if(curr->vertex == vertex) {
                if(prev == NULL)
                    graph->adjLists[i] = curr->next;
                else
                    prev->next = curr->next;
                free(curr);
                break;
            }
            prev = curr;
            curr = curr->next;
        }
    }

    printf("Vertex %d deleted successfully (edges removed too)\n", vertex);
}

// Function to display the graph
void displayGraph(struct Graph* graph) {
    for(int i = 0; i < graph->numVertices; i++) {
        struct Node* temp = graph->adjLists[i];
        printf("Vertex %d: ", i);
        while(temp) {
            printf("-> %d ", temp->vertex);
            temp = temp->next;
        }
        printf("\n");
    }
}

// Main menu-driven program
int main() {
    int vertices, choice, src, dest, vertex;
    struct Graph* graph = NULL;

    while(1) {
        printf("\n--- Graph using Adjacency List ---\n");
        printf("1. Create Graph\n2. Add Edge\n3. Delete Node\n4. Display Graph\n5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1:
                printf("Enter number of vertices: ");
                scanf("%d", &vertices);
                graph = createGraph(vertices);
                printf("Graph created with %d vertices.\n", vertices);
                break;

            case 2:
                if(graph == NULL) {
                    printf("Create a graph first!\n");
                    break;
                }
                printf("Enter source and destination vertex: ");
                scanf("%d %d", &src, &dest);
                addEdge(graph, src, dest);
                printf("Edge added successfully!\n");
                break;

            case 3:
                if(graph == NULL) {
                    printf("Create a graph first!\n");
                    break;
                }
                printf("Enter vertex to delete: ");
                scanf("%d", &vertex);
                deleteNode(graph, vertex);
                break;

            case 4:
                if(graph == NULL) {
                    printf("Create a graph first!\n");
                    break;
                }
                displayGraph(graph);
                break;

            case 5:
                exit(0);

            default:
                printf("Invalid choice!\n");
        }
    }
    return 0;
}
