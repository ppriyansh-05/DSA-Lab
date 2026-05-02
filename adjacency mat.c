#include <stdio.h>
#include <stdlib.h>
struct Node
{
	int data;
	struct Node* next;
};

struct Node* createnode(int data)
{
	struct Node* newnode = (struct Node* )malloc(sizeof(struct Node));
	newnode->data = data;
	newnode->next = NULL;
	return newnode;
}

void insertedge(struct Node* adj[] , int src , int dest)
{
	struct Node* newnode = createnode(dest);
	struct Node* temp = adj[src];
	if (adj[src] == NULL)
	{
		adj[src] = newnode;
		return;
	}
	while(temp->next != NULL)
	{
		temp = temp->next;
	}
	temp->next = newnode;
}

void deleteedge(struct Node* adj[] , int src , int dest)
{
	struct Node* temp = adj[src];
	struct Node* prev = NULL;
	
	while (temp!= NULL && temp->data != dest)
	{
		prev = temp;
		temp = temp->next;
	}
	
	if (temp != NULL)
	{
		if(prev == NULL)
		    adj[src] = temp->next;
	    else
	        prev->next = temp->next;
	    free(temp);
	    printf("Edge from %d to %d deleted\n" , src , dest);
	}
	else
	   printf("Edge from %d to %d not found\n" , src, dest);
}

void displayadjlist(struct Node* adj[] , int V)
{
	int i;
	for ( i = 0 ; i < V ; i++)
	{
		printf("%d: ", i+1);
		struct Node* temp = adj[i];
		while (temp != NULL)
		{
			printf("%d -> " , temp->data);
			temp = temp->next;
		}
		printf("NULL\n");
	}
}

int main()
{
	int i , V;
	printf("Enter the number of vertices : ");
	scanf("%d", &V);
	struct Node* adj[V];
	for (i = 0 ; i < V ; i++)
	{
		adj[i] = NULL;
    }
	int choice , src , dest;
	do
	{
		printf("\nGraph adjacency list\n");
		printf("1. Insert Edge\n");
		printf("2. Delete Edge\n");
		printf("3. Display adjacency list\n");
		printf("4. Exit\n");
		printf("Enter your choice : ");
		scanf("%d" , &choice);
		switch(choice)
		{
			case 1:
				printf("Enter source and destination vertices : ");
				scanf("%d %d", &src, &dest);
				if(src >0 && src <= V && dest > 0 && dest <= V)
				{
					insertedge(adj , src-1, dest);
					printf("Edge from %d to %d inserted.\n", src , dest);
				}
				else
				{
					printf("Invalid vertices! Please enter values between 1 and %d\n", V);	
				}
				break;
			case 2:
				printf("Enter source and destination vertices to delete edge : ");
				scanf("%d %d" , &src , &dest);
				if(src > 0 && src <= V && dest > 0 && dest <= V)
				{
					deleteedge(adj , src-1 , dest);
				}
				else
				{
					printf("Invalid vertices! Please enter values between 1 and %d\n", V);
				}
				break;
			case 3:
				displayadjlist(adj , V);
				break;
			case 4:
				printf("Exiting...\n");
				break;
			default:
				printf("Invalid choice\n");
				break;
		}
	}
	while (choice!=4);
	return 0;
	
}
