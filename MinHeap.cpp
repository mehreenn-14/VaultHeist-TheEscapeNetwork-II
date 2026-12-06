#include "MinHeap.h"
using namespace std;

void MinHeap::initializeEmpty()
{
    heapKey = nullptr;
    heapVertex = nullptr;
    count = 0;
    capacity = 0;
}

void MinHeap::clearMemory()
{
    delete[] heapKey;
    heapKey = nullptr;

    delete[] heapVertex;
    heapVertex = nullptr;

    count = 0;
    capacity = 0;
}

void MinHeap::copyFrom(const MinHeap& other)
{
    if (other.capacity <= 0 || other.heapKey == nullptr || other.heapVertex == nullptr)
    {
        return;
    }

    capacity = other.capacity;
    count = other.count;
    heapKey = new int[capacity];
    heapVertex = new int[capacity];

    for (int i = 0; i < count; i++)
    {
        heapKey[i] = other.heapKey[i];
        heapVertex[i] = other.heapVertex[i];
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

// double array size when heap is full
void MinHeap::grow()
{
    int newCap = (capacity > 0) ? capacity * 2 : 4;
    int* newKeys = new int[newCap];
    int* newVerts = new int[newCap];

    for (int i = 0; i < count; i++)
    {
        newKeys[i] = heapKey[i];
        newVerts[i] = heapVertex[i];
    }

    delete[] heapKey;
    delete[] heapVertex;

    heapKey = newKeys;
    heapVertex = newVerts;
    capacity = newCap;
}

void MinHeap::swapEntries(int a, int b)
{
    // Swap keys and vertices together using a temporary variable (no std::swap)
    int tempKey = heapKey[a];
    heapKey[a] = heapKey[b];
    heapKey[b] = tempKey;

    int tempVert = heapVertex[a];
    heapVertex[a] = heapVertex[b];
    heapVertex[b] = tempVert;
}

// Min-heap version of heapify from Heap_Sort slides 29-30 (0-indexed: left = 2*i+1, right = 2*i+2)
// push node down to fix min-heap order
void MinHeap::heapify(int n, int i)
{
    // Slide 29: assume current node i holds the smallest key
    int smallest = i;
    int l = 2 * i + 1;
    int r = 2 * i + 2;

    // Slide 29 (min-heap comparison flipped): check left child
    if (l < n && heapKey[l] < heapKey[smallest])
    {
        smallest = l;
    }

    // Slide 29 (min-heap comparison flipped): check right child
    if (r < n && heapKey[r] < heapKey[smallest])
    {
        smallest = r;
    }

    // Slide 29: if a child is smaller, swap both arrays and continue sifting down
    if (smallest != i)
    {
        swapEntries(i, smallest);
        heapify(n, smallest);
    }
}

// Insert idea from Heap_Sort slides ("Inserting elements in Heap"): append and sift up
// add at end and bubble up
void MinHeap::push(int newVertex, int newKey)
{
    if (count >= capacity)
    {
        grow();
    }

    // Place the new item at the end of the heap
    int i = count;
    heapVertex[i] = newVertex;
    heapKey[i] = newKey;
    count++;

    // Bubble up while the parent at (i - 1) / 2 has a larger key
    while (i > 0)
    {
        int parent = (i - 1) / 2;
        if (heapKey[parent] > heapKey[i])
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

// Extract-min from Heap_Sort slides 29-30: take root, move last to root, reduce n, heapify(0)
// remove smallest root and fix heap
bool MinHeap::popMin(int& outVertex, int& outKey)
{
    if (count <= 0)
    {
        return false;
    }

    // Take the root (minimum key)
    outVertex = heapVertex[0];
    outKey = heapKey[0];

    // Move the last element to the root and shrink heap size
    count--;
    if (count > 0)
    {
        heapVertex[0] = heapVertex[count];
        heapKey[0] = heapKey[count];
        // Restore min-heap property from the root
        heapify(count, 0);
    }

    return true;
}

bool MinHeap::isEmpty() const
{
    return count == 0;
}
