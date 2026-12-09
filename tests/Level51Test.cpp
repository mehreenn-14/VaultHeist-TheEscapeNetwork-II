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
#include "levels/Level5_1.h"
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

static void testPathGraph()
{
    cout << "--- Test 1: Path Graph (0-1-2-3) ---" << endl;
    Graph g(4, 3);
    g.addVertex(0, "A", 0.1f, 0.5f);
    g.addVertex(1, "B", 0.3f, 0.5f);
    g.addVertex(2, "C", 0.6f, 0.5f);
    g.addVertex(3, "D", 0.9f, 0.5f);
    g.addEdge(0, 1, 1, 0, false);
    g.addEdge(1, 2, 1, 0, false);
    g.addEdge(2, 3, 1, 0, false);

    GraphAlgorithms algos;
    Validator validator;
    CutResult res;
    algos.findCutPoints(&g, res);

    bool allBridges = res.getIsBridge(0) && res.getIsBridge(1) && res.getIsBridge(2);
    bool middleCuts = !res.getIsCutVertex(0) && res.getIsCutVertex(1) && res.getIsCutVertex(2) && !res.getIsCutVertex(3);

    check(allBridges, "Path graph: every street is a bridge");
    check(middleCuts, "Path graph: only middle districts (1, 2) are cut vertices");
    check(validator.checkCutPoints(&g, res), "Path graph: matches independent removal check");
}

static void testSimpleCycle()
{
    cout << "--- Test 2: Simple Cycle (0-1-2-3-0) ---" << endl;
    Graph g(4, 4);
    for (int i = 0; i < 4; i++)
    {
        g.addVertex(i, "V" + to_string(i), 0.2f * (float)i, 0.5f);
    }
    g.addEdge(0, 1, 1, 0, false);
    g.addEdge(1, 2, 1, 0, false);
    g.addEdge(2, 3, 1, 0, false);
    g.addEdge(3, 0, 1, 0, false);

    GraphAlgorithms algos;
    Validator validator;
    CutResult res;
    algos.findCutPoints(&g, res);

    bool noBridge = true;
    for (int e = 0; e < 4; e++)
    {
        if (res.getIsBridge(e))
        {
            noBridge = false;
        }
    }
    bool noCut = true;
    for (int v = 0; v < 4; v++)
    {
        if (res.getIsCutVertex(v))
        {
            noCut = false;
        }
    }

    check(noBridge, "Simple cycle: no bridges");
    check(noCut, "Simple cycle: no cut vertices");
    check(validator.checkCutPoints(&g, res), "Simple cycle: matches independent removal check");
}

static void testNoCutVertexGraph()
{
    cout << "--- Test 3: Biconnected Graph With No Cut Vertex (K4) ---" << endl;
    Graph g(4, 6);
    for (int i = 0; i < 4; i++)
    {
        g.addVertex(i, "K" + to_string(i), 0.2f * (float)i, 0.5f);
    }
    g.addEdge(0, 1, 1, 0, false);
    g.addEdge(0, 2, 1, 0, false);
    g.addEdge(0, 3, 1, 0, false);
    g.addEdge(1, 2, 1, 0, false);
    g.addEdge(1, 3, 1, 0, false);
    g.addEdge(2, 3, 1, 0, false);

    GraphAlgorithms algos;
    Validator validator;
    CutResult res;
    algos.findCutPoints(&g, res);

    bool none = true;
    for (int v = 0; v < 4; v++)
    {
        if (res.getIsCutVertex(v))
        {
            none = false;
        }
    }
    for (int e = 0; e < 6; e++)
    {
        if (res.getIsBridge(e))
        {
            none = false;
        }
    }

    check(none, "K4 graph: zero cut vertices and zero bridges");
    check(validator.checkCutPoints(&g, res), "K4 graph: matches independent removal check");
}

static void testRootRule()
{
    cout << "--- Test 4: DFS Root Rule (One Child vs Two Children) ---" << endl;
    GraphAlgorithms algos;
    Validator validator;

    // Root 0 in a triangle 0-1-2 has two incident edges but only 1 DFS child
    Graph gOne(3, 3);
    gOne.addVertex(0, "R", 0.2f, 0.2f);
    gOne.addVertex(1, "A", 0.2f, 0.8f);
    gOne.addVertex(2, "B", 0.8f, 0.5f);
    gOne.addEdge(0, 1, 1, 0, false);
    gOne.addEdge(1, 2, 1, 0, false);
    gOne.addEdge(0, 2, 1, 0, false);

    CutResult rOne;
    algos.findCutPoints(&gOne, rOne);
    check(!rOne.getIsCutVertex(0), "Root with 1 DFS child (triangle) is NOT a cut vertex");
    check(validator.checkCutPoints(&gOne, rOne), "Triangle root case matches removal check");

    // Root 0 connecting two separate branches 0-1 and 0-2 has 2 DFS children
    Graph gTwo(3, 2);
    gTwo.addVertex(0, "R", 0.5f, 0.5f);
    gTwo.addVertex(1, "L", 0.1f, 0.5f);
    gTwo.addVertex(2, "Rt", 0.9f, 0.5f);
    gTwo.addEdge(0, 1, 1, 0, false);
    gTwo.addEdge(0, 2, 1, 0, false);

    CutResult rTwo;
    algos.findCutPoints(&gTwo, rTwo);
    check(rTwo.getIsCutVertex(0), "Root with 2 DFS children IS a cut vertex");
    check(validator.checkCutPoints(&gTwo, rTwo), "Two-child root case matches removal check");
}

static void testDisconnectedGraph()
{
    cout << "--- Test 5: Disconnected Graph (Two Components) ---" << endl;
    // Component 1: path 0-1-2 (bridge e0, e1; cut vertex 1)
    // Component 2: triangle 3-4-5 + tail 5-6 (bridge e5; cut vertex 5)
    Graph g(7, 6);
    for (int i = 0; i < 7; i++)
    {
        g.addVertex(i, "D" + to_string(i), 0.1f * (float)i, 0.5f);
    }
    g.addEdge(0, 1, 1, 0, false); // e0 bridge
    g.addEdge(1, 2, 1, 0, false); // e1 bridge
    g.addEdge(3, 4, 1, 0, false); // e2
    g.addEdge(4, 5, 1, 0, false); // e3
    g.addEdge(3, 5, 1, 0, false); // e4
    g.addEdge(5, 6, 1, 0, false); // e5 bridge

    GraphAlgorithms algos;
    Validator validator;
    CutResult res;
    algos.findCutPoints(&g, res);

    bool bridgesOk = res.getIsBridge(0) && res.getIsBridge(1) && !res.getIsBridge(2) &&
        !res.getIsBridge(3) && !res.getIsBridge(4) && res.getIsBridge(5);
    bool cutsOk = !res.getIsCutVertex(0) && res.getIsCutVertex(1) && !res.getIsCutVertex(2) &&
        !res.getIsCutVertex(3) && !res.getIsCutVertex(4) && res.getIsCutVertex(5) && !res.getIsCutVertex(6);

    check(validator.countComponents(&g) == 2, "Disconnected graph starts with 2 components");
    check(bridgesOk, "Disconnected graph finds bridges across both components");
    check(cutsOk, "Disconnected graph finds cut vertices across both components");
    check(validator.checkCutPoints(&g, res), "Disconnected graph matches removal check");
}

static void testLevel51FileAndValidation()
{
    cout << "--- Test 6: Level 5.1 JSON Load, Validation, Tampering, Missing & Malformed ---" << endl;
    LevelManager manager;
    Validator validator;
    GraphAlgorithms algos;

    LevelData* data = manager.loadLevel("levels/level_5_1.json");
    check(data != nullptr, "LevelManager loads levels/level_5_1.json");
    if (data == nullptr)
    {
        return;
    }

    Graph* graph = data->getGraph();
    check(graph != nullptr && graph->getVertexCount() == 9 && graph->getEdgeCount() == 10,
        "Level 5.1 graph has 9 districts and 10 streets");
    check(data->getLevelKind() == LEVEL_CUTPOINTS && data->getMaxHeat() == 4 &&
        data->getMistakePenalty() == 1 && data->getStart() == 0,
        "Level 5.1 metadata matches specification");

    CutResult cutRes(9, 10);
    algos.findCutPoints(graph, cutRes);
    check(validator.checkCutPoints(graph, cutRes), "Level 5.1 graph passes removal check");

    string err = "";
    check(validator.validateLevel(data, err), "validateLevel returns true on levels/level_5_1.json");

    // Tampered expectedLow must be rejected
    LevelData tamperedLow(*data);
    int badLow[9] = { 0, 0, 0, 3, 3, 3, 3, 6, 8 };
    tamperedLow.setExpectedLow(badLow, 9);
    check(!validator.validateLevel(&tamperedLow, err), "validateLevel rejects tampered expectedLow");

    // Tampered expectedBridges must be rejected
    LevelData tamperedBridges(*data);
    int badBridges[2] = { 3, 8 };
    tamperedBridges.setExpectedBridges(badBridges, 2);
    check(!validator.validateLevel(&tamperedBridges, err), "validateLevel rejects tampered expectedBridges");

    // Missing file must not crash
    LevelManager badMgr;
    check(badMgr.loadLevel("levels/missing_5_1.json") == nullptr, "Missing Level 5.1 JSON returns nullptr safely");

    // Malformed file must not crash
    string badPath = "levels/temp_malformed_5_1.json";
    ofstream badOut(badPath.c_str());
    badOut << "{ \"id\": \"5.1\", \"kind\": 4, \"vertices\": [ { \"id\": 0 " << endl;
    badOut.close();
    check(badMgr.loadLevel(badPath) == nullptr, "Malformed Level 5.1 JSON returns nullptr safely");
    remove(badPath.c_str());
}

static void testLevel51GameplayAndReplay()
{
    cout << "--- Test 7: Level 5.1 Gameplay, Star Rating, Loss, and Event Replay ---" << endl;
    LevelManager manager;
    LevelData* data = manager.loadLevel("levels/level_5_1.json");
    if (data == nullptr)
    {
        check(false, "Could not load level_5_1.json for gameplay tests");
        return;
    }

    // 7A: Event replay order check (18 events = 9 DISCOVER + 9 FINISH)
    ScoreManager sm;
    Level5_1 game(data, &sm);
    game.start();

    check(game.getPhase() == PHASE_NUMBER && game.getEventCount() == 18,
        "Level 5.1 starts in PHASE_NUMBER with 18 DFS events");
    check(!game.discShown(0) && !game.lowShown(0), "Before STEP, vertex 0 disc and low are hidden");

    // Exact 18-event DFS sequence for level_5_1:
    // D0, D1, D2, D3, D4, D5, D6, F6, D7, D8, F8, F7, F5, F4, F3, F2, F1, F0
    int expKinds[18] = {
        EVENT_DISCOVER, EVENT_DISCOVER, EVENT_DISCOVER, EVENT_DISCOVER,
        EVENT_DISCOVER, EVENT_DISCOVER, EVENT_DISCOVER, EVENT_FINISH,
        EVENT_DISCOVER, EVENT_DISCOVER, EVENT_FINISH, EVENT_FINISH,
        EVENT_FINISH, EVENT_FINISH, EVENT_FINISH, EVENT_FINISH,
        EVENT_FINISH, EVENT_FINISH
    };
    int expVerts[18] = { 0, 1, 2, 3, 4, 5, 6, 6, 7, 8, 8, 7, 5, 4, 3, 2, 1, 0 };

    bool discOrderOk = true;
    bool finishOrderOk = true;
    for (int i = 0; i < 18; i++)
    {
        int evKind = expKinds[i];
        int evVert = expVerts[i];
        if (evKind == EVENT_DISCOVER && game.discShown(evVert))
        {
            discOrderOk = false;
        }
        if (evKind == EVENT_FINISH && game.lowShown(evVert))
        {
            finishOrderOk = false;
        }
        game.step();
        if (game.getLastEventKind() != evKind || game.getLastEventVertex() != evVert)
        {
            if (evKind == EVENT_DISCOVER) discOrderOk = false;
            else finishOrderOk = false;
        }
        if (evKind == EVENT_DISCOVER && !game.discShown(evVert))
        {
            discOrderOk = false;
        }
        if (evKind == EVENT_FINISH && !game.lowShown(evVert))
        {
            finishOrderOk = false;
        }
    }
    check(discOrderOk, "Event replay reveals disc[0..8] at each exact DISCOVER step");
    check(finishOrderOk, "Event replay reveals low[0..8] at each exact FINISH step (6,8,7,5,4,3,2,1,0)");
    check(game.getPhase() == PHASE_BRIDGES, "After all 18 events, phase advances to PHASE_BRIDGES");

    // 7B: Perfect play -> 3 stars (even when RUN is used in numbering phase!)
    game.start();
    game.run();
    check(game.getPhase() == PHASE_BRIDGES, "RUN in PHASE_NUMBER advances to PHASE_BRIDGES for free");
    game.toggleEdge(3);
    game.toggleEdge(8);
    game.toggleEdge(9);
    int bRes = game.submit();
    check(bRes == ANSWER_CORRECT && game.getPhase() == PHASE_CUTS,
        "Exact bridge selection [3, 8, 9] moves to PHASE_CUTS");

    game.toggleVertex(2);
    game.toggleVertex(3);
    game.toggleVertex(5);
    game.toggleVertex(7);
    int cRes = game.submit();
    check(cRes == ANSWER_CORRECT && game.getStatus() == STATUS_WON,
        "Exact cut-vertex selection [2, 3, 5, 7] wins Level 5.1");
    check(game.getMistakes() == 0 && game.getStars() == 3,
        "Perfect play (0 mistakes, RUN in numbering) awards 3 stars");

    // 7C: One mistake -> 2 stars
    game.start();
    game.run();
    game.toggleEdge(3);
    game.toggleEdge(8); // missing edge 9
    check(game.submit() == ANSWER_WRONG && game.getMistakes() == 1 && game.getHeat() == 1,
        "Wrong bridge submit records 1 mistake and +1 heat");
    game.toggleEdge(9);
    check(game.submit() == ANSWER_CORRECT && game.getPhase() == PHASE_CUTS,
        "Corrected bridge submit advances to PHASE_CUTS");
    game.toggleVertex(2);
    game.toggleVertex(3);
    game.toggleVertex(5);
    game.toggleVertex(7);
    check(game.submit() == ANSWER_CORRECT && game.getStatus() == STATUS_WON && game.getStars() == 2,
        "Winning with 1 mistake awards 2 stars");

    // 7D: Four mistakes -> loss with 0 stars
    game.start();
    game.run();
    game.toggleEdge(0);
    for (int m = 0; m < 4; m++)
    {
        game.submit();
    }
    check(game.getStatus() == STATUS_LOST && game.getMistakes() == 4 && game.getStars() == 0,
        "Four mistakes exhaust maxHeat 4 and lose with 0 stars");
}

static void printExecutionRecord51()
{
    cout << "=========================================================" << endl;
    cout << "LEVEL 5.1 EXECUTION RECORD (Manual Section 7.2)" << endl;
    cout << "=========================================================" << endl;

    LevelManager manager;
    Validator validator;
    GraphAlgorithms algos;
    LevelData* data = manager.loadLevel("levels/level_5_1.json");
    if (data == nullptr || data->getGraph() == nullptr)
    {
        cout << "Error: could not load levels/level_5_1.json" << endl;
        return;
    }

    Graph* g = data->getGraph();
    int V = g->getVertexCount();
    int E = g->getEdgeCount();

    cout << "Initial Graph (9 districts, 10 undirected streets):" << endl;
    for (int v = 0; v < V; v++)
    {
        cout << "  District " << v << ": " << g->getVertex(v).label << endl;
    }
    for (int e = 0; e < E; e++)
    {
        Edge ed = g->getEdge(e);
        cout << "  Street e" << e << ": " << ed.from << " (" << g->getVertex(ed.from).label << ") -- "
             << ed.to << " (" << g->getVertex(ed.to).label << ")" << endl;
    }

    CutResult res(V, E);
    algos.findCutPoints(g, res);

    cout << "DFS DISCOVER / FINISH Event Trace:" << endl;
    for (int i = 0; i < res.getEventCount(); i++)
    {
        int kind = res.getEventKind(i);
        int v = res.getEventVertex(i);
        string tag = (kind == EVENT_DISCOVER) ? "DISCOVER" : "FINISH  ";
        cout << "  Event " << (i + 1) << ": " << tag << " " << v << " (" << g->getVertex(v).label
             << ") | disc = " << res.getDisc(v) << ", low = " << res.getLow(v) << endl;
    }

    printIntArray("Final disc", res.disc, V);
    printIntArray("Final low ", res.low, V);

    cout << "Final Bridges (and removal check):" << endl;
    int baseComps = validator.countComponents(g);
    for (int e = 0; e < E; e++)
    {
        if (res.getIsBridge(e))
        {
            Edge ed = g->getEdge(e);
            int comps = validator.countWithoutEdge(g, e);
            cout << "  Bridge e" << e << " (" << g->getVertex(ed.from).label << " - "
                 << g->getVertex(ed.to).label << "): components " << baseComps << " -> " << comps << endl;
        }
    }

    cout << "Final Cut Vertices / Weak Points (and removal check):" << endl;
    for (int v = 0; v < V; v++)
    {
        if (res.getIsCutVertex(v))
        {
            int comps = validator.countWithoutVertex(g, v);
            cout << "  Weak Point " << v << " (" << g->getVertex(v).label
                 << "): components " << baseComps << " -> " << comps << endl;
        }
    }

    bool removalOk = validator.checkCutPoints(g, res);
    bool fullOk = validator.validateLevel(data);
    cout << "Removal-Check Verification: " << (removalOk ? "PASS" : "FAIL") << endl;
    cout << "Full Level 5.1 Validation: " << (fullOk ? "PASS" : "FAIL") << endl;
}

int main()
{
    cout << "=== Vault Heist Level 5.1 Test Suite ===" << endl;
    testPathGraph();
    testSimpleCycle();
    testNoCutVertexGraph();
    testRootRule();
    testDisconnectedGraph();
    testLevel51FileAndValidation();
    testLevel51GameplayAndReplay();
    printExecutionRecord51();

    cout << "=== Summary: " << gPassed << " passed, " << gFailed << " failed ===" << endl;
    return (gFailed == 0) ? 0 : 1;
}
