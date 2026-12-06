#pragma once

const int STATUS_PLAYING = 0;
const int STATUS_WON = 1;
const int STATUS_LOST = 2;

const int ANSWER_WRONG = 0;
const int ANSWER_CORRECT = 1;

struct MSTResult
{
    int* edgeIds;          // ids of the chosen edges
    int edgeCount;
    int totalWeight;
    bool isSpanningTree;   // true: V-1 edges. false: graph disconnected

    MSTResult() : edgeIds(nullptr), edgeCount(0), totalWeight(0), isSpanningTree(false) {}
    ~MSTResult() { delete[] edgeIds; }
    MSTResult(const MSTResult&) = delete;
    MSTResult& operator=(const MSTResult&) = delete;

    void reset(int maxEdges)
    {
        delete[] edgeIds;
        edgeIds = new int[maxEdges > 0 ? maxEdges : 1];
        edgeCount = 0;
        totalWeight = 0;
        isSpanningTree = false;
    }
};

// Result of Kahn's topological sort
struct TopoResult
{
    int* order;       // vertices in topological order (first 'count' entries)
    int count;        // how many vertices were placed
    bool hasCycle;    // true when count < V  (no valid order exists)

    TopoResult() : order(nullptr), count(0), hasCycle(false) {}
    ~TopoResult() { delete[] order; }
    TopoResult(const TopoResult&) = delete;
    TopoResult& operator=(const TopoResult&) = delete;

    void reset(int n)
    {
        delete[] order;
        order = new int[n > 0 ? n : 1];
        count = 0;
        hasCycle = false;
    }
};

// Result of the bipartite (two-colouring) check
struct BipartiteResult
{
    int* color;          // -1 = not coloured, 0 = Team Red, 1 = Team Blue
    int vertexCount;
    bool isBipartite;
    int conflictEdgeId;  // edge whose two ends got the same colour (-1 if none)

    BipartiteResult() : color(nullptr), vertexCount(0), isBipartite(true), conflictEdgeId(-1) {}
    ~BipartiteResult() { delete[] color; }
    BipartiteResult(const BipartiteResult&) = delete;
    BipartiteResult& operator=(const BipartiteResult&) = delete;

    void reset(int n)
    {
        delete[] color;
        color = new int[n > 0 ? n : 1];
        for (int i = 0; i < n; i++) color[i] = -1;
        vertexCount = n;
        isBipartite = true;
        conflictEdgeId = -1;
    }
};

const int EVENT_DISCOVER = 0;
const int EVENT_FINISH = 1;

class CutResult
{
private:
    void initializeEmpty();
    void clear();
    void copyFrom(const CutResult& other);

public:
    int vertexCount;
    int edgeCount;
    int* disc;
    int* low;
    int* parent;
    bool* isBridge;
    bool* isCutVertex;
    int* eventKind;
    int* eventVertex;
    int eventCount;
    int timer;

    CutResult()
    {
        initializeEmpty();
    }

    CutResult(int newVertices, int newEdges)
    {
        initializeEmpty();
        allocate(newVertices, newEdges);
    }

    CutResult(const CutResult& other)
    {
        initializeEmpty();
        copyFrom(other);
    }

    CutResult& operator=(const CutResult& other);
    ~CutResult();

    void allocate(int newVertices, int newEdges);
    void addEvent(int kind, int v);

    int getVertexCount() const;
    int getEdgeCount() const;
    int getDisc(int v) const;
    int getLow(int v) const;
    int getParent(int v) const;
    bool getIsBridge(int e) const;
    bool getIsCutVertex(int v) const;
    int getEventKind(int index) const;
    int getEventVertex(int index) const;
    int getEventCount() const;
    int getTimer() const;
};

class FlowResult
{
private:
    void initializeEmpty();
    void clear();
    void copyFrom(const FlowResult& other);

public:
    int vertexCount;
    int** flow;
    bool* cutSet;
    int maxFlow;

    FlowResult()
    {
        initializeEmpty();
    }

    FlowResult(int newVertices)
    {
        initializeEmpty();
        allocate(newVertices);
    }

    FlowResult(const FlowResult& other)
    {
        initializeEmpty();
        copyFrom(other);
    }

    FlowResult& operator=(const FlowResult& other);
    ~FlowResult();

    void allocate(int newVertices);

    int getVertexCount() const;
    int getFlow(int u, int v) const;
    bool isInCut(int v) const;
    int getMaxFlow() const;
};
