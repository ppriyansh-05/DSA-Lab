#include <stdio.h>
#define INF 9999
void djikstra(int V , int graph[V][V], int start)
{
	int distance[V], visited[V] , i;
	for(i=0 ; i< V ; i++)
	{
		distance[i] = INF;
		visited[i] = 0;
	}
	distance[start] = 0;
	int count, v;
	for(count = 0 ; count < V-1 ; count++)
	{
		int mindistance = INF , nextnode;
		for(v= 0 ; v < V ; v++)
		{
			if (visited[v] == 0 && distance[v] < mindistance)
			{
				mindistance = distance[v];
				nextnode = v;
			}
			
		}
		visited[nextnode] = 1;
		
		for (v = 0 ; v < V ; v++)
		{
			if (visited[v] == 0 && graph[nextnode][v] != 0)
			{
				int newdist = distance[nextnode] + graph[nextnode][v];
				if (newdist < distance[v])
				{
					distance[v] = newdist;
				}
			}
	    }  
	}
    printf("\n Vertex from source\n");
	for(i = 0 ; i < V ; i++)
	{
		printf("%d : %d\n" , i+1, distance[i]);
	}
}
int main()
{
  int V;
  printf("Enter the number of vertices : ");
  scanf("%d", &V);
  int graph[V][V] , i , j;
  for(i=0 ; i < V ; i++)
  {
  	    printf("Enter values for row %d : \n" , i+1);
		for(j=0 ; j < V ; j++)
		{
			scanf("%d" , &graph[i][j]);
		}
   }
   int startnode;
   printf("Enter the starting vertice ( 1 - %d) : " , V);
   scanf("%d" , &startnode); 
   if (startnode > 0 && startnode <= V)
       djikstra(V , graph , startnode-1);
   else
      printf("Invalid vertex\n");
   return 0;
   
}

