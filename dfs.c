#include <stdio.h>
#include <stdlib.h>
#define MAX 100

int stack[MAX] , top = -1;
int visited[MAX];
int graph[MAX][MAX];
int V;

void push(int vertex)
{
	if (top == MAX -1)
		printf("Stack Overflow\n");
	else
		stack[++top] = vertex;
}

int pop()
{
	if (top == -1)
	   return -1;
	else
	   return stack[top--];
	
}

void dfs(int start)
{
	push(start);
	visited[start] = 1;
	printf("DFS Path : ");
	while(top != -1)
	{
		int i;
		int current = pop();
		printf("%d ", current);
		
		for(i=0 ; i < V ; i++)
		{
			if (graph[current][i] == 1 && visited[i] == 0)
			{
				push(i);
				visited[i] = 1;
			}
		}
	}
}

int main()
{
	int src , dest , i ,j;
	printf("Enter the number of vertices : ");
	scanf("%d" , &V);
	for(i=0 ; i < V ; i++)
    {
  	    printf("Enter values for row %d : \n" , i+1);
		for(j=0 ; j < V ; j++)
		{
			scanf("%d" , &graph[i][j]);
		}
    }
    for(i = 0 ; i < V ; i++)
        visited[i] = 0;
    int start;
    printf("Enter starting node : ");
    scanf("%d" , &start);
    if (start >= 0 && start < V) 
        dfs(start);
	else 
        printf("Invalid starting vertex!\n");
}
