#include "prim.h"
#include "MinHeap.h"
#include <string>
using namespace std;

static void pushCrossingEdges(const Graph& g, int u, const bool* visited, MinHeap& heap)
{
    int outCount = g.getOutCount(u);
    for (int i = 0; i < outCount; i++)
    {
        int neighbor = g.getOutNeighbour(u, i);
        if (!visited[neighbor])
        {
            int edgeIdx = g.getOutEdgeIndex(u, i);
            HeapItem item;
            item.weight = g.getEdge(edgeIdx).weight;
            item.edgeId = edgeIdx;
            item.vertex = neighbor;
            heap.push(item);
        }
    }
}

bool runPrim(const Graph& g, int startVertex, MSTResult& result, StepLog& log)
{
    int m = g.getEdgeCount(); // total edges
    int n = g.getVertexCount(); // total nodes

    result.reset(m);
    if (startVertex < 0 || startVertex >= n)
    {
        return false;
    }

    bool* visited = new bool[n];
    for (int i = 0; i < n; i++)
    {
        visited[i] = false;
    }

    visited[startVertex] = true; // start vertex - this is our tree
    log.add(Step::ADD_VERTEX, startVertex, -1, 0, "Start from node " + to_string(startVertex));
    int totalCost = 0;
    int count = 0; // how many edges accepted

    MinHeap heap;
    pushCrossingEdges(g, startVertex, visited, heap);

    while (count < n - 1)
    {
        HeapItem best;
        bool found = false;
        while (heap.pop(best))
        {
            if (!visited[best.vertex])
            {
                found = true;
                break;
            }
        }
        if (!found)
        {
            break;
        }

        int minIndex = best.edgeId;
        Edge chosenEdge = g.getEdge(minIndex);
        int u = chosenEdge.from;
        int v = chosenEdge.to;
        int w = chosenEdge.weight;

        log.add(Step::ACCEPT_EDGE, chosenEdge.id, -1, w,
            to_string(u) + " - " + to_string(v) + " weight " + to_string(w) + " ACCEPT");
        result.edgeIds[result.edgeCount] = chosenEdge.id;
        result.edgeCount = result.edgeCount + 1;
        totalCost = totalCost + w;
        count = count + 1;

        int newVertex = best.vertex;
        visited[newVertex] = true;
        log.add(Step::ADD_VERTEX, newVertex, minIndex, 0,
            "Node " + to_string(newVertex) + " joins the tree");

        pushCrossingEdges(g, newVertex, visited, heap);
    }

    result.totalWeight = totalCost;
    result.isSpanningTree = (count == n - 1);
    if (result.isSpanningTree)
    {
        log.add(Step::DONE, -1, -1, totalCost, "Total Cost = " + to_string(totalCost));
    }
    else
    {
        log.add(Step::DONE, -1, -1, totalCost,
            "No crossing edge left - graph is disconnected, tree is incomplete (Total Cost = " + to_string(totalCost) + ")");
    }

    delete[] visited;
    return result.isSpanningTree;
}
