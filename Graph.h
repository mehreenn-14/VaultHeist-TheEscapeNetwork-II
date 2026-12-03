#pragma once
struct Vertex
{
	float x;
	float y;
	int id;
	int label;

	Vertex(float x, float y, int id, int label)
	{
		this->x = x;
		this->y = y;
		this->id = id;
		this->label = label;
	}
};

struct Edge
{
	int id;
	int weight;
	int capacity;
	bool directed;
	int from;
	int to;

	Edge(int id, int weight, int capacity, bool directed, int from, int to)
	{
		this->id = id;
		this->weight = weight;
		this->capacity = capacity;
		this->directed = directed;
		this->from = from;
		this->to = to;
	}		
};


class Graph
{
	int* vertices;
	int* edges;
	int** adjList;

public:
	Graph(int V);
	void addEdge(int u, int v);
	void printGraph();
};