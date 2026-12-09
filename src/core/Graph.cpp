#include "core/Graph.h"
#include <iostream>
using namespace std;

void Graph::initializeEmpty()
{
    vertices = nullptr;
    edges = nullptr;
    adjList = nullptr;
    adjEdge = nullptr;
    matrix = nullptr;
    adjCount = nullptr;
    adjCapacity = nullptr;
    vCount = 0;
    eCount = 0;
    eCapacity = 0;
}

// allocate vertex, edge, adj list, and matrix arrays
void Graph::allocateStorage(int V, int E)
{
    if (V <= 0)
    {
        return;
    }

    vCount = V;
    eCount = 0;
    eCapacity = (E > 0) ? E : 1;

    vertices = new Vertex[vCount];
    edges = new Edge[eCapacity];
    adjList = new int*[vCount];
    adjEdge = new int*[vCount];
    matrix = new int*[vCount];
    adjCount = new int[vCount];
    adjCapacity = new int[vCount];

    for (int i = 0; i < vCount; i++)
    {
        vertices[i] = Vertex(0.0f, 0.0f, i, "");
		adjCount[i] = 0; //initially no neighbours
        adjCapacity[i] = 2;
		adjList[i] = new int[adjCapacity[i]]; //initially allocate space for 2 neighbours
		adjEdge[i] = new int[adjCapacity[i]]; 

        matrix[i] = new int[vCount];
        for (int j = 0; j < vCount; j++)
        {
            matrix[i][j] = 0;
        }
    }
}

void Graph::clearMemory()
{
    if (adjList != nullptr)
    {
        for (int i = 0; i < vCount; i++)
        {
            delete[] adjList[i];
            adjList[i] = nullptr;
        }
        delete[] adjList;
        adjList = nullptr;
    }

    if (adjEdge != nullptr)
    {
        for (int i = 0; i < vCount; i++)
        {
            delete[] adjEdge[i];
            adjEdge[i] = nullptr;
        }
        delete[] adjEdge;
        adjEdge = nullptr;
    }

    if (matrix != nullptr)
    {
        for (int i = 0; i < vCount; i++)
        {
            delete[] matrix[i];
            matrix[i] = nullptr;
        }
        delete[] matrix;
        matrix = nullptr;
    }

    delete[] vertices;
    vertices = nullptr;

    delete[] edges;
    edges = nullptr;

    delete[] adjCount;
    adjCount = nullptr;

    delete[] adjCapacity;
    adjCapacity = nullptr;

    vCount = 0;
    eCount = 0;
    eCapacity = 0;
}

void Graph::copyFrom(const Graph& other)
{
    if (other.vCount <= 0)
    {
        return;
    }

    vCount = other.vCount;
    eCount = other.eCount;
    eCapacity = (other.eCapacity > 0) ? other.eCapacity : 1;

    vertices = new Vertex[vCount];
    for (int i = 0; i < vCount; i++)
    {
        vertices[i] = other.vertices[i];
    }

    edges = new Edge[eCapacity];
    for (int i = 0; i < eCount; i++)
    {
        edges[i] = other.edges[i];
    }

    adjList = new int*[vCount];
    adjEdge = new int*[vCount];
    adjCount = new int[vCount];
    adjCapacity = new int[vCount];
    matrix = new int*[vCount];

    for (int i = 0; i < vCount; i++)
    {
        adjCount[i] = other.adjCount[i];
        adjCapacity[i] = (other.adjCapacity[i] > 0) ? other.adjCapacity[i] : 2;
        adjList[i] = new int[adjCapacity[i]];
        adjEdge[i] = new int[adjCapacity[i]];
        for (int j = 0; j < adjCount[i]; j++)
        {
            adjList[i][j] = other.adjList[i][j];
            adjEdge[i][j] = other.adjEdge[i][j];
        }

        matrix[i] = new int[vCount];
        for (int j = 0; j < vCount; j++)
        {
            matrix[i][j] = other.matrix[i][j];
        }
    }
}

Graph& Graph::operator=(const Graph& other)
{
    if (this == &other)
    {
        return *this;
    }
    clearMemory();
    copyFrom(other);
    return *this;
}

Graph::~Graph()
{
    clearMemory();
}

void Graph::addVertex(int newId, string newLabel, float newX, float newY)
{
    if (newId < 0 || newId >= vCount || vertices == nullptr)
    {
        return;
    }
    vertices[newId] = Vertex(newX, newY, newId, newLabel);
}

// Adds a neighbour to a vertex's adjacency list and stores the corresponding edge index
void Graph::addToAdjList(int v, int neighbour, int edgeIndex)
{
    if (v < 0 || v >= vCount || neighbour < 0 || neighbour >= vCount)
    {
        return;
    }
    
    if (adjCount[v] >= adjCapacity[v])
    {
        int newCap = adjCapacity[v] * 2;
        int* grownList = new int[newCap];
        int* grownEdge = new int[newCap];
        for (int i = 0; i < adjCount[v]; i++)
        {
            grownList[i] = adjList[v][i];
            grownEdge[i] = adjEdge[v][i];
        }
        delete[] adjList[v];
        delete[] adjEdge[v];
        adjList[v] = grownList;
        adjEdge[v] = grownEdge;
        adjCapacity[v] = newCap;
    }

    adjList[v][adjCount[v]] = neighbour;
    adjEdge[v][adjCount[v]] = edgeIndex;
    adjCount[v]++;
}

// store edge in list, matrix, and adj list
void Graph::addEdge(int f, int t, int w, int c, bool d)
{
    if (f < 0 || f >= vCount || t < 0 || t >= vCount)
    {
        return;
    }

    if (eCount >= eCapacity)
    {
        int newCap = (eCapacity > 0) ? eCapacity * 2 : 2;
        Edge* grown = new Edge[newCap];
        for (int i = 0; i < eCount; i++)
        {
            grown[i] = edges[i];
        }
        delete[] edges;
        edges = grown;
        eCapacity = newCap;
    }

    int edgeIdx = eCount;
    
    edges[edgeIdx] = Edge(edgeIdx, w, c, d, f, t);
    eCount++;

    matrix[f][t] = 1;
    addToAdjList(f, t, edgeIdx);//adding neighbour to adjList of vertex f

	if (!d && f != t)//if the edge is undirected and not a self-loop
    {
        matrix[t][f] = 1;
        addToAdjList(t, f, edgeIdx);
    }
}

int Graph::getVertexCount() const
{
    return vCount;
}

int Graph::getEdgeCount() const
{
    return eCount;
}

bool Graph::hasVertex(int v) const
{
    return v >= 0 && v < vCount;
}

Vertex Graph::getVertex(int index) const
{
    if (index < 0 || index >= vCount || vertices == nullptr)
    {
        return Vertex();
    }
    return vertices[index];
}

Edge Graph::getEdge(int index) const
{
    if (index < 0 || index >= eCount || edges == nullptr)
    {
        return Edge();
    }
    return edges[index];
}

int Graph::getDegree(int v) const
{
    if (v < 0 || v >= vCount || adjCount == nullptr)
    {
        return 0;
    }
    return adjCount[v];
}

int Graph::getMaxDegree() const
{
    int best = 0;
    for (int i = 0; i < vCount; i++)
    {
        if (adjCount[i] > best)
        {
            best = adjCount[i];
        }
    }
    return best;
}

int Graph::getNeighbourCount(int v) const
{
    return getDegree(v);
}

int Graph::getNeighbour(int v, int idx) const
{
    if (v < 0 || v >= vCount || adjList == nullptr)
    {
        return -1;
    }
    if (idx < 0 || idx >= adjCount[v])
    {
        return -1;
    }
    return adjList[v][idx];
}

int Graph::getOutCount(int v) const
{
    return getDegree(v);
}

int Graph::getOutNeighbour(int v, int i) const
{
    return getNeighbour(v, i);
}

int Graph::getOutEdgeIndex(int v, int i) const
{
    if (v < 0 || v >= vCount || adjEdge == nullptr)
    {
        return -1;
    }
    if (i < 0 || i >= adjCount[v])
    {
        return -1;
    }
    return adjEdge[v][i];
}

int Graph::getMatrixCell(int r, int c) const
{
    if (r < 0 || r >= vCount || c < 0 || c >= vCount || matrix == nullptr)
    {
        return 0;
    }
    return matrix[r][c];
}
