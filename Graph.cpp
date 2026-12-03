#include "Graph.h"
#include <iostream>
using namespace std;

Graph::Graph(int V)
{
	vertices = new int[V];
	edges = new int[V * (V - 1) / 2];
	adjList = new int*[V];
	for (int i = 0; i < V; i++)
	{
		adjList[i] = new int[V];
		for (int j = 0; j < V; j++)
		{
			adjList[i][j] = 0;
		}
	}
}

void Graph::addEdge(int u, int v)
{
	adjList[u][v] = 1;
	adjList[v][u] = 1; // For undirected graph
}