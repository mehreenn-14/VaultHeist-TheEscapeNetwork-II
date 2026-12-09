#include <iostream>
#include <fstream>
#include <cstdlib>
#include <string>
#include "engine/JsonReader.h"
#include "core/Graph.h"
#include "core/MinHeap.h"
#include "core/GraphAlgorithms.h"
#include "engine/LevelManager.h"
#include "engine/ScoreManager.h"
#include "engine/Validator.h"
#include "levels/Level1_1.h"
#include "levels/Level2_1.h"
using namespace std;

static int gPassed = 0;
static int gFailed = 0;

static void check(bool condition, string testName)
{
    if (condition)
    {
        gPassed++;
        cout << "[PASS] " << testName << endl;
    }
    else
    {
        gFailed++;
        cout << "[FAIL] " << testName << endl;
    }
}

static void printDistArray(string title, const int* arr, int count)
{
    cout << title << ": [";
    for (int i = 0; i < count; i++)
    {
        if (i > 0) cout << ", ";
        if (arr[i] == INF) cout << "INF";
        else cout << arr[i];
    }
    cout << "]" << endl;
}

static void printIntArray(string title, const int* arr, int count)
{
    cout << title << ": [";
    for (int i = 0; i < count; i++)
    {
        if (i > 0) cout << ", ";
        cout << arr[i];
    }
    cout << "]" << endl;
}

static void testMinHeapOrdering()
{
    cout << "--- Test 1: MinHeap Ascending Extraction After Random-Order Pushes ---" << endl;
    srand(42);

    MinHeap heap;
    int itemCount = 25;
    for (int i = 0; i < itemCount; i++)
    {
        int key = rand() % 100;
        heap.push(i, key);
    }

    bool ascending = true;
    int prevKey = -1;
    int popped = 0;
    while (!heap.isEmpty())
    {
        int v = -1;
        int k = -1;
        heap.popMin(v, k);
        if (popped > 0 && k < prevKey)
        {
            ascending = false;
        }
        prevKey = k;
        popped++;
    }

    check(popped == itemCount, "MinHeap pops all 25 pushed entries");
    check(ascending, "MinHeap pops keys in non-decreasing (ascending) order");

    // Verify Rule of Three on MinHeap
    MinHeap original;
    original.push(1, 15);
    original.push(2, 3);
    original.push(3, 9);
    MinHeap copyH(original);
    MinHeap assignH;
    assignH = original;
    int v1 = -1, k1 = -1, v2 = -1, k2 = -1;
    copyH.popMin(v1, k1);
    assignH.popMin(v2, k2);
    check(v1 == 2 && k1 == 3 && v2 == 2 && k2 == 3, "MinHeap copy constructor and operator= deep-copy properly");
}

static void testDijkstraCoreCases()
{
    cout << "--- Test 2: Dijkstra Core Cases (Multiple Paths, Unreachable, Zero-Weight, Negative Rejection) ---" << endl;
    GraphAlgorithms algos;
    Validator validator;

    // 2A: Multiple candidate paths + zero-weight edge + unreachable vertex
    // 0 -> 1 (5), 0 -> 2 (2), 2 -> 1 (0) [zero-weight edge!], 1 -> 3 (3), 0 -> 3 (9), 4 -> 3 (1) [4 is unreachable]
    Graph g(5, 6);
    g.addVertex(0, "S", 0.1f, 0.5f);
    g.addVertex(1, "A", 0.4f, 0.2f);
    g.addVertex(2, "B", 0.4f, 0.8f);
    g.addVertex(3, "T", 0.8f, 0.5f);
    g.addVertex(4, "Iso", 0.5f, 0.1f);

    g.addEdge(0, 1, 5, 0, true);
    g.addEdge(0, 2, 2, 0, true);
    g.addEdge(2, 1, 0, 0, true); // zero-weight edge
    g.addEdge(1, 3, 3, 0, true);
    g.addEdge(0, 3, 9, 0, true);
    g.addEdge(4, 3, 1, 0, true); // 4 cannot be entered

    int* dist = new int[5];
    int* previous = new int[5];
    bool ok = algos.dijkstra(&g, 0, dist, previous);

    check(ok, "Dijkstra succeeds on non-negative graph with zero-weight edge");
    check(dist[0] == 0 && dist[1] == 2 && dist[2] == 2 && dist[3] == 5 && dist[4] == INF,
        "Dijkstra computes [0, 2, 2, 5, INF] via zero-weight edge 2->1 and leaves vertex 4 INF");
    check(validator.validateDijkstraResult(&g, 0, dist, previous),
        "Validator::validateDijkstraResult passes on multi-path/zero-weight/unreachable graph");

    // Reconstruct path from 0 to 3 via previous[] and check route weight == dist[3]
    int* revPath = new int[5];
    int revLen = 0;
    int cur = 3;
    while (cur != -1 && revLen < 5)
    {
        revPath[revLen] = cur;
        revLen++;
        cur = previous[cur];
    }
    int* route = new int[revLen];
    for (int i = 0; i < revLen; i++)
    {
        route[i] = revPath[revLen - 1 - i];
    }
    check(validator.validateRoute(&g, 0, route, revLen, dist[3], 3, dist),
        "Reconstructed route weight equals reported dist[3] (5)");

    delete[] revPath;
    delete[] route;
    delete[] dist;
    delete[] previous;

    // 2B: Negative street cost must be rejected by Dijkstra
    Graph negG(3, 2);
    negG.addVertex(0, "A", 0.1f, 0.5f);
    negG.addVertex(1, "B", 0.5f, 0.5f);
    negG.addVertex(2, "C", 0.9f, 0.5f);
    negG.addEdge(0, 1, 4, 0, true);
    negG.addEdge(1, 2, -2, 0, true);

    int* nDist = new int[3];
    int* nPrev = new int[3];
    bool negOk = algos.dijkstra(&negG, 0, nDist, nPrev);
    check(!negOk, "Dijkstra rejects graph containing a negative edge cost");
    delete[] nDist;
    delete[] nPrev;
}

static void testLevel21FileAndValidation()
{
    cout << "--- Test 3: Load, Validate, Tamper, Negative-Edge JSON, Missing, and Malformed Level 2.1 ---" << endl;
    LevelManager manager;
    Validator validator;

    LevelData* data = manager.loadLevel("levels/level_2_1.json");
    check(data != nullptr, "LevelManager loads levels/level_2_1.json");
    if (data == nullptr)
    {
        return;
    }

    Graph* graph = data->getGraph();
    check(graph != nullptr && graph->getVertexCount() == 8 && graph->getEdgeCount() == 12,
        "Level 2.1 graph has 8 vertices and 12 edges");
    check(data->getLevelKind() == LEVEL_DIJKSTRA && data->getSource() == 0 && data->getTarget() == 6 &&
        data->getMistakePenalty() == 2 && data->getExpectedOptimalCost() == 17,
        "Level 2.1 metadata matches specification");

    string err = "";
    check(validator.validateLevel(data, err), "validateLevel returns true on levels/level_2_1.json");

    // Tampered expectedOptimalCost must be rejected
    LevelData tampered(*data);
    tampered.setExpectedOptimalCost(16);
    check(!validator.validateLevel(&tampered, err), "validateLevel rejects tampered expectedOptimalCost");

    // Tampered expectedDist must be rejected
    LevelData tamperedDist(*data);
    int* badDist = new int[8];
    for (int i = 0; i < 8; i++) badDist[i] = data->getExpectedDist()[i];
    badDist[6] = 18;
    tamperedDist.setExpectedDist(badDist, 8);
    delete[] badDist;
    check(!validator.validateLevel(&tamperedDist, err), "validateLevel rejects tampered expectedDist");

    // Dijkstra JSON with negative edge must be rejected at load
    string negPath = "levels/temp_neg_dijkstra_2_1.json";
    ofstream negOut(negPath.c_str());
    negOut << "{ \"id\": \"2.1\", \"title\": \"Neg\", \"act\": 2, \"kind\": 2, \"objective\": \"Test\", "
           << "\"source\": 0, \"target\": 1, \"mistakePenalty\": 2, "
           << "\"vertices\": [ { \"id\": 0, \"label\": \"A\", \"x\": 0.2, \"y\": 0.5 }, { \"id\": 1, \"label\": \"B\", \"x\": 0.8, \"y\": 0.5 } ], "
           << "\"edges\": [ { \"id\": 0, \"from\": 0, \"to\": 1, \"weight\": -3, \"directed\": true } ], "
           << "\"expectedDist\": [0, -3], \"expectedOptimalCost\": -3, \"expectedOptimalPath\": [0, 1] }" << endl;
    negOut.close();
    LevelManager badMgr;
    check(badMgr.loadLevel(negPath) == nullptr, "LevelManager rejects negative edge in Dijkstra JSON");
    remove(negPath.c_str());

    // Missing file must not crash
    check(badMgr.loadLevel("levels/missing_2_1.json") == nullptr, "Missing Level 2.1 JSON returns nullptr safely");

    // Malformed file must not crash
    string badPath = "levels/temp_malformed_2_1.json";
    ofstream badOut(badPath.c_str());
    badOut << "{ \"id\": \"2.1\", \"kind\": 2, \"vertices\": [ { \"id\": 0 " << endl;
    badOut.close();
    check(badMgr.loadLevel(badPath) == nullptr, "Malformed Level 2.1 JSON returns nullptr safely");
    remove(badPath.c_str());
}

static void completePhase1Manually(Level2_1& game)
{
    // Exact settle order for level_2_1: 0, 2, 1, 3, 4, 5, 6
    game.pickVertex(0);
    game.pickVertex(2);
    game.pickVertex(1);
    game.pickVertex(3);
    game.pickVertex(4);
    game.pickVertex(5);
    game.pickVertex(6);
}

static void testLevel21GameplayAndScoring()
{
    cout << "--- Test 4: Level 2.1 Gameplay, Route Stars, RUN Cap, and Heat Capacity 28 ---" << endl;
    LevelManager manager;
    LevelData* data = manager.loadLevel("levels/level_2_1.json");
    if (data == nullptr)
    {
        check(false, "Could not load levels/level_2_1.json for gameplay test");
        return;
    }

    ScoreManager score;
    Level2_1 game(data, &score);
    Validator validator;

    // 4A: Optimal route (cost 17, 0 mistakes) -> 3 stars
    game.start();
    check(game.getPhase() == PHASE_DIJKSTRA && game.getMaxHeat() == 28 && game.getHeat() == 0,
        "start() sets PHASE_DIJKSTRA and heat capacity 28");

    completePhase1Manually(game);
    check(game.getPhase() == PHASE_ROUTE, "Transitions to PHASE_ROUTE after settling 0, 2, 1, 3, 4, 5, 6");
    check(validator.validateDijkstraResult(data->getGraph(), 0, game.getDistArray(), game.getPreviousArray()),
        "Player-driven Dijkstra distances pass Validator::validateDijkstraResult");

    // Drive optimal route: 0 -> 2 -> 1 -> 3 -> 4 -> 5 -> 6 (2+1+5+2+3+4 = 17)
    check(game.pickVertex(2) == ANSWER_CORRECT, "Route 0 -> 2 accepted");
    check(game.pickVertex(1) == ANSWER_CORRECT, "Route 2 -> 1 accepted");
    check(game.pickVertex(3) == ANSWER_CORRECT, "Route 1 -> 3 accepted");
    check(game.pickVertex(4) == ANSWER_CORRECT, "Route 3 -> 4 accepted");
    check(game.pickVertex(5) == ANSWER_CORRECT, "Route 4 -> 5 accepted");
    check(game.pickVertex(6) == ANSWER_CORRECT, "Route 5 -> 6 accepted and reaches Airfield");
    check(game.getStatus() == STATUS_WON && game.getRouteCost() == 17 && game.getMistakes() == 0 && game.getStars() == 3,
        "Optimal route (cost 17, 0 mistakes) wins with 3 stars");
    check(validator.validateRoute(data->getGraph(), 0, game.getPlayerRoute(), game.getRouteLength(),
        game.getRouteCost(), 6, game.getDistArray()), "Optimal player route passes Validator::validateRoute");

    // 4B: Route of cost 18 with 1 mistake -> 2 stars
    game.start();
    check(game.pickVertex(3) == ANSWER_WRONG && game.getMistakes() == 1 && game.getHeat() == 2,
        "Wrong Dijkstra click adds 1 mistake and +2 heat");
    completePhase1Manually(game);
    // 0 -> 2 (2) -> 1 (1) -> 3 (5) -> 4 (2) -> 6 (8) = cost 18, total heat = 20 < 28
    game.pickVertex(2);
    game.pickVertex(1);
    game.pickVertex(3);
    game.pickVertex(4);
    game.pickVertex(6);
    check(game.getStatus() == STATUS_WON && game.getRouteCost() == 18 && game.getMistakes() == 1 && game.getStars() == 2,
        "Route of cost 18 with 1 mistake wins with 2 stars");

    // 4C: Route of cost 22 (0 mistakes) -> 1 star
    game.start();
    completePhase1Manually(game);
    // 0 -> 1 (4) -> 2 (1) -> 4 (10) -> 5 (3) -> 6 (4) = cost 22, heat 22 < 28
    game.pickVertex(1);
    game.pickVertex(2);
    game.pickVertex(4);
    game.pickVertex(5);
    game.pickVertex(6);
    check(game.getStatus() == STATUS_WON && game.getRouteCost() == 22 && game.getMistakes() == 0 && game.getStars() == 1,
        "Route of cost 22 wins with 1 star");

    // 4D: RUN caps stars at 1 even with optimal route and 0 mistakes
    game.start();
    game.run();
    check(game.getPhase() == PHASE_ROUTE && game.wasHelpUsed(), "RUN completes Phase 1 and sets helpUsed");
    game.pickVertex(2);
    game.pickVertex(1);
    game.pickVertex(3);
    game.pickVertex(4);
    game.pickVertex(5);
    game.pickVertex(6);
    check(game.getStatus() == STATUS_WON && game.getRouteCost() == 17 && game.getStars() == 1,
        "RUN caps stars at 1 even on optimal route with 0 mistakes");

    // 4E: Heat reaching 28 loses with 0 stars
    game.start();
    completePhase1Manually(game);
    // 0 -> 2 (2) -> 4 (10, heat 12) -> 3 (2, heat 14) -> 4 (2, heat 16) -> 3 (2, heat 18) -> 5 (6, heat 24) -> 6 (4, heat 28)
    game.pickVertex(2);
    game.pickVertex(4);
    game.pickVertex(3);
    game.pickVertex(4);
    game.pickVertex(3);
    game.pickVertex(5);
    check(game.getHeat() == 24 && game.getStatus() == STATUS_PLAYING, "Heat 24 keeps STATUS_PLAYING");
    game.pickVertex(6);
    check(game.getHeat() == 28 && game.getStatus() == STATUS_LOST && game.getStars() == 0,
        "Heat 28 loses with STATUS_LOST and 0 stars");
}

static void printExecutionRecord()
{
    cout << endl;
    cout << "========================================================" << endl;
    cout << "  LEVEL 2.1 DIJKSTRA EXECUTION RECORD (SECTION 7.2)     " << endl;
    cout << "========================================================" << endl;

    LevelManager manager;
    LevelData* data = manager.loadLevel("levels/level_2_1.json");
    if (data == nullptr || data->getGraph() == nullptr)
    {
        cout << "Error: could not load levels/level_2_1.json" << endl;
        return;
    }

    Graph* graph = data->getGraph();
    int V = graph->getVertexCount();
    int E = graph->getEdgeCount();

    cout << "--- 1. Initial Graph and Input ---" << endl;
    cout << "Source: " << data->getSource() << " (" << graph->getVertex(data->getSource()).label << ")"
         << " | Target: " << data->getTarget() << " (" << graph->getVertex(data->getTarget()).label << ")" << endl;
    cout << "Vertices: " << V << " | Edges: " << E << endl;
    for (int i = 0; i < E; i++)
    {
        Edge e = graph->getEdge(i);
        cout << "  e" << i << ": " << e.from << " (" << graph->getVertex(e.from).label << ") "
             << (e.directed ? "-> " : "-- ")
             << e.to << " (" << graph->getVertex(e.to).label << ") cost=" << e.weight << endl;
    }

    ScoreManager score;
    Level2_1 game(data, &score);
    game.start();
    while (game.getPhase() == PHASE_DIJKSTRA)
    {
        game.step();
    }

    cout << endl << "--- 2. Dijkstra Table After Every Step ---" << endl;
    cout << "Step      | ";
    for (int v = 0; v < V; v++)
    {
        cout << "v" << v << "        | ";
    }
    cout << endl;

    int rowCount = game.getHistoryCount();
    for (int r = 0; r < rowCount; r++)
    {
        const DijkstraRow& row = game.getHistoryRow(r);
        cout << row.stepLabel;
        for (int sp = (int)row.stepLabel.length(); sp < 10; sp++) cout << " ";
        cout << "| ";
        for (int v = 0; v < V; v++)
        {
            string cell = (row.dist[v] == INF)
                ? "INF"
                : ((row.changed[v] ? "*" : "") + to_string(row.dist[v]) + "(" + (row.previous[v] < 0 ? "-" : to_string(row.previous[v])) + ")");
            cout << cell;
            for (int sp = (int)cell.length(); sp < 10; sp++) cout << " ";
            cout << "| ";
        }
        cout << endl;
    }

    // Drive optimal path
    game.pickVertex(2);
    game.pickVertex(1);
    game.pickVertex(3);
    game.pickVertex(4);
    game.pickVertex(5);
    game.pickVertex(6);

    cout << endl << "--- 3. Final Output ---" << endl;
    printDistArray("Final dist[]", game.getDistArray(), V);
    printIntArray("Final previous[]", game.getPreviousArray(), V);
    printIntArray("Optimal route", game.getPlayerRoute(), game.getRouteLength());
    cout << "Route cost: " << game.getRouteCost() << " | Optimal cost: " << game.getOptimalCost() << endl;

    cout << endl << "--- 4. Independent Verification ---" << endl;
    Validator validator;
    bool distOk = validator.validateDijkstraResult(graph, data->getSource(), game.getDistArray(), game.getPreviousArray());
    bool routeOk = validator.validateRoute(graph, data->getSource(), game.getPlayerRoute(), game.getRouteLength(),
        game.getRouteCost(), data->getTarget(), game.getDistArray());
    string err = "";
    bool lvlOk = validator.validateLevel(data, err);
    cout << "Validation: distances " << (distOk ? "valid" : "INVALID")
         << " / route " << (routeOk ? "valid" : "INVALID") << endl;
    cout << "Full Level Validation: " << (lvlOk ? "PASS" : "FAIL") << endl;

    check(distOk && routeOk && lvlOk, "Execution record independent verification passes");
}

int main()
{
    cout << "========================================" << endl;
    cout << "  VAULT HEIST II - LEVEL 2.1 TEST SUITE " << endl;
    cout << "========================================" << endl << endl;

    testMinHeapOrdering();
    testDijkstraCoreCases();
    testLevel21FileAndValidation();
    testLevel21GameplayAndScoring();
    printExecutionRecord();

    cout << endl << "========================================" << endl;
    cout << "Passed: " << gPassed << " | Failed: " << gFailed << endl;
    cout << "========================================" << endl;

    return (gFailed == 0) ? 0 : 1;
}
