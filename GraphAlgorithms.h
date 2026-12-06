#pragma once

#include "Graph.h"
#include "Results.h"
#include "StepLog.h"
using namespace std;

const int INF = 1000000000;

int minOf(int a, int b);

class GraphAlgorithms
{
private:
    void dfsMarkComponent(Graph* graph, int current, bool* visited, int* componentId, int compId) const;
    bool dfsHasCycle(Graph* graph, int current, bool* visited, int parentVertex) const;

public:
    GraphAlgorithms()
    {
    }

    // BFS from start in O(V + E)
    void bfs(Graph* graph, int start, int*& order, int& orderCount, int*& parent) const;

    // Recursive DFS helper in O(V + E) 
    void dfs(Graph* graph, int current, bool* visited, int* order, int& orderCount, int* parent, int parentVertex) const;

    // O(V + E)
    void startDfs(Graph* graph, int start, int*& order, int& orderCount, int*& parent) const;

    // O(V + E)
    int findConnectedComponents(Graph* graph, int*& componentId) const;

    // Undirected cycle detection in O(V + E)
    bool hasCycle(Graph* graph) const;

    // Dijkstra shortest paths in O((V + E) log V) using MinHeap
    bool dijkstra(Graph* graph, int source, int* dist, int* previous) const;

    // Bellman-Ford shortest paths in O(V * E) 
    bool bellmanFord(Graph* graph, int source, int* dist, int* previous) const;

    void findCutPoints(Graph* graph, CutResult& result) const;
    void visitLowLink(Graph* graph, int u, int parentVertex, CutResult& result) const;

    // (each BFS costs O(V * V)).
    int edmondsKarp(Graph* graph, int source, int sink, FlowResult& result) const;
};

class UnionFind
{
public:
    UnionFind(int n);
    ~UnionFind();
    UnionFind(const UnionFind&) = delete;
    UnionFind& operator=(const UnionFind&) = delete;

    int find(int x);
    bool unionSets(int a, int b);

private:
    int* parent;
    int* rank;
    int size;
};

void mergeSortEdges(Edge* edges, int m);
bool runKruskal(const Graph& g, MSTResult& result, StepLog& log);
bool runPrim(const Graph& g, int startVertex, MSTResult& result, StepLog& log);
bool runKahn(const Graph& g, TopoResult& result, StepLog& log);
bool runBipartiteCheck(const Graph& g, BipartiteResult& result, StepLog& log);
