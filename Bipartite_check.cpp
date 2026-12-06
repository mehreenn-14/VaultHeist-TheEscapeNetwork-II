#include "Bipartite_check.h"
#include <string>
using namespace std;

bool runBipartiteCheck(const Graph& g, BipartiteResult& result, StepLog& log)
{
    int n = g.getVertexCount(); // number of people
    int m = g.getEdgeCount(); // total edges

    result.reset(n);

    // Build an UNDIRECTED neighbour table once in O(V + E).
    // Conflicts are mutual, so every edge must be visible from BOTH ends,
    // regardless of its 'directed' flag.
    int* offset = new int[n + 1];
    for (int i = 0; i <= n; i++) offset[i] = 0;
    for (int i = 0; i < m; i++)
    {
        Edge e = g.getEdge(i);
        if (e.from >= 0 && e.from < n && e.to >= 0 && e.to < n)
        {
            offset[e.from + 1]++;
            offset[e.to + 1]++;
        }
    }
    for (int i = 0; i < n; i++) offset[i + 1] = offset[i + 1] + offset[i];

    int* fill = new int[n > 0 ? n : 1];
    for (int i = 0; i < n; i++) fill[i] = offset[i];

    int* nbr = new int[2 * m > 0 ? 2 * m : 1];      // the other end of the edge
    int* nbrEdge = new int[2 * m > 0 ? 2 * m : 1];  // which edge index it came from
    for (int i = 0; i < m; i++)
    {
        Edge e = g.getEdge(i);
        if (e.from >= 0 && e.from < n && e.to >= 0 && e.to < n)
        {
            nbr[fill[e.from]] = e.to;
            nbrEdge[fill[e.from]] = i;
            fill[e.from]++;

            nbr[fill[e.to]] = e.from;
            nbrEdge[fill[e.to]] = i;
            fill[e.to]++;
        }
    }

    // color: -1 = not coloured, 0 = Team Red, 1 = Team Blue
    int* color = result.color;

    // Queue using simple array - no queue library
    int* q = new int[n > 0 ? n : 1];
    int front = 0;
    int rear = 0;

    bool isBipartite = true;

    // Loop over all nodes to handle disconnected components
    for (int start = 0; start < n; start++)
    {
        if (!isBipartite)
        {
            break; // conflict already found
        }
        if (color[start] != -1)
        {
            continue; // already coloured, skip
        }

        // Start BFS from this node
        color[start] = 0; // Red
        log.add(Step::COLOR_VERTEX, start, -1, 0,
            "Start BFS: node " + to_string(start) + " = Red (0)");
        front = 0;
        rear = 0;
        q[rear] = start;
        rear = rear + 1;

        while (front < rear && isBipartite)
        {
            int u = q[front];
            front = front + 1;

            for (int k = offset[u]; k < offset[u + 1]; k++)
            {
                int v = nbr[k];
                int edgeIdx = nbrEdge[k];

                if (color[v] == -1)
                {
                    color[v] = (color[u] == 0) ? 1 : 0;
                    log.add(Step::COLOR_VERTEX, v, u, color[v],
                        "Node " + to_string(v) + " = " + (color[v] == 0 ? "Red (0)" : "Blue (1)")
                        + " (opposite of " + to_string(u) + ")");
                    q[rear] = v;
                    rear = rear + 1;
                }
                else if (color[v] == color[u])
                {
                    // Same colour on both ends -> conflict
                    Edge conflictEdge = g.getEdge(edgeIdx);
                    log.add(Step::CONFLICT, conflictEdge.id, -1, color[u],
                        "Conflict! Edge " + to_string(u) + " - " + to_string(v)
                        + " has same colour " + to_string(color[u]));
                    result.conflictEdgeId = conflictEdge.id;
                    isBipartite = false;
                    break;
                }
            }
        }
    }

    result.isBipartite = isBipartite;
    if (isBipartite)
    {
        log.add(Step::DONE, -1, -1, 0, "Bipartite = YES");
    }
    else
    {
        log.add(Step::DONE, -1, -1, 0, "Bipartite = NO, assignment impossible");
    }

    delete[] q;
    delete[] offset;
    delete[] fill;
    delete[] nbr;
    delete[] nbrEdge;
    return isBipartite;
}
