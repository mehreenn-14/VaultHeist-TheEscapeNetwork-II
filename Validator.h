#pragma once

#include <string>
#include "Graph.h"
#include "LevelManager.h"
using namespace std;

class Validator
{
private:
    bool containsValue(const int* arr, int count, int value) const;
    bool hasDuplicates(const int* arr, int count) const;
    bool setsEqual(const int* setA, int countA, const int* setB, int countB) const;
    bool arraysEqual(const int* arrA, int countA, const int* arrB, int countB) const;
    int matrixEntryFromAdjList(Graph* graph, int row, int col) const;
    string formatDistrictList(Graph* graph, const int* ids, int count) const;
    void markReachableSkippingEdge(Graph* graph, int start, int skipU, int skipV, bool* reachable) const;

public:
    Validator()
    {
    }

    bool representationsAgree(Graph* graph) const;
    int degreeOf(Graph* graph, int v) const;

    // Recomputes neighbours from adjacency list. Caller must delete[] the returned array.
    int* neighboursOf(Graph* graph, int v, int& outCount) const;

    bool checkAnswer(const Question& question, Graph* graph,
        int answerNumber, const int* answerSet, int answerSetCount, int answerOption) const;

    bool matchesExpected(const Question& question, Graph* graph) const;
    bool validateTraversal(Graph* graph, int start, const int* order, int orderCount, const int* parent) const;
    bool validateComponents(Graph* graph, const int* componentId) const;
    bool isEdgeOnCycle(Graph* graph, int edgeIndex) const;
    bool validateLevel(LevelData* levelData) const;
    bool validateLevel(LevelData* levelData, string& errorReason) const;

    string getReferenceAnswer(const Question& question, Graph* graph) const;
    string getExplanation(const Question& question, Graph* graph) const;
};
