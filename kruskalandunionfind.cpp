#include "kruskalandunionfind.h"
#include <string>
using namespace std;

// ---------------- UNION-FIND ----------------

UnionFind::UnionFind(int n)
{
    size = (n > 0) ? n : 0;
    int allocSize = (size > 0) ? size : 1;
    parent = new int[allocSize];
    rank = new int[allocSize];
    for (int i = 0; i < size; i++)
    {
        parent[i] = i;      // every node starts as its own set
        rank[i] = 1;        // leaf/singleton height convention = 1
    }
}

UnionFind::~UnionFind()
{
    delete[] parent;
    delete[] rank;
}

// FIND (with bounds check and path compression)
int UnionFind::find(int x)
{
    if (x < 0 || x >= size)
    {
        return -1;
    }
    if (parent[x] != x)
    {
        parent[x] = find(parent[x]);
    }
    return parent[x];
}

// UNION BY RANK - true = ACCEPT (merged), false = REJECT (same set or invalid)
bool UnionFind::unionSets(int a, int b)
{
    int roota = find(a);
    int rootb = find(b);
    if (roota == -1 || rootb == -1 || roota == rootb)
    {
        return false;
    }

    if (rank[roota] < rank[rootb])
    {
        parent[roota] = rootb;
    }
    else if (rank[roota] > rank[rootb])
    {
        parent[rootb] = roota;
    }
    else
    {
        parent[rootb] = roota;
        rank[roota]++;
    }
    return true;
}

// ---------------- SORT ----------------
// Merge sort: O(E log E), stable so equal weights preserve edge order.

// Merges the two sorted halves edges[lo..mid-1] and edges[mid..hi-1]
static void mergeHalves(Edge* edges, Edge* temp, int lo, int mid, int hi)
{
    int i = lo;
    int j = mid;
    int k = lo;
    while (i < mid && j < hi)
    {
        // '<=' takes from the LEFT half on ties -> stable
        if (edges[i].weight <= edges[j].weight)
        {
            temp[k] = edges[i];
            i = i + 1;
        }
        else
        {
            temp[k] = edges[j];
            j = j + 1;
        }
        k = k + 1;
    }
    while (i < mid) { temp[k] = edges[i]; i = i + 1; k = k + 1; }
    while (j < hi) { temp[k] = edges[j]; j = j + 1; k = k + 1; }
    for (int x = lo; x < hi; x++)
    {
        edges[x] = temp[x];
    }
}

static void mergeSortRange(Edge* edges, Edge* temp, int lo, int hi)
{
    if (hi - lo < 2) return;          // 0 or 1 element: already sorted
    int mid = lo + (hi - lo) / 2;
    mergeSortRange(edges, temp, lo, mid);
    mergeSortRange(edges, temp, mid, hi);
    mergeHalves(edges, temp, lo, mid, hi);
}

void mergeSortEdges(Edge* edges, int m)
{
    if (edges == nullptr || m < 2) return;
    Edge* temp = new Edge[m];
    mergeSortRange(edges, temp, 0, m);
    delete[] temp;
}

// ---------------- KRUSKAL ----------------

bool runKruskal(const Graph& g, MSTResult& result, StepLog& log)
{
    int m = g.getEdgeCount(); // total edges
    int n = g.getVertexCount(); // total nodes

    // Work on a COPY so the level's graph keeps its original edge order
    Edge* edges = new Edge[m > 0 ? m : 1];
    for (int i = 0; i < m; i++)
    {
        edges[i] = g.getEdge(i);
    }

    mergeSortEdges(edges, m);

    UnionFind uf(n);
    result.reset(m);

    int totalCost = 0;
    int count = 0; // how many edges accepted

    for (int i = 0; i < m; i++)
    {
        int u = edges[i].from;
        int v = edges[i].to;
        int w = edges[i].weight;

        if (uf.unionSets(u, v))
        {
            log.add(Step::ACCEPT_EDGE, edges[i].id, -1, w,
                to_string(u) + " - " + to_string(v) + " weight " + to_string(w) + " ACCEPT");
            result.edgeIds[result.edgeCount] = edges[i].id;
            result.edgeCount = result.edgeCount + 1;
            totalCost = totalCost + w;
            count = count + 1;
            if (n > 0 && count == n - 1)
            {
                break; // we have n-1 edges, done
            }
        }
        else
        {
            log.add(Step::REJECT_EDGE, edges[i].id, -1, w,
                to_string(u) + " - " + to_string(v) + " weight " + to_string(w) + " REJECT");
        }
    }

    result.totalWeight = totalCost;
    result.isSpanningTree = (n > 0 && count == n - 1);
    log.add(Step::DONE, -1, -1, totalCost, "Total Cost = " + to_string(totalCost));

    delete[] edges;
    return result.isSpanningTree;
}
