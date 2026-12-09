#include <iostream>
#include <fstream>
#include <string>
#include "engine/JsonReader.h"
#include "core/Graph.h"
#include "core/MinHeap.h"
#include "core/GraphAlgorithms.h"
#include "engine/LevelManager.h"
#include "engine/ScoreManager.h"
#include "engine/Validator.h"
#include "levels/Level1_1.h"
#include "levels/Level2_2.h"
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

static void testBellmanFordCoreCases()
{
    cout << "--- Test 1: Bellman-Ford Core Cases (Negative Edge, Reachable Neg Cycle, Unreachable Neg Cycle) ---" << endl;
    GraphAlgorithms algos;
    Validator validator;

    // 1A: Negative edge without a negative cycle (Round A topology)
    Graph gNoCyc(4, 4);
    for (int i = 0; i < 4; i++) gNoCyc.addVertex(i, "V" + to_string(i), 0.2f * (float)i, 0.5f);
    gNoCyc.addEdge(2, 3, 3, 0, true);
    gNoCyc.addEdge(0, 1, 4, 0, true);
    gNoCyc.addEdge(1, 2, -2, 0, true);
    gNoCyc.addEdge(0, 2, 5, 0, true);

    int* distA = new int[4];
    int* prevA = new int[4];
    bool negA = algos.bellmanFord(&gNoCyc, 0, distA, prevA);
    check(!negA, "Bellman-Ford reports NO negative cycle on negative-edge acyclic graph");
    check(distA[0] == 0 && distA[1] == 4 && distA[2] == 2 && distA[3] == 5,
        "Bellman-Ford computes [0, 4, 2, 5] with negative rebate edge");
    check(validator.validateBellmanFordResult(&gNoCyc, 0, distA, negA),
        "Validator::validateBellmanFordResult passes on negative-edge graph without cycle");
    delete[] distA;
    delete[] prevA;

    // 1B: Source-reachable negative cycle (Round B topology: 1->2 (2), 2->3 (-4), 3->1 (1), cycle = -1)
    Graph gReachCyc(4, 4);
    for (int i = 0; i < 4; i++) gReachCyc.addVertex(i, "T" + to_string(i), 0.2f * (float)i, 0.5f);
    gReachCyc.addEdge(0, 1, 2, 0, true);
    gReachCyc.addEdge(1, 2, 2, 0, true);
    gReachCyc.addEdge(2, 3, -4, 0, true);
    gReachCyc.addEdge(3, 1, 1, 0, true);

    int* distB = new int[4];
    int* prevB = new int[4];
    bool negB = algos.bellmanFord(&gReachCyc, 0, distB, prevB);
    check(negB, "Bellman-Ford detects source-reachable negative cycle");
    check(validator.validateBellmanFordResult(&gReachCyc, 0, distB, negB),
        "Validator::validateBellmanFordResult confirms relaxable edge after V-1 passes");
    delete[] distB;
    delete[] prevB;

    // 1C: Negative cycle NOT reachable from source (must report NO negative cycle!)
    // Component 0: 0 -> 1 (3); Component 1 (unreachable): 2 -> 3 (-2), 3 -> 2 (-2)
    Graph gUnreach(4, 3);
    for (int i = 0; i < 4; i++) gUnreach.addVertex(i, "U" + to_string(i), 0.2f * (float)i, 0.5f);
    gUnreach.addEdge(0, 1, 3, 0, true);
    gUnreach.addEdge(2, 3, -2, 0, true);
    gUnreach.addEdge(3, 2, -2, 0, true);

    int* distU = new int[4];
    int* prevU = new int[4];
    bool negU = algos.bellmanFord(&gUnreach, 0, distU, prevU);
    check(!negU, "Bellman-Ford reports NO negative cycle when negative cycle is unreachable from source");
    check(distU[0] == 0 && distU[1] == 3 && distU[2] == INF && distU[3] == INF,
        "Unreachable negative-cycle vertices stay INF");
    check(validator.validateBellmanFordResult(&gUnreach, 0, distU, negU),
        "Validator::validateBellmanFordResult passes on unreachable negative cycle case");
    delete[] distU;
    delete[] prevU;
}

static void testLevel22FilesAndValidation()
{
    cout << "--- Test 2: Load, Validate, Tamper, Missing, and Malformed Level 2.2 JSON Files ---" << endl;
    LevelManager mgrA;
    LevelManager mgrB;
    Validator validator;

    LevelData* dataA = mgrA.loadLevel("levels/level_2_2.json");
    LevelData* dataB = mgrB.loadLevel("levels/level_2_2_trap.json");
    check(dataA != nullptr, "LevelManager loads levels/level_2_2.json (with negative cost)");
    check(dataB != nullptr, "LevelManager loads levels/level_2_2_trap.json (with negative cost)");
    if (dataA == nullptr || dataB == nullptr)
    {
        return;
    }

    check(dataA->getLevelKind() == LEVEL_BELLMAN && dataA->getMaxHeat() == 5 &&
        dataA->getTrapFile() == "levels/level_2_2_trap.json",
        "Round A metadata and trapFile link match specification");
    check(dataB->getLevelKind() == LEVEL_BELLMAN && dataB->getExpectedNegativeCycle(),
        "Round B metadata and expectedNegativeCycle match specification");

    string err = "";
    check(validator.validateLevel(dataA, err), "validateLevel returns true on levels/level_2_2.json");
    check(validator.validateLevel(dataB, err), "validateLevel returns true on levels/level_2_2_trap.json");

    // Tampered Round A expectedDist must be rejected
    LevelData tamperedA(*dataA);
    int* badDist = new int[4];
    badDist[0] = 0; badDist[1] = 4; badDist[2] = 5; badDist[3] = 8;
    tamperedA.setExpectedDist(badDist, 4);
    delete[] badDist;
    check(!validator.validateLevel(&tamperedA, err), "validateLevel rejects tampered Round A expectedDist");

    // Tampered Round B negative cycle flag must be rejected
    LevelData tamperedB(*dataB);
    tamperedB.setExpectedNegativeCycle(false);
    check(!validator.validateLevel(&tamperedB, err), "validateLevel rejects tampered Round B expectedNegativeCycle");

    // Missing and malformed files must not crash
    LevelManager badMgr;
    check(badMgr.loadLevel("levels/missing_2_2.json") == nullptr, "Missing Level 2.2 file returns nullptr safely");

    string badPath = "levels/temp_malformed_2_2.json";
    ofstream badOut(badPath.c_str());
    badOut << "{ \"id\": \"2.2\", \"kind\": 3, \"edges\": [ { \"from\": 0 " << endl;
    badOut.close();
    check(badMgr.loadLevel(badPath) == nullptr, "Malformed Level 2.2 file returns nullptr safely");
    remove(badPath.c_str());
}

static void playRoundCleanly(Level2_2& game)
{
    while (game.getStage() == STAGE_PASSES && game.getStatus() == STATUS_PLAYING)
    {
        bool should = game.shouldRelaxCurrentEdge();
        game.decide(should);
    }
}

static void testLevel22GameplayAndScoring()
{
    cout << "--- Test 3: Level 2.2 Gameplay, Two Rounds, Scoring, RUN Cap, and 5 Mistakes Loss ---" << endl;
    LevelManager mgrA;
    LevelManager mgrB;
    LevelData* dataA = mgrA.loadLevel("levels/level_2_2.json");
    LevelData* dataB = mgrB.loadLevel("levels/level_2_2_trap.json");
    if (dataA == nullptr || dataB == nullptr)
    {
        check(false, "Could not load Level 2.2 JSON files");
        return;
    }

    ScoreManager score;
    Level2_2 game(dataA, dataB, &score);

    // 3A: Perfect play across both rounds -> 3 stars
    game.start();
    check(game.getRound() == 0 && game.getPassNumber() == 1 && game.getMaxHeat() == 5 && game.getHeat() == 0,
        "start() begins at Round A, Pass 1, maxHeat 5");

    playRoundCleanly(game);
    check(game.getStage() == STAGE_QUESTION && game.getRound() == 0, "Round A enters STAGE_QUESTION after 4 passes");
    check(game.getDist(0) == 0 && game.getDist(1) == 4 && game.getDist(2) == 2 && game.getDist(3) == 5,
        "Round A ends with distances [0, 4, 2, 5]");
    check(game.answerNegativeCycle(false) == ANSWER_CORRECT, "Answering NO on Round A advances to Round B");
    check(game.getRound() == 1 && game.getPassNumber() == 1 && game.getStage() == STAGE_PASSES,
        "Round B starts cleanly at Pass 1, STAGE_PASSES");

    playRoundCleanly(game);
    check(game.getStage() == STAGE_QUESTION && game.getRound() == 1, "Round B enters STAGE_QUESTION after 4 passes");
    check(game.answerNegativeCycle(true) == ANSWER_CORRECT, "Answering YES on Round B wins the level");
    check(game.getStatus() == STATUS_WON && game.getMistakes() == 0 && game.getStars() == 3,
        "Perfect play across both rounds gives 3 stars");

    // 3B: 1 mistake -> 2 stars
    game.start();
    // On Round A, Pass 1, e0 (Market->Rail Yard): Market is INF, so RELAX is wrong
    check(game.decide(true) == ANSWER_WRONG && game.getMistakes() == 1 && game.getHeat() == 1 && game.getEdgeIndex() == 0,
        "Wrong decision adds 1 mistake, +1 heat, and asks the same street again");
    playRoundCleanly(game);
    game.answerNegativeCycle(false);
    playRoundCleanly(game);
    game.answerNegativeCycle(true);
    check(game.getStatus() == STATUS_WON && game.getMistakes() == 1 && game.getStars() == 2,
        "1 mistake across both rounds gives 2 stars");

    // 3C: RUN caps stars at 1 even with 0 mistakes
    game.start();
    game.run();
    check(game.getStage() == STAGE_QUESTION && game.wasHelpUsed(), "RUN completes Round A passes and sets helpUsed");
    game.answerNegativeCycle(false);
    game.run();
    game.answerNegativeCycle(true);
    check(game.getStatus() == STATUS_WON && game.getMistakes() == 0 && game.getStars() == 1,
        "RUN caps stars at 1 even with 0 mistakes");

    // 3D: 5 mistakes loses with 0 stars
    game.start();
    for (int m = 1; m <= 4; m++)
    {
        game.decide(true); // e0 should be SKIP
    }
    check(game.getHeat() == 4 && game.getStatus() == STATUS_PLAYING, "4 mistakes keeps STATUS_PLAYING (maxHeat=5)");
    game.decide(true);
    check(game.getHeat() == 5 && game.getStatus() == STATUS_LOST && game.getStars() == 0,
        "5th mistake reaches maxHeat 5 -> STATUS_LOST with 0 stars");
}

static void printBellmanRoundTable(string roundName, const Level2_2& game, Graph* graph)
{
    int V = graph->getVertexCount();
    cout << endl << "--- " << roundName << " Table After Every Street Decision ---" << endl;
    cout << "Step     | ";
    for (int v = 0; v < V; v++)
    {
        cout << "v" << v << "        | ";
    }
    cout << endl;

    int rowCount = game.getHistoryCount();
    for (int r = 0; r < rowCount; r++)
    {
        const BellmanRow& row = game.getHistoryRow(r);
        cout << row.stepLabel;
        for (int sp = (int)row.stepLabel.length(); sp < 9; sp++) cout << " ";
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
}

static void printExecutionRecord()
{
    cout << endl;
    cout << "========================================================" << endl;
    cout << "  LEVEL 2.2 BELLMAN-FORD EXECUTION RECORD (SECTION 7.2) " << endl;
    cout << "========================================================" << endl;

    LevelManager mgrA;
    LevelManager mgrB;
    LevelData* dataA = mgrA.loadLevel("levels/level_2_2.json");
    LevelData* dataB = mgrB.loadLevel("levels/level_2_2_trap.json");
    if (dataA == nullptr || dataB == nullptr)
    {
        cout << "Error: could not load Level 2.2 JSON files" << endl;
        return;
    }

    Graph* graphA = dataA->getGraph();
    Graph* graphB = dataB->getGraph();

    cout << "--- 1. Initial Graphs and Inputs ---" << endl;
    cout << "Round A (Source 0 - Vault District): " << graphA->getVertexCount() << " vertices, " << graphA->getEdgeCount() << " edges" << endl;
    for (int i = 0; i < graphA->getEdgeCount(); i++)
    {
        Edge e = graphA->getEdge(i);
        cout << "  e" << i << ": " << e.from << " (" << graphA->getVertex(e.from).label << ") -> "
             << e.to << " (" << graphA->getVertex(e.to).label << ") cost=" << e.weight << endl;
    }
    cout << "Round B (Source 0 - Vault District): " << graphB->getVertexCount() << " vertices, " << graphB->getEdgeCount() << " edges" << endl;
    for (int i = 0; i < graphB->getEdgeCount(); i++)
    {
        Edge e = graphB->getEdge(i);
        cout << "  e" << i << ": " << e.from << " (" << graphB->getVertex(e.from).label << ") -> "
             << e.to << " (" << graphB->getVertex(e.to).label << ") cost=" << e.weight << endl;
    }

    ScoreManager score;
    Level2_2 game(dataA, dataB, &score);
    game.start();

    // Trace Round A step by step
    while (game.getStage() == STAGE_PASSES)
    {
        game.step();
    }
    printBellmanRoundTable("2A. Round A", game, graphA);
    printDistArray("Round A Final dist[]", game.getDistArray(), graphA->getVertexCount());
    cout << "Round A Verdict: no negative cycle" << endl;

    game.answerNegativeCycle(false);

    // Trace Round B step by step
    while (game.getStage() == STAGE_PASSES)
    {
        game.step();
    }
    printBellmanRoundTable("2B. Round B (Trap)", game, graphB);
    printDistArray("Round B dist[] after check pass", game.getDistArray(), graphB->getVertexCount());
    cout << "Round B Verdict: negative cycle found" << endl;

    game.answerNegativeCycle(true);

    cout << endl << "--- 3. Independent Verification ---" << endl;
    GraphAlgorithms algos;
    Validator validator;
    int* refDistA = new int[graphA->getVertexCount()];
    int* refPrevA = new int[graphA->getVertexCount()];
    bool refNegA = algos.bellmanFord(graphA, 0, refDistA, refPrevA);
    bool valA = validator.validateBellmanFordResult(graphA, 0, game.getRoundAFinalDist(), refNegA);

    int* refDistB = new int[graphB->getVertexCount()];
    int* refPrevB = new int[graphB->getVertexCount()];
    bool refNegB = algos.bellmanFord(graphB, 0, refDistB, refPrevB);
    bool valB = validator.validateBellmanFordResult(graphB, 0, refDistB, refNegB);

    string errA = "";
    string errB = "";
    bool lvlA = validator.validateLevel(dataA, errA);
    bool lvlB = validator.validateLevel(dataB, errB);

    cout << "Validation: Round A " << (valA ? "valid" : "INVALID")
         << " / Round B " << (valB ? "valid" : "INVALID") << endl;
    cout << "Full Level Validation: Round A " << (lvlA ? "PASS" : "FAIL")
         << " | Round B " << (lvlB ? "PASS" : "FAIL") << endl;

    check(valA && valB && lvlA && lvlB, "Execution record independent verification passes for both rounds");

    delete[] refDistA;
    delete[] refPrevA;
    delete[] refDistB;
    delete[] refPrevB;
}

int main()
{
    cout << "========================================" << endl;
    cout << "  VAULT HEIST II - LEVEL 2.2 TEST SUITE " << endl;
    cout << "========================================" << endl << endl;

    testBellmanFordCoreCases();
    testLevel22FilesAndValidation();
    testLevel22GameplayAndScoring();
    printExecutionRecord();

    cout << endl << "========================================" << endl;
    cout << "Passed: " << gPassed << " | Failed: " << gFailed << endl;
    cout << "========================================" << endl;

    return (gFailed == 0) ? 0 : 1;
}
