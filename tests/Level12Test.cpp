#include <iostream>
#include <fstream>
#include <string>
#include "engine/JsonReader.h"
#include "core/Graph.h"
#include "core/GraphAlgorithms.h"
#include "engine/LevelManager.h"
#include "engine/ScoreManager.h"
#include "engine/Validator.h"
#include "levels/Level1_1.h"
#include "levels/Level1_2.h"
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

static void printIntArray(string title, const int* arr, int count)
{
    cout << title << ": [";
    for (int i = 0; i < count; i++)
    {
        if (i > 0)
        {
            cout << ", ";
        }
        cout << arr[i];
    }
    cout << "]" << endl;
}

static void printQueueState(string label, const Level1_2& game)
{
    cout << label << " Queue (front -> rear): [";
    int count = game.getQueueCount();
    for (int i = 0; i < count; i++)
    {
        if (i > 0)
        {
            cout << ", ";
        }
        cout << game.getQueueItem(i);
    }
    cout << "]" << endl;
}

static void printStackState(string label, const Level1_2& game)
{
    cout << label << " Stack (bottom -> top): [";
    int count = game.getStackCount();
    for (int i = 0; i < count; i++)
    {
        if (i > 0)
        {
            cout << ", ";
        }
        cout << game.getStackItem(i);
    }
    cout << "]" << endl;
}

static void testBfsAndDfsSmallGraphs()
{
    cout << "--- Test 1: BFS and DFS on Connected, Disconnected, and Single-Vertex Graphs ---" << endl;
    GraphAlgorithms algos;
    Validator validator;

    // 1A: Connected graph (5 vertices, 5 edges)
    Graph conn(5, 5);
    conn.addVertex(0, "A", 0.1f, 0.5f);
    conn.addVertex(1, "B", 0.3f, 0.2f);
    conn.addVertex(2, "C", 0.3f, 0.8f);
    conn.addVertex(3, "D", 0.6f, 0.5f);
    conn.addVertex(4, "E", 0.9f, 0.5f);
    conn.addEdge(0, 1, 1, 0, false);
    conn.addEdge(0, 2, 1, 0, false);
    conn.addEdge(1, 3, 1, 0, false);
    conn.addEdge(2, 3, 1, 0, false);
    conn.addEdge(3, 4, 1, 0, false);

    int* bfsOrder = nullptr;
    int bfsCount = 0;
    int* bfsParent = nullptr;
    algos.bfs(&conn, 0, bfsOrder, bfsCount, bfsParent);
    check(bfsCount == 5, "Connected graph BFS visits all 5 vertices");
    check(validator.validateTraversal(&conn, 0, bfsOrder, bfsCount, bfsParent), "Connected graph BFS passes invariant validation");
    delete[] bfsOrder;
    delete[] bfsParent;

    int* dfsOrder = nullptr;
    int dfsCount = 0;
    int* dfsParent = nullptr;
    algos.startDfs(&conn, 0, dfsOrder, dfsCount, dfsParent);
    check(dfsCount == 5, "Connected graph DFS visits all 5 vertices");
    check(validator.validateTraversal(&conn, 0, dfsOrder, dfsCount, dfsParent), "Connected graph DFS passes invariant validation");
    delete[] dfsOrder;
    delete[] dfsParent;

    // 1B: Disconnected graph (5 vertices: {0,1,2} and {3,4})
    Graph disc(5, 3);
    for (int i = 0; i < 5; i++)
    {
        disc.addVertex(i, "V" + to_string(i), 0.1f * (float)i, 0.5f);
    }
    disc.addEdge(0, 1, 1, 0, false);
    disc.addEdge(1, 2, 1, 0, false);
    disc.addEdge(3, 4, 1, 0, false);

    algos.bfs(&disc, 0, bfsOrder, bfsCount, bfsParent);
    check(bfsCount == 3 && bfsParent[3] == -1 && bfsParent[4] == -1, "Disconnected graph BFS reaches only start component (3 vertices)");
    check(validator.validateTraversal(&disc, 0, bfsOrder, bfsCount, bfsParent), "Disconnected graph BFS passes invariant validation");
    delete[] bfsOrder;
    delete[] bfsParent;

    algos.startDfs(&disc, 0, dfsOrder, dfsCount, dfsParent);
    check(dfsCount == 3 && dfsParent[3] == -1 && dfsParent[4] == -1, "Disconnected graph DFS reaches only start component (3 vertices)");
    check(validator.validateTraversal(&disc, 0, dfsOrder, dfsCount, dfsParent), "Disconnected graph DFS passes invariant validation");
    delete[] dfsOrder;
    delete[] dfsParent;

    // 1C: Single-vertex graph
    Graph single(1, 0);
    single.addVertex(0, "Solo", 0.5f, 0.5f);

    algos.bfs(&single, 0, bfsOrder, bfsCount, bfsParent);
    check(bfsCount == 1 && bfsOrder[0] == 0 && bfsParent[0] == -1, "Single-vertex BFS returns [0] with parent [-1]");
    check(validator.validateTraversal(&single, 0, bfsOrder, bfsCount, bfsParent), "Single-vertex BFS passes invariant validation");
    delete[] bfsOrder;
    delete[] bfsParent;

    algos.startDfs(&single, 0, dfsOrder, dfsCount, dfsParent);
    check(dfsCount == 1 && dfsOrder[0] == 0 && dfsParent[0] == -1, "Single-vertex DFS returns [0] with parent [-1]");
    check(validator.validateTraversal(&single, 0, dfsOrder, dfsCount, dfsParent), "Single-vertex DFS passes invariant validation");
    delete[] dfsOrder;
    delete[] dfsParent;
}

static void testComponentsAndCycles()
{
    cout << "--- Test 2: Connected Components and Undirected Cycle Detection ---" << endl;
    GraphAlgorithms algos;
    Validator validator;

    // 2A: Multiple components (3 components: {0,1}, {2,3,4}, {5})
    Graph multi(6, 3);
    for (int i = 0; i < 6; i++) multi.addVertex(i, "N" + to_string(i), 0.1f * (float)i, 0.5f);
    multi.addEdge(0, 1, 1, 0, false);
    multi.addEdge(2, 3, 1, 0, false);
    multi.addEdge(3, 4, 1, 0, false);

    int* compId = nullptr;
    int compCount = algos.findConnectedComponents(&multi, compId);
    check(compCount == 3, "Multiple-component graph reports 3 components");
    check(validator.validateComponents(&multi, compId), "validateComponents passes on 3-component graph");
    check(!algos.hasCycle(&multi), "Acyclic forest reports hasCycle == false");
    delete[] compId;

    // 2B: Tree (no cycle)
    Graph tree(4, 3);
    for (int i = 0; i < 4; i++) tree.addVertex(i, "T" + to_string(i), 0.2f * (float)i, 0.5f);
    tree.addEdge(0, 1, 1, 0, false);
    tree.addEdge(0, 2, 1, 0, false);
    tree.addEdge(2, 3, 1, 0, false);

    compCount = algos.findConnectedComponents(&tree, compId);
    check(compCount == 1 && validator.validateComponents(&tree, compId), "Tree has 1 component and passes validateComponents");
    check(!algos.hasCycle(&tree), "Tree gives hasCycle == false");
    check(!validator.isEdgeOnCycle(&tree, 0) && !validator.isEdgeOnCycle(&tree, 2), "Every tree edge is a bridge (isEdgeOnCycle == false)");
    delete[] compId;

    // 2C: Triangle + bridge (0-1-2-0 triangle, plus bridge 2-3)
    Graph tri(4, 4);
    for (int i = 0; i < 4; i++) tri.addVertex(i, "C" + to_string(i), 0.2f * (float)i, 0.5f);
    tri.addEdge(0, 1, 1, 0, false); // e0: cycle
    tri.addEdge(1, 2, 1, 0, false); // e1: cycle
    tri.addEdge(2, 0, 1, 0, false); // e2: cycle
    tri.addEdge(2, 3, 1, 0, false); // e3: bridge

    compCount = algos.findConnectedComponents(&tri, compId);
    check(compCount == 1 && validator.validateComponents(&tri, compId), "Triangle+bridge has 1 component");
    check(algos.hasCycle(&tri), "Triangle gives hasCycle == true");
    check(validator.isEdgeOnCycle(&tri, 0) && validator.isEdgeOnCycle(&tri, 1) && validator.isEdgeOnCycle(&tri, 2),
        "Triangle edges e0, e1, e2 report isEdgeOnCycle == true");
    check(!validator.isEdgeOnCycle(&tri, 3), "Bridge edge e3 reports isEdgeOnCycle == false");
    delete[] compId;
}

static void testLevel12FileAndValidation()
{
    cout << "--- Test 3: Load, Validate, Tamper, Missing, and Malformed Level 1.2 JSON ---" << endl;
    LevelManager manager;
    Validator validator;

    LevelData* data = manager.loadLevel("levels/level_1_2.json");
    check(data != nullptr, "LevelManager loads levels/level_1_2.json");
    if (data == nullptr)
    {
        return;
    }

    Graph* graph = data->getGraph();
    check(graph != nullptr && graph->getVertexCount() == 9 && graph->getEdgeCount() == 7,
        "Level 1.2 graph has 9 vertices and 7 edges");
    check(data->getLevelKind() == LEVEL_TRAVERSAL && data->getMaxHeat() == 4 && data->getStartVertex() == 0 && !data->getShowWeights(),
        "Level 1.2 metadata matches specification");

    string err = "";
    check(validator.validateLevel(data, err), "validateLevel returns true on levels/level_1_2.json");

    // Verify e4 (Market-Old Town) is a bridge and e0..e3 are cycle edges
    check(validator.isEdgeOnCycle(graph, 0) && validator.isEdgeOnCycle(graph, 3), "Level 1.2 cycle edges e0 and e3 are on cycle");
    check(!validator.isEdgeOnCycle(graph, 4) && !validator.isEdgeOnCycle(graph, 5), "Level 1.2 bridges e4 and e5 are not on cycle");

    // Tampered expected value must be rejected
    LevelData tampered(*data);
    int* badBfs = new int[5];
    badBfs[0] = 0; badBfs[1] = 2; badBfs[2] = 1; badBfs[3] = 3; badBfs[4] = 4;
    tampered.setExpectedBfs(badBfs, 5, tampered.getExpectedBfsParent(), tampered.getExpectedBfsParentCount());
    delete[] badBfs;
    check(!validator.validateLevel(&tampered, err), "validateLevel rejects tampered expectedBfsOrder");

    // Missing file must not crash
    LevelManager badMgr;
    check(badMgr.loadLevel("levels/missing_1_2.json") == nullptr, "Missing level file returns nullptr safely");

    // Malformed file must not crash
    string badPath = "levels/temp_malformed_1_2.json";
    ofstream badOut(badPath.c_str());
    badOut << "{ \"id\": \"1.2\", \"vertices\": [ { \"id\": 0 " << endl;
    badOut.close();
    check(badMgr.loadLevel(badPath) == nullptr, "Malformed level file returns nullptr safely");
    remove(badPath.c_str());
}

static void completeComponentsAndCycle(Level1_2& game)
{
    // Component 0: {0, 1, 2, 3, 4}
    game.pickVertex(0);
    game.pickVertex(1);
    game.pickVertex(2);
    game.pickVertex(3);
    game.pickVertex(4);
    game.submitComponent();

    // Component 1: {5, 6, 7}
    game.pickVertex(5);
    game.pickVertex(6);
    game.pickVertex(7);
    game.submitComponent();

    // Component 2: {8}
    game.pickVertex(8);
    game.submitComponent();

    // Cycle: answer YES, pick edge e2 (1-3)
    game.answerCycleQuestion(true);
    game.pickEdge(2);
}

static void testLevel12GameplayAndScoring()
{
    cout << "--- Test 4: Level1_2 Gameplay, Scoring, STEP, RUN, and Heat Budget ---" << endl;
    LevelManager manager;
    LevelData* data = manager.loadLevel("levels/level_1_2.json");
    if (data == nullptr)
    {
        check(false, "Could not load levels/level_1_2.json for gameplay test");
        return;
    }

    ScoreManager score;
    Level1_2 game(data, &score);

    // 4A: Perfect manual run -> 3 stars, and verify player BFS/DFS against Validator & GraphAlgorithms
    game.start();
    check(game.getPhase() == PHASE_BFS && game.getStatus() == STATUS_PLAYING && game.getHeat() == 0,
        "start() begins at PHASE_BFS with heat 0");

    // BFS moves: 1, 2, 3, 4
    check(game.pickVertex(1) == ANSWER_CORRECT, "BFS pick 1 accepted");
    check(game.pickVertex(2) == ANSWER_CORRECT, "BFS pick 2 accepted");
    check(game.pickVertex(3) == ANSWER_CORRECT, "BFS pick 3 accepted");
    check(game.pickVertex(4) == ANSWER_CORRECT, "BFS pick 4 accepted and finishes BFS");
    check(game.getPhase() == PHASE_DFS && game.isBfsCompleted(), "Transitions to PHASE_DFS after BFS finishes");

    // DFS moves: 1, 3, 2, 4
    check(game.pickVertex(1) == ANSWER_CORRECT, "DFS pick 1 accepted");
    check(game.pickVertex(3) == ANSWER_CORRECT, "DFS pick 3 accepted");
    check(game.pickVertex(2) == ANSWER_CORRECT, "DFS pick 2 accepted");
    check(game.pickVertex(4) == ANSWER_CORRECT, "DFS pick 4 accepted and finishes DFS");
    check(game.getPhase() == PHASE_COMPONENTS && game.isDfsCompleted(), "Transitions to PHASE_COMPONENTS after DFS finishes");

    // Validate player-produced BFS and DFS orders & parents independently
    Validator validator;
    GraphAlgorithms algos;
    Graph* graph = data->getGraph();
    check(validator.validateTraversal(graph, 0, game.getCompletedBfsOrder(), game.getCompletedBfsOrderCount(), game.getCompletedBfsParent()),
        "Player BFS order/parents pass Validator::validateTraversal");
    check(validator.validateTraversal(graph, 0, game.getCompletedDfsOrder(), game.getCompletedDfsOrderCount(), game.getCompletedDfsParent()),
        "Player DFS order/parents pass Validator::validateTraversal");

    int* refBfsOrder = nullptr; int refBfsCount = 0; int* refBfsParent = nullptr;
    algos.bfs(graph, 0, refBfsOrder, refBfsCount, refBfsParent);
    bool bfsMatchesRef = (game.getCompletedBfsOrderCount() == refBfsCount);
    for (int i = 0; bfsMatchesRef && i < refBfsCount; i++)
    {
        if (game.getCompletedBfsOrder()[i] != refBfsOrder[i]) bfsMatchesRef = false;
    }
    for (int i = 0; bfsMatchesRef && i < graph->getVertexCount(); i++)
    {
        if (game.getCompletedBfsParent()[i] != refBfsParent[i]) bfsMatchesRef = false;
    }
    check(bfsMatchesRef, "Player BFS order and parents equal GraphAlgorithms::bfs reference");
    delete[] refBfsOrder;
    delete[] refBfsParent;

    int* refDfsOrder = nullptr; int refDfsCount = 0; int* refDfsParent = nullptr;
    algos.startDfs(graph, 0, refDfsOrder, refDfsCount, refDfsParent);
    bool dfsMatchesRef = (game.getCompletedDfsOrderCount() == refDfsCount);
    for (int i = 0; dfsMatchesRef && i < refDfsCount; i++)
    {
        if (game.getCompletedDfsOrder()[i] != refDfsOrder[i]) dfsMatchesRef = false;
    }
    for (int i = 0; dfsMatchesRef && i < graph->getVertexCount(); i++)
    {
        if (game.getCompletedDfsParent()[i] != refDfsParent[i]) dfsMatchesRef = false;
    }
    check(dfsMatchesRef, "Player DFS order and parents equal GraphAlgorithms::startDfs reference");
    delete[] refDfsOrder;
    delete[] refDfsParent;

    // Complete COMPONENTS & CYCLE cleanly
    completeComponentsAndCycle(game);
    check(game.getStatus() == STATUS_WON && game.getMistakes() == 0 && game.getStars() == 3,
        "Perfect run wins with 3 stars");

    // 4B: 1 mistake -> 2 stars
    game.start();
    check(game.pickVertex(4) == ANSWER_WRONG && game.getHeat() == 1 && game.getMistakes() == 1,
        "Wrong vertex click increments heat and mistakes");
    game.pickVertex(1); game.pickVertex(2); game.pickVertex(3); game.pickVertex(4);
    game.pickVertex(1); game.pickVertex(3); game.pickVertex(2); game.pickVertex(4);
    completeComponentsAndCycle(game);
    check(game.getStatus() == STATUS_WON && game.getMistakes() == 1 && game.getStars() == 2,
        "1 mistake wins with 2 stars");

    // 4C: STEP gives correct move with NO penalty (still 3 stars!)
    game.start();
    check(game.step() && game.getMistakes() == 0 && !game.wasHelpUsed(), "STEP advances BFS with no mistake and no RUN penalty");
    while (game.getPhase() == PHASE_BFS) game.step();
    while (game.getPhase() == PHASE_DFS) game.step();
    completeComponentsAndCycle(game);
    check(game.getStatus() == STATUS_WON && game.getStars() == 3, "STEP-assisted run keeps 3 stars when 0 mistakes");

    // 4D: RUN used caps best possible stars at 1 even with 0 mistakes
    game.start();
    game.run();
    check(game.getPhase() == PHASE_DFS && game.wasHelpUsed(), "RUN completes BFS phase and marks helpUsed");
    game.run();
    check(game.getPhase() == PHASE_COMPONENTS, "RUN completes DFS phase");
    completeComponentsAndCycle(game);
    check(game.getStatus() == STATUS_WON && game.getMistakes() == 0 && game.getStars() == 1,
        "RUN caps stars at 1 even with 0 mistakes");

    // 4E: 4 mistakes loses with 0 stars
    game.start();
    game.pickVertex(8);
    game.pickVertex(8);
    game.pickVertex(8);
    check(game.getHeat() == 3 && game.getStatus() == STATUS_PLAYING, "3 mistakes leaves game STATUS_PLAYING (maxHeat=4)");
    game.pickVertex(8);
    check(game.getHeat() == 4 && game.getStatus() == STATUS_LOST && game.getStars() == 0,
        "4th mistake exhausts heat -> STATUS_LOST with 0 stars");
}

static void printExecutionEvidence()
{
    cout << endl;
    cout << "========================================================" << endl;
    cout << "  LEVEL 1.2 ALGORITHM EXECUTION EVIDENCE (SECTION 7.2)  " << endl;
    cout << "========================================================" << endl;

    LevelManager manager;
    LevelData* data = manager.loadLevel("levels/level_1_2.json");
    if (data == nullptr || data->getGraph() == nullptr)
    {
        cout << "Error: could not load levels/level_1_2.json" << endl;
        return;
    }

    Graph* graph = data->getGraph();
    int V = graph->getVertexCount();
    int E = graph->getEdgeCount();
    int startV = data->getStartVertex();

    cout << "--- 1. Initial Graph and Start Vertex ---" << endl;
    cout << "Start vertex: " << startV << " (" << graph->getVertex(startV).label << ")" << endl;
    cout << "Vertices: " << V << " | Edges: " << E << endl;
    for (int v = 0; v < V; v++)
    {
        cout << "  " << v << " (" << graph->getVertex(v).label << ") -> ";
        int deg = graph->getNeighbourCount(v);
        if (deg == 0) cout << "none";
        for (int k = 0; k < deg; k++)
        {
            if (k > 0) cout << ", ";
            int nb = graph->getNeighbour(v, k);
            cout << nb << " (" << graph->getVertex(nb).label << ")";
        }
        cout << endl;
    }

    ScoreManager score;
    Level1_2 game(data, &score);
    game.start();

    cout << endl << "--- 2. Intermediate BFS States (Queue after every step) ---" << endl;
    printQueueState("Initial (start=0)", game);
    int bfsStep = 0;
    while (game.getPhase() == PHASE_BFS)
    {
        int nextV = game.getExpectedNext();
        bfsStep++;
        game.step();
        cout << "BFS Step " << bfsStep << " (discover vertex " << nextV << " - " << graph->getVertex(nextV).label << "): ";
        if (game.getPhase() == PHASE_BFS)
        {
            printQueueState("", game);
        }
        else
        {
            cout << "Queue (front -> rear): [] (BFS complete)" << endl;
        }
    }

    cout << endl << "--- 3. Intermediate DFS States (Stack after every step) ---" << endl;
    printStackState("Initial (start=0)", game);
    int dfsStep = 0;
    while (game.getPhase() == PHASE_DFS)
    {
        int nextV = game.getExpectedNext();
        dfsStep++;
        game.step();
        cout << "DFS Step " << dfsStep << " (visit vertex " << nextV << " - " << graph->getVertex(nextV).label << "): ";
        if (game.getPhase() == PHASE_DFS)
        {
            printStackState("", game);
        }
        else
        {
            cout << "Stack (bottom -> top): [] (DFS complete)" << endl;
        }
    }

    cout << endl << "--- 4. Final Output (Order, Parents, Components, Cycle) ---" << endl;
    printIntArray("BFS Order", game.getCompletedBfsOrder(), game.getCompletedBfsOrderCount());
    printIntArray("BFS Parent", game.getCompletedBfsParent(), V);
    printIntArray("DFS Order", game.getCompletedDfsOrder(), game.getCompletedDfsOrderCount());
    printIntArray("DFS Parent", game.getCompletedDfsParent(), V);

    GraphAlgorithms algos;
    int* compId = nullptr;
    int compCount = algos.findConnectedComponents(graph, compId);
    cout << "Connected Components Count: " << compCount << endl;
    printIntArray("Component IDs", compId, V);
    bool cyc = algos.hasCycle(graph);
    cout << "Has Cycle: " << (cyc ? "true" : "false") << endl;

    Validator validator;
    cout << "Cycle Edges: [";
    bool firstCyc = true;
    for (int i = 0; i < E; i++)
    {
        if (validator.isEdgeOnCycle(graph, i))
        {
            if (!firstCyc) cout << ", ";
            cout << i;
            firstCyc = false;
        }
    }
    cout << "]" << endl;

    cout << endl << "--- 5. Independent Correctness Verification ---" << endl;
    bool bfsOk = validator.validateTraversal(graph, startV, game.getCompletedBfsOrder(), game.getCompletedBfsOrderCount(), game.getCompletedBfsParent());
    bool dfsOk = validator.validateTraversal(graph, startV, game.getCompletedDfsOrder(), game.getCompletedDfsOrderCount(), game.getCompletedDfsParent());
    bool compOk = validator.validateComponents(graph, compId);
    bool cycEdgeOk = validator.isEdgeOnCycle(graph, 0) && !validator.isEdgeOnCycle(graph, 4);
    string levelErr = "";
    bool levelOk = validator.validateLevel(data, levelErr);

    cout << "Validation: BFS " << (bfsOk ? "valid" : "INVALID")
         << " / DFS " << (dfsOk ? "valid" : "INVALID")
         << " / Components " << (compOk ? "valid" : "INVALID")
         << " / Cycle " << (cycEdgeOk ? "valid" : "INVALID") << endl;
    cout << "Full Level Validation: " << (levelOk ? "PASS" : "FAIL") << endl;

    check(bfsOk && dfsOk && compOk && cycEdgeOk && levelOk, "Execution evidence verification passes all checks");

    delete[] compId;
}

int main()
{
    cout << "========================================" << endl;
    cout << "  VAULT HEIST II - LEVEL 1.2 TEST SUITE " << endl;
    cout << "========================================" << endl << endl;

    testBfsAndDfsSmallGraphs();
    testComponentsAndCycles();
    testLevel12FileAndValidation();
    testLevel12GameplayAndScoring();
    printExecutionEvidence();

    cout << endl << "========================================" << endl;
    cout << "Passed: " << gPassed << " | Failed: " << gFailed << endl;
    cout << "========================================" << endl;

    return (gFailed == 0) ? 0 : 1;
}
