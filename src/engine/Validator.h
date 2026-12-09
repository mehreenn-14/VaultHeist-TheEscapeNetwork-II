#pragma once

#include <string>
#include "core/Graph.h"
#include "core/GraphAlgorithms.h"
#include "engine/LevelManager.h"
#include "core/Results.h"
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
    void markDirectedReachable(Graph* graph, int start, bool* reachable) const;
    bool findMinOutEdgeWeight(Graph* graph, int u, int v, int& outWeight) const;
    bool dfsDirectedCycleHelper(Graph* graph, int u, int* state) const;

public:
    Validator(){}

    bool representationsAgree(Graph* graph) const;
    int degreeOf(Graph* graph, int v) const;

    // Recomputes neighbours from adjacency list
    int* neighboursOf(Graph* graph, int v, int& outCount) const;

    bool checkAnswer(const Question& question, Graph* graph,int answerNumber, const int* answerSet, int answerSetCount, int answerOption) const;

    bool matchesExpected(const Question& question, Graph* graph) const;
    bool validateTraversal(Graph* graph, int start, const int* order, int orderCount, const int* parent) const;
    bool validateComponents(Graph* graph, const int* componentId) const;
    bool isEdgeOnCycle(Graph* graph, int edgeIndex) const;

    bool validateDijkstraResult(Graph* graph, int source, const int* dist, const int* previous) const;
    bool validateRoute(Graph* graph, int source, const int* route, int routeLength, int routeCost,int target = -1, const int* dist = nullptr) const;
    bool validateBellmanFordResult(Graph* graph, int source, const int* dist, bool negativeCycleFlag) const;
    bool hasNoDeadEnds(Graph* graph, int source, int target) const;

    bool validateSpanningTree(Graph* graph, const int* edgeIds, int edgeCount, int claimedWeight, string& reason) const;
    bool validateMST(Graph* graph, const MSTResult& res, string& reason) const;
    bool validateMSTAgreement(const MSTResult& a, const MSTResult& b) const;
    bool validateTopologicalOrder(Graph* graph, const int* order, int orderCount, string& reason) const;
    bool hasDirectedCycleDFS(Graph* graph) const;
    bool validateBipartiteColoring(Graph* graph, const int* color, string& reason) const;
    int bruteForceBipartite(Graph* graph) const;

    // Cut-points and max-flow validation
    int countComponents(Graph* graph) const;
    int countWithoutVertex(Graph* graph, int v) const;
    int countWithoutEdge(Graph* graph, int e) const;
    bool checkCutPoints(Graph* graph, CutResult& result) const;
    int cutValue(Graph* graph, const bool side[]) const;
    bool checkMaxFlow(Graph* graph, int source, int sink, FlowResult& result) const;

    bool validateLevel(LevelData* levelData) const;
    bool validateLevel(LevelData* levelData, string& errorReason) const;

    string getReferenceAnswer(const Question& question, Graph* graph) const;
    string getExplanation(const Question& question, Graph* graph) const;
};
