#include "kahns_algorithm.h"
#include <string>
using namespace std;

bool runKahn(const Graph& g, TopoResult& result, StepLog& log)
{
    int n = g.getVertexCount(); // number of tasks
    int m = g.getEdgeCount(); // total edges

    result.reset(n);

    int* indegree = new int[n > 0 ? n : 1];
    for (int i = 0; i < n; i++)
    {
        indegree[i] = 0;
    }

    // Step 1: Validate directed edges and calculate indegree for every node
    for (int i = 0; i < m; i++)
    {
        Edge e = g.getEdge(i);
        if (!e.directed)
        {
            result.hasCycle = true;
            log.add(Step::CYCLE_FOUND, -1, -1, 0,
                "Impossible! Topological sort requires a directed graph.");
            delete[] indegree;
            return false;
        }
        if (e.to >= 0 && e.to < n)
        {
            indegree[e.to] = indegree[e.to] + 1;
        }
    }
    for (int i = 0; i < n; i++)
    {
        log.add(Step::INDEGREE, i, -1, indegree[i],
            "Indegree of " + to_string(i) + " = " + to_string(indegree[i]));
    }

    // Queue using simple array - no queue library
    int* q = new int[n > 0 ? n : 1];
    int front = 0;
    int rear = 0;

    // Step 2: Put all nodes with indegree 0 in queue
    for (int i = 0; i < n; i++)
    {
        if (indegree[i] == 0)
        {
            q[rear] = i;
            rear = rear + 1;
            log.add(Step::ENQUEUE, i, -1, 0, "Queue <- " + to_string(i));
        }
    }

    int* answer = result.order;
    int count = 0; // how many nodes we placed in answer

    // Step 3: Process queue in O(V + E) using Graph's adjacency lists
    while (front < rear)
    {
        int u = q[front];
        front = front + 1;

        answer[count] = u;
        count = count + 1;
        log.add(Step::DEQUEUE, u, -1, 0, "Place " + to_string(u) + " in order");

        int outCount = g.getOutCount(u);
        for (int idx = 0; idx < outCount; idx++)
        {
            int edgeIdx = g.getOutEdgeIndex(u, idx);
            Edge e = g.getEdge(edgeIdx);
            if (e.directed && e.from == u)
            {
                int v = e.to;
                indegree[v] = indegree[v] - 1; // one prerequisite done
                log.add(Step::INDEGREE, v, u, indegree[v],
                    "Indegree of " + to_string(v) + " drops to " + to_string(indegree[v]));

                if (indegree[v] == 0)
                {
                    q[rear] = v;
                    rear = rear + 1;
                    log.add(Step::ENQUEUE, v, -1, 0, "Queue <- " + to_string(v));
                }
            }
        }
    }

    result.count = count;

    // Step 4: Cycle check - if not all vertices were placed, a directed cycle exists
    if (count < n)
    {
        result.hasCycle = true;
        log.add(Step::CYCLE_FOUND, -1, -1, count, "Impossible! Cycle exists.");
    }
    else
    {
        result.hasCycle = false;
        log.add(Step::DONE, -1, -1, count, "Valid order found.");
    }

    delete[] indegree;
    delete[] q;
    return !result.hasCycle;
}
