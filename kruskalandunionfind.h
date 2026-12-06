#pragma once
#include "Graph.h"
#include "StepLog.h"
#include "Results.h"

class UnionFind
{
public:
    UnionFind(int n);
    ~UnionFind();
    UnionFind(const UnionFind&) = delete;
    UnionFind& operator=(const UnionFind&) = delete;

    int find(int x);                 
    bool unionSets(int a, int b);    // true = ACCEPT (merged), false = REJECT (same set)

private:
    int* parent;
    int* rank;
    int size;
};

// Merge sort: O(E log E)
void mergeSortEdges(Edge* edges, int m);
bool runKruskal(const Graph& g, MSTResult& result, StepLog& log);
