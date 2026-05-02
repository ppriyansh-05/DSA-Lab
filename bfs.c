#include <stdio.h>
#define MAX 100
int V , graph[MAX][MAX] ,queue[MAX],visited[MAX];
int front = -1, rear = -1;
void enqueue(int vertex)
{
	if (rear == MAX - 1)
	     printf("Queue is full\n");
	else
	{
		if(front == -1)
		{
		
		   front = 0;
		   
		}
		rear++;
	    queue[rear] = vertex;
    }
    
}

int dequeue()
{
	int vertex;
	if(front == -1)
	{
		printf("Queue is empty\n");
		return -1;
	}
	else
	{
		vertex = queue[front];
		front++;
		if(front>rear)
		   front = rear = -1;
	}
	return vertex;
}

void bfs(int start)
{
	enqueue(start);
	visited[start] = 1;
	while(front!= -1)
	{
		int i;
		int current = dequeue();
		printf("%d " , current);
		for(i=0 ; i < V ; i++)
		{
			if(graph[current][i] == 1 && visited[i]== 0 )
			{
				enqueue(i);
				visited[i]= 1;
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
	{
        bfs(start);
    } else 
	{
        printf("Invalid starting vertex!\n");
    }
    
	
}
