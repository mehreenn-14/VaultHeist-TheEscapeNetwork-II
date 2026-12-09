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
#include "levels/Level5_2.h"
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

static void printResidualMatrix(string title, int** res, int n)
{
    cout << title << ":" << endl;
    cout << "    ";
    for (int j = 0; j < n; j++)
    {
        cout << j << "  ";
    }
    cout << endl;
    for (int i = 0; i < n; i++)
    {
        cout << "  " << i << " ";
        for (int j = 0; j < n; j++)
        {
            cout << res[i][j] << (res[i][j] < 10 ? "  " : " ");
        }
        cout << endl;
    }
}

static void testSmallNetworkMultiplePaths()
{
    cout << "--- Test 1: Small Network With Multiple Augmenting Paths ---" << endl;
    // 0 -> 1 (4), 0 -> 2 (5), 1 -> 3 (3), 2 -> 3 (6), 1 -> 2 (2)
    // Max flow = 4 + 5 = 9 (0->1->3: 3, 0->2->3: 5, 0->1->2->3: 1)
    Graph g(4, 5);
    g.addVertex(0, "S", 0.1f, 0.5f);
    g.addVertex(1, "A", 0.5f, 0.2f);
    g.addVertex(2, "B", 0.5f, 0.8f);
    g.addVertex(3, "T", 0.9f, 0.5f);
    g.addEdge(0, 1, 1, 4, true);
    g.addEdge(0, 2, 1, 5, true);
    g.addEdge(1, 3, 1, 3, true);
    g.addEdge(2, 3, 1, 6, true);
    g.addEdge(1, 2, 1, 2, true);

    GraphAlgorithms algos;
    Validator validator;
    FlowResult res;
    int maxF = algos.edmondsKarp(&g, 0, 3, res);

    check(maxF == 9 && res.getMaxFlow() == 9, "Small network max flow equals 9");
    check(validator.cutValue(&g, res.cutSet) == 9, "Small network min-cut capacity equals max flow (9)");
    check(validator.checkMaxFlow(&g, 0, 3, res), "Small network passes capacity, conservation, and min-cut checks");
}

static void testLevelNetworkReverseEdgeAndTamper()
{
    cout << "--- Test 2: Level 5.2 Network (Reverse Street Needed) & Tamper Checks ---" << endl;
    LevelManager manager;
    GraphAlgorithms algos;
    Validator validator;

    LevelData* data = manager.loadLevel("levels/level_5_2.json");
    check(data != nullptr, "LevelManager loads levels/level_5_2.json");
    if (data == nullptr || data->getGraph() == nullptr)
    {
        return;
    }

    Graph* g = data->getGraph();
    int V = g->getVertexCount();
    FlowResult res(V);
    int maxF = algos.edmondsKarp(g, data->getSource(), data->getSink(), res);

    check(maxF == 15, "Edmonds-Karp computes max flow = 15 on Level 5.2 network");
    check(validator.cutValue(g, res.cutSet) == 15, "Min-cut value equals max flow (15)");
    check(res.isInCut(0) && res.isInCut(1) && res.isInCut(2) && res.isInCut(3) &&
        !res.isInCut(4) && !res.isInCut(5),
        "Min-cut source side is {0, 1, 2, 3}");
    check(res.getFlow(2, 1) == 5 && res.getFlow(3, 1) == 1 && res.getFlow(2, 4) == 4,
        "Fourth augmentation reverses 1 unit on 2->1 so final flow(2,1) = 5, flow(3,1) = 1, flow(2,4) = 4");
    check(validator.checkMaxFlow(g, 0, 5, res), "Level 5.2 FlowResult passes checkMaxFlow");

    // Tamper 1: flow exceeds street capacity
    FlowResult badCap(res);
    badCap.flow[0][5] = 6; // capacity is 5
    badCap.maxFlow = 16;
    check(!validator.checkMaxFlow(g, 0, 5, badCap), "checkMaxFlow rejects flow exceeding street capacity");

    // Tamper 2: breaks flow conservation at intermediate district 2
    FlowResult badCons(res);
    badCons.flow[0][2] = 8; // inflow 8 != outflow 9 at vertex 2
    check(!validator.checkMaxFlow(g, 0, 5, badCons), "checkMaxFlow rejects broken flow conservation");

    // Tamper 3: negative flow on a street
    FlowResult badNeg(res);
    badNeg.flow[2][1] = -1;
    check(!validator.checkMaxFlow(g, 0, 5, badNeg), "checkMaxFlow rejects negative street flow");

    // Tamper 4: non-minimal cutSet (cut capacity != maxFlow)
    FlowResult badCut(res);
    badCut.cutSet[1] = false; // {0, 2, 3} -> cut is 0->5(5) + 2->1(6) + 2->4(4) + 3->1(10) = 25 != 15
    check(!validator.checkMaxFlow(g, 0, 5, badCut), "checkMaxFlow rejects cutSet whose capacity != maxFlow");
}

static void testLevel52FileValidation()
{
    cout << "--- Test 3: Level 5.2 JSON Validation, Tampering, Missing & Malformed ---" << endl;
    LevelManager manager;
    Validator validator;

    LevelData* data = manager.loadLevel("levels/level_5_2.json");
    check(data != nullptr, "LevelManager loads levels/level_5_2.json cleanly");
    if (data == nullptr)
    {
        return;
    }

    string err = "";
    check(validator.validateLevel(data, err), "validateLevel returns true on levels/level_5_2.json");

    // Tampered expectedMaxFlow
    LevelData badFlow(*data);
    badFlow.setExpectedMaxFlow(14);
    check(!validator.validateLevel(&badFlow, err), "validateLevel rejects tampered expectedMaxFlow");

    // Tampered expectedCutValue
    LevelData badCutVal(*data);
    badCutVal.setExpectedCutValue(16);
    check(!validator.validateLevel(&badCutVal, err), "validateLevel rejects tampered expectedCutValue");

    // Tampered expectedCutSet
    LevelData badCutSet(*data);
    int wrongSide[2] = { 0, 2 };
    badCutSet.setExpectedCutSet(wrongSide, 2);
    check(!validator.validateLevel(&badCutSet, err), "validateLevel rejects tampered expectedCutSet");

    // Missing file
    LevelManager badMgr;
    check(badMgr.loadLevel("levels/missing_5_2.json") == nullptr, "Missing Level 5.2 JSON returns nullptr safely");

    // Malformed file
    string badPath = "levels/temp_malformed_5_2.json";
    ofstream badOut(badPath.c_str());
    badOut << "{ \"id\": \"5.2\", \"kind\": 5, \"edges\": [ { \"from\": 0 " << endl;
    badOut.close();
    check(badMgr.loadLevel(badPath) == nullptr, "Malformed Level 5.2 JSON returns nullptr safely");
    remove(badPath.c_str());
}

static void testLevel52GameplayAndScoring()
{
    cout << "--- Test 4: Level 5.2 Gameplay, Reverse Edge, Edmonds-Karp Message, Stars & Loss ---" << endl;
    LevelManager manager;
    LevelData* data = manager.loadLevel("levels/level_5_2.json");
    if (data == nullptr)
    {
        check(false, "Could not load level_5_2.json for gameplay tests");
        return;
    }

    // 4A: Perfect manual play (4 shortest augmentations including reverse 1->2 + min cut) -> 3 stars
    ScoreManager sm;
    Level5_2 game(data, &sm);
    game.start();

    // Aug 1: 0 -> 5 (+5)
    game.clickDistrict(0);
    game.clickDistrict(5);
    check(game.pushFlow() == ANSWER_CORRECT && game.getFlowValue() == 5,
        "Augmentation 1 (0->5) pushes 5 units");

    // Aug 2: 0 -> 2 -> 1 -> 5 (+6)
    game.clickDistrict(0);
    game.clickDistrict(2);
    game.clickDistrict(1);
    game.clickDistrict(5);
    check(game.pushFlow() == ANSWER_CORRECT && game.getFlowValue() == 11,
        "Augmentation 2 (0->2->1->5) pushes 6 units (total 11)");
    check(game.getResidual(1, 2) == 6 && game.getResidual(2, 1) == 0,
        "Reverse residual Harbour->Market is now 6 and forward Market->Harbour is 0");

    // Aug 3: 0 -> 2 -> 4 -> 5 (+3)
    game.clickDistrict(0);
    game.clickDistrict(2);
    game.clickDistrict(4);
    game.clickDistrict(5);
    check(game.pushFlow() == ANSWER_CORRECT && game.getFlowValue() == 14,
        "Augmentation 3 (0->2->4->5) pushes 3 units (total 14)");

    // Aug 4: 0 -> 3 -> 1 -> 2 -> 4 -> 5 (+1, uses reverse street 1->2!)
    game.clickDistrict(0);
    game.clickDistrict(3);
    game.clickDistrict(1);
    check(game.clickDistrict(2) == ANSWER_CORRECT,
        "Clicking Market from Harbour succeeds via reverse residual edge 1->2");
    game.clickDistrict(4);
    game.clickDistrict(5);
    check(game.pushFlow() == ANSWER_CORRECT && game.getFlowValue() == 15 && game.getStage() == STAGE_CUT,
        "Augmentation 4 (0->3->1->2->4->5) pushes 1 unit (total 15) and enters STAGE_CUT");

    // Cut stage: select {0, 1, 2, 3} (0 is already in side)
    game.toggleSide(1);
    game.toggleSide(2);
    game.toggleSide(3);
    check(game.submitCut() == ANSWER_CORRECT && game.getStatus() == STATUS_WON,
        "Submitting minimum cut {0, 1, 2, 3} wins Level 5.2");
    check(game.getMistakes() == 0 && game.getStars() == 3,
        "Perfect play in Level 5.2 awards 3 stars");

    // 4B: Choosing a longer valid path is rejected with the exact Edmonds-Karp message
    game.start();
    // Shortest path right now is 0->5 (1 street), try valid longer path 0->2->4->5 (3 streets)
    game.clickDistrict(0);
    game.clickDistrict(2);
    game.clickDistrict(4);
    game.clickDistrict(5);
    int longRes = game.pushFlow();
    check(longRes == ANSWER_WRONG &&
        game.getLastMessage() == "Edmonds-Karp always uses a path with the fewest streets",
        "Longer valid path rejected with exact Edmonds-Karp message");
    check(game.getMistakes() == 1 && game.getPathLength() == 0,
        "Longer path records 1 mistake and clears the path");

    // Finish cleanly with STEP (free) + min cut -> 1 mistake gives 2 stars
    while (game.getStage() == STAGE_PATH)
    {
        game.step();
    }
    game.toggleSide(1);
    game.toggleSide(2);
    game.toggleSide(3);
    check(game.submitCut() == ANSWER_CORRECT && game.getStatus() == STATUS_WON && game.getStars() == 2,
        "Winning after 1 wrong path (using free STEP) awards 2 stars");

    // 4C: Wrong edge click gives mistake with "No capacity left from X to Y"
    game.start();
    game.clickDistrict(0);
    int badClick = game.clickDistrict(4); // no edge 0->4
    check(badClick == ANSWER_WRONG &&
        game.getLastMessage() == "No capacity left from Vault District to Old Town" &&
        game.getMistakes() == 1,
        "Invalid district click records mistake and prints exact No capacity left message");

    // 4D: RUN caps stars at 1 even with 0 mistakes
    game.start();
    game.run();
    check(game.getStage() == STAGE_CUT && game.getFlowValue() == 15 && game.wasHelpUsed(),
        "RUN reaches STAGE_CUT with flow 15 and marks help used");
    game.toggleSide(1);
    game.toggleSide(2);
    game.toggleSide(3);
    check(game.submitCut() == ANSWER_CORRECT && game.getStatus() == STATUS_WON && game.getStars() == 1,
        "Using RUN caps Level 5.2 at 1 star");

    // 4E: 5 mistakes lose with 0 stars
    game.start();
    for (int m = 0; m < 5; m++)
    {
        game.clickDistrict(2); // wrong start vertex (must be 0)
    }
    check(game.getStatus() == STATUS_LOST && game.getMistakes() == 5 && game.getStars() == 0,
        "Five mistakes exhaust maxHeat 5 and lose Level 5.2 with 0 stars");
}

static void printExecutionRecord52()
{
    cout << "=========================================================" << endl;
    cout << "LEVEL 5.2 EXECUTION RECORD (Manual Section 7.2)" << endl;
    cout << "=========================================================" << endl;

    LevelManager manager;
    Validator validator;
    GraphAlgorithms algos;
    LevelData* data = manager.loadLevel("levels/level_5_2.json");
    if (data == nullptr || data->getGraph() == nullptr)
    {
        cout << "Error: could not load levels/level_5_2.json" << endl;
        return;
    }

    Graph* g = data->getGraph();
    int n = g->getVertexCount();
    int E = g->getEdgeCount();
    int src = data->getSource();
    int snk = data->getSink();

    cout << "Initial Network (6 districts, 8 directed streets, source = " << src << ", sink = " << snk << "):" << endl;
    for (int v = 0; v < n; v++)
    {
        cout << "  District " << v << ": " << g->getVertex(v).label << endl;
    }
    for (int e = 0; e < E; e++)
    {
        Edge ed = g->getEdge(e);
        cout << "  Street e" << e << ": " << ed.from << " (" << g->getVertex(ed.from).label << ") -> "
             << ed.to << " (" << g->getVertex(ed.to).label << "), capacity = " << ed.capacity << endl;
    }

    // Trace each Edmonds-Karp BFS augmentation step-by-step and print the residual matrix
    int** residual = new int*[n];
    for (int i = 0; i < n; i++)
    {
        residual[i] = new int[n];
        for (int j = 0; j < n; j++)
        {
            residual[i][j] = 0;
        }
    }
    for (int e = 0; e < E; e++)
    {
        Edge ed = g->getEdge(e);
        residual[ed.from][ed.to] = residual[ed.from][ed.to] + ed.capacity;
    }

    printResidualMatrix("Initial Residual Matrix", residual, n);

    int* parent = new int[n];
    bool* visited = new bool[n];
    int* queue = new int[n];
    int stepNum = 0;
    int totalFlow = 0;

    while (true)
    {
        for (int i = 0; i < n; i++)
        {
            visited[i] = false;
            parent[i] = -1;
        }
        int front = 0;
        int rear = 0;
        queue[rear] = src;
        rear++;
        visited[src] = true;

        while (front < rear)
        {
            int current = queue[front];
            front++;
            for (int v = 0; v < n; v++)
            {
                if (!visited[v] && residual[current][v] > 0)
                {
                    visited[v] = true;
                    parent[v] = current;
                    queue[rear] = v;
                    rear++;
                }
            }
        }

        if (!visited[snk])
        {
            break;
        }

        stepNum++;
        int* rev = new int[n];
        int len = 0;
        for (int v = snk; v != -1; v = parent[v])
        {
            rev[len] = v;
            len++;
        }

        int bottleneck = INF;
        for (int v = snk; v != src; v = parent[v])
        {
            bottleneck = minOf(bottleneck, residual[parent[v]][v]);
        }

        cout << "Augmentation " << stepNum << ": path ";
        for (int i = len - 1; i >= 0; i--)
        {
            cout << rev[i] << " (" << g->getVertex(rev[i]).label << ")";
            if (i > 0)
            {
                cout << " -> ";
            }
        }
        cout << " | bottleneck = " << bottleneck << endl;

        for (int v = snk; v != src; v = parent[v])
        {
            residual[parent[v]][v] = residual[parent[v]][v] - bottleneck;
            residual[v][parent[v]] = residual[v][parent[v]] + bottleneck;
        }
        totalFlow = totalFlow + bottleneck;
        delete[] rev;

        printResidualMatrix("Residual Matrix After Augmentation " + to_string(stepNum) +
            " (Total Flow = " + to_string(totalFlow) + ")", residual, n);
    }

    FlowResult res(n);
    int maxF = algos.edmondsKarp(g, src, snk, res);
    int cutCap = validator.cutValue(g, res.cutSet);

    cout << "Final Street Flows:" << endl;
    for (int e = 0; e < E; e++)
    {
        Edge ed = g->getEdge(e);
        cout << "  " << ed.from << " -> " << ed.to << ": "
             << res.getFlow(ed.from, ed.to) << "/" << ed.capacity << endl;
    }

    cout << "Maximum flow = " << maxF << endl;
    cout << "Minimum cut source side: {";
    bool first = true;
    for (int v = 0; v < n; v++)
    {
        if (res.isInCut(v))
        {
            if (!first) cout << ", ";
            cout << v;
            first = false;
        }
    }
    cout << "} | Minimum cut capacity = " << cutCap << endl;

    bool checkOk = validator.checkMaxFlow(g, src, snk, res);
    bool fullOk = validator.validateLevel(data);
    cout << "Verification (Capacity / Conservation / Max-Flow = Min-Cut): "
         << (checkOk ? "PASS" : "FAIL") << endl;
    cout << "Full Level 5.2 Validation: " << (fullOk ? "PASS" : "FAIL") << endl;

    for (int i = 0; i < n; i++)
    {
        delete[] residual[i];
    }
    delete[] residual;
    delete[] parent;
    delete[] visited;
    delete[] queue;
}

int main()
{
    cout << "=== Vault Heist Level 5.2 Test Suite ===" << endl;
    testSmallNetworkMultiplePaths();
    testLevelNetworkReverseEdgeAndTamper();
    testLevel52FileValidation();
    testLevel52GameplayAndScoring();
    printExecutionRecord52();

    cout << "=== Summary: " << gPassed << " passed, " << gFailed << " failed ===" << endl;
    return (gFailed == 0) ? 0 : 1;
}
