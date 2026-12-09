#pragma once
using namespace std;

struct HeapItem
{
    int weight;
    int edgeId;
    int vertex;
};

class MinHeap
{
private:
    int* heapKey;
    int* heapVertex;
    int* heapEdgeId;
    int count;
    int capacity;

    void initializeEmpty();
    void clearMemory();
    void copyFrom(const MinHeap& other);
    void grow();
    void swapEntries(int a, int b);
    bool isLess(int a, int b) const;
    void heapify(int n, int i);

public:
    MinHeap()
    {
        initializeEmpty();
    }

    MinHeap(const MinHeap& other)
    {
        initializeEmpty();
        copyFrom(other);
    }

    MinHeap& operator=(const MinHeap& other);
    ~MinHeap();

    void push(int newVertex, int newKey);
    void push(int newVertex, int newKey, int newEdgeId);
    void push(const HeapItem& item);
    bool popMin(int& outVertex, int& outKey);
    bool popMin(int& outVertex, int& outKey, int& outEdgeId);
    bool pop(HeapItem& out);
    bool isEmpty() const;
};
