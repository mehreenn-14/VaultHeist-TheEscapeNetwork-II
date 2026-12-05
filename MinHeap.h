#pragma once

using namespace std;

class MinHeap
{
private:
    int* heapKey;
    int* heapVertex;
    int count;
    int capacity;

    void initEmpty();
    void clearMemory();
    void copyFrom(const MinHeap& other);
    void grow();
    void swapEntries(int a, int b);
    void heapify(int n, int i);

public:
    MinHeap()
    {
        initEmpty();
    }

    MinHeap(const MinHeap& other)
    {
        initEmpty();
        copyFrom(other);
    }

    MinHeap& operator=(const MinHeap& other);
    ~MinHeap();

    void push(int newVertex, int newKey);
    bool popMin(int& outVertex, int& outKey);
    bool isEmpty() const;
};
