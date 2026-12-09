#pragma once

#include <string>
using namespace std;

struct Vertex
{
    float x;
    float y;
    int id;
    string label;

    Vertex()
    {
        x = 0.0f;
        y = 0.0f;
        id = -1;
        label = "";
    }

    Vertex(float newX, float newY, int newId, string newLabel)
    {
        x = newX;
        y = newY;
        id = newId;
        label = newLabel;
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

    Edge()
    {
        id = -1;
        weight = 0;
        capacity = 0;
        directed = false;
        from = -1;
        to = -1;
    }

    Edge(int newId, int newWeight, int newCapacity, bool newDirected, int newFrom, int newTo)
    {
        id = newId;
        weight = newWeight;
        capacity = newCapacity;
        directed = newDirected;
        from = newFrom;
        to = newTo;
    }
};

class Graph
{
private:
    Vertex* vertices;
    Edge* edges;
	int** adjList; //Stores the neighbours of each vertex
    int** adjEdge; //Stores the index of the edge connecting to each neighbour
    int** matrix;
	int* adjCount;//no of neighbours for each vertex
    int* adjCapacity;
    int vCount, eCount, eCapacity;

    void initializeEmpty();
    void allocateStorage(int V, int E);
    void clearMemory();
    void copyFrom(const Graph& other);

public:
    Graph()
    {
        initializeEmpty();
    }

    Graph(int V, int E)
    {
        initializeEmpty();
        allocateStorage(V, E);
    }

    Graph(const Graph& other)
    {
        initializeEmpty();
        copyFrom(other);
    }

    Graph& operator=(const Graph& other);
    ~Graph();

    void addVertex(int newId, string newLabel, float newX, float newY);
    void addEdge(int f, int t, int w, int c, bool d);
    void addToAdjList(int v, int neighbour, int edgeIndex = -1);

    int getVertexCount() const;
    int getEdgeCount() const;
    bool hasVertex(int v) const;
    Vertex getVertex(int index) const;
    Edge getEdge(int index) const;
    int getDegree(int v) const;
    int getMaxDegree() const;
    int getNeighbourCount(int v) const;
    int getNeighbour(int v, int idx) const;
    int getOutCount(int v) const;
    int getOutNeighbour(int v, int i) const;
    int getOutEdgeIndex(int v, int i) const;
    int getMatrixCell(int r, int c) const;
};
