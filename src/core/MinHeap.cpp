#include "core/MinHeap.h"
using namespace std;

void MinHeap::initializeEmpty()
{
    heapKey = nullptr;
    heapVertex = nullptr;
    heapEdgeId = nullptr;
    count = 0;
    capacity = 0;
}

void MinHeap::clearMemory()
{
    delete[] heapKey;
    heapKey = nullptr;

    delete[] heapVertex;
    heapVertex = nullptr;

    delete[] heapEdgeId;
    heapEdgeId = nullptr;

    count = 0;
    capacity = 0;
}

void MinHeap::copyFrom(const MinHeap& other)
{
    if (other.capacity <= 0 || other.heapKey == nullptr || other.heapVertex == nullptr || other.heapEdgeId == nullptr)
    {
        return;
    }

    capacity = other.capacity;
    count = other.count;
    heapKey = new int[capacity];
    heapVertex = new int[capacity];
    heapEdgeId = new int[capacity];

    for (int i = 0; i < count; i++)
    {
        heapKey[i] = other.heapKey[i];
        heapVertex[i] = other.heapVertex[i];
        heapEdgeId[i] = other.heapEdgeId[i];
    }
}

MinHeap& MinHeap::operator=(const MinHeap& other)
{
    if (this == &other)
    {
        return *this;
    }
    clearMemory();
    copyFrom(other);
    return *this;
}

MinHeap::~MinHeap()
{
    clearMemory();
}

void MinHeap::grow()
{
    int newCap = (capacity > 0) ? capacity * 2 : 4;
    int* newKeys = new int[newCap];
    int* newVerts = new int[newCap];
    int* newEdges = new int[newCap];

    for (int i = 0; i < count; i++)
    {
        newKeys[i] = heapKey[i];
        newVerts[i] = heapVertex[i];
        newEdges[i] = heapEdgeId[i];
    }

    delete[] heapKey;
    delete[] heapVertex;
    delete[] heapEdgeId;

    heapKey = newKeys;
    heapVertex = newVerts;
    heapEdgeId = newEdges;
    capacity = newCap;
}

void MinHeap::swapEntries(int a, int b)
{
    int tempKey = heapKey[a];
    heapKey[a] = heapKey[b];
    heapKey[b] = tempKey;

    int tempVert = heapVertex[a];
    heapVertex[a] = heapVertex[b];
    heapVertex[b] = tempVert;

    int tempEdge = heapEdgeId[a];
    heapEdgeId[a] = heapEdgeId[b];
    heapEdgeId[b] = tempEdge;
}

bool MinHeap::isLess(int a, int b) const
{
    if (heapKey[a] != heapKey[b])
    {
        return heapKey[a] < heapKey[b];
    }
    return heapEdgeId[a] < heapEdgeId[b];
}

void MinHeap::heapify(int n, int i)
{
    int smallest = i;
    int l = 2 * i + 1;
    int r = 2 * i + 2;

    if (l < n && isLess(l, smallest))
    {
        smallest = l;
    }

    if (r < n && isLess(r, smallest))
    {
        smallest = r;
    }

    if (smallest != i)
    {
        swapEntries(i, smallest);
        heapify(n, smallest);
    }
}

void MinHeap::push(int newVertex, int newKey)
{
    push(newVertex, newKey, -1);
}

void MinHeap::push(int newVertex, int newKey, int newEdgeId)
{
    if (count >= capacity)
    {
        grow();
    }

    int i = count;
    heapVertex[i] = newVertex;
    heapKey[i] = newKey;
    heapEdgeId[i] = newEdgeId;
    count++;

    while (i > 0)
    {
        int parent = (i - 1) / 2;
        if (isLess(i, parent))
        {
            swapEntries(parent, i);
            i = parent;
        }
        else
        {
            break;
        }
    }
}

void MinHeap::push(const HeapItem& item)
{
    push(item.vertex, item.weight, item.edgeId);
}

bool MinHeap::popMin(int& outVertex, int& outKey)
{
    int unusedEdgeId = -1;
    return popMin(outVertex, outKey, unusedEdgeId);
}

bool MinHeap::popMin(int& outVertex, int& outKey, int& outEdgeId)
{
    if (count <= 0)
    {
        return false;
    }

    outVertex = heapVertex[0];
    outKey = heapKey[0];
    outEdgeId = heapEdgeId[0];

    count--;
    if (count > 0)
    {
        heapVertex[0] = heapVertex[count];
        heapKey[0] = heapKey[count];
        heapEdgeId[0] = heapEdgeId[count];
        heapify(count, 0);
    }

    return true;
}

bool MinHeap::pop(HeapItem& out)
{
    return popMin(out.vertex, out.weight, out.edgeId);
}

bool MinHeap::isEmpty() const
{
    return count == 0;
}
