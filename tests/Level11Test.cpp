#include <iostream>
#include <fstream>
#include <string>
#include "engine/JsonReader.h"
#include "core/Graph.h"
#include "engine/LevelManager.h"
#include "engine/ScoreManager.h"
#include "engine/Validator.h"
#include "levels/Level1_1.h"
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

static void printAdjacencyList(Graph* graph)
{
    cout << "=== ADJACENCY LIST ===" << endl;
    int V = graph->getVertexCount();
    for (int v = 0; v < V; v++)
    {
        Vertex vert = graph->getVertex(v);
        cout << v << " (" << vert.label << "): ";
        int deg = graph->getNeighbourCount(v);
        if (deg == 0)
        {
            cout << "(none)";
        }
        for (int i = 0; i < deg; i++)
        {
            if (i > 0)
            {
                cout << ", ";
            }
            int nb = graph->getNeighbour(v, i);
            cout << nb << " (" << graph->getVertex(nb).label << ")";
        }
        cout << endl;
    }
    cout << endl;
}

static void printAdjacencyMatrix(Graph* graph)
{
    cout << "=== ADJACENCY MATRIX ===" << endl;
    int V = graph->getVertexCount();
    cout << "   ";
    for (int c = 0; c < V; c++)
    {
        cout << c << " ";
    }
    cout << endl;
    for (int r = 0; r < V; r++)
    {
        cout << r << ": ";
        for (int c = 0; c < V; c++)
        {
            cout << graph->getMatrixCell(r, c) << " ";
        }
        cout << endl;
    }
    cout << endl;
}

static void printEdgeList(Graph* graph)
{
    cout << "=== EDGE LIST ===" << endl;
    int E = graph->getEdgeCount();
    for (int i = 0; i < E; i++)
    {
        Edge e = graph->getEdge(i);
        cout << "Edge " << e.id << ": " << e.from << " (" << graph->getVertex(e.from).label << ") "
             << (e.directed ? "-> " : "-- ")
             << e.to << " (" << graph->getVertex(e.to).label << ")  weight=" << e.weight << endl;
    }
    cout << endl;
}

static void testLoadAndValidateLevel11()
{
    cout << "--- Test 1: Load and Validate levels/level_1_1.json ---" << endl;
    LevelManager manager;
    LevelData* data = manager.loadLevel("levels/level_1_1.json");
    check(data != nullptr, "LevelManager loads levels/level_1_1.json");
    if (data == nullptr)
    {
        return;
    }

    Graph* graph = data->getGraph();
    check(graph != nullptr, "LevelData contains valid Graph");
    check(graph->getVertexCount() == 7, "Graph has 7 district vertices");
    check(graph->getEdgeCount() == 9, "Graph has 9 undirected edges");
    check(data->getQuestionCount() == 7, "Level 1.1 has 7 questions");
    check(data->getMaxHeat() == 3, "Level 1.1 maxHeat is 3");
    check(graph->getVertex(0).label == "Vault District", "Vertex 0 is Vault District");
    check(graph->getVertex(6).label == "Airfield", "Vertex 6 is Airfield");

    Validator validator;
    string errorReason = "";
    check(validator.representationsAgree(graph), "All three representations agree for level_1_1");
    check(validator.validateLevel(data, errorReason), "validateLevel passes on level_1_1.json");

    printAdjacencyList(graph);
    printAdjacencyMatrix(graph);
    printEdgeList(graph);

    // Check degree-1 vertex (Airfield = 6) and no-edge matrix cell (0, 6)
    check(validator.degreeOf(graph, 6) == 1, "Vertex 6 (Airfield) has degree 1");
    check(validator.degreeOf(graph, 3) == 4, "Vertex 3 (Rail Yard) has degree 4");
    check(graph->getMatrixCell(0, 6) == 0, "Matrix cell [0][6] with no street is 0");
    check(graph->getMatrixCell(1, 5) == 1, "Matrix cell [1][5] with street is 1");

    int nbCount = 0;
    int* nbs = validator.neighboursOf(graph, 6, nbCount);
    check(nbCount == 1 && nbs != nullptr && nbs[0] == 5, "neighboursOf(6) returns [5]");
    delete[] nbs;
    nbs = nullptr;
}

static void testDegreeZeroAndOneGraph()
{
    cout << "--- Test 2: Vertex with Degree 0 and Degree 1 ---" << endl;
    Graph smallGraph(3, 1);
    smallGraph.addVertex(0, "Isolated", 0.2f, 0.5f);
    smallGraph.addVertex(1, "Start", 0.5f, 0.5f);
    smallGraph.addVertex(2, "End", 0.8f, 0.5f);
    smallGraph.addEdge(1, 2, 3, 0, false);

    Validator validator;
    check(validator.representationsAgree(&smallGraph), "Small graph representations agree");
    check(validator.degreeOf(&smallGraph, 0) == 0, "Isolated vertex 0 has degree 0");
    check(validator.degreeOf(&smallGraph, 1) == 1, "Connected vertex 1 has degree 1");
    check(smallGraph.getMatrixCell(0, 1) == 0, "Matrix cell [0][1] with no edge is 0");
    check(smallGraph.getMatrixCell(1, 2) == 1, "Matrix cell [1][2] with edge is 1");

    int deg0Count = -1;
    int* deg0Nbs = validator.neighboursOf(&smallGraph, 0, deg0Count);
    check(deg0Count == 0 && deg0Nbs == nullptr, "neighboursOf(isolated vertex) returns count 0 and nullptr");

    Question qDeg0;
    qDeg0.type = Q_DEGREE;
    qDeg0.vertexA = 0;
    qDeg0.expectedNumber = 0;
    check(validator.matchesExpected(qDeg0, &smallGraph), "Degree 0 question validates correctly");

    Question qNb0;
    qNb0.type = Q_NEIGHBOURS;
    qNb0.vertexA = 0;
    check(validator.checkAnswer(qNb0, &smallGraph, -1, nullptr, 0, -1), "Empty selection accepted for degree-0 neighbours question");

    // Verify Rule of Three copy constructor & assignment on Graph
    Graph copyGraph(smallGraph);
    check(validator.representationsAgree(&copyGraph) && copyGraph.getDegree(1) == 1, "Graph copy constructor deep-copies correctly");
    Graph assignedGraph;
    assignedGraph = smallGraph;
    check(validator.representationsAgree(&assignedGraph) && assignedGraph.getMatrixCell(0, 1) == 0, "Graph operator= deep-copies correctly");
}

static void testMissingAndMalformedJson()
{
    cout << "--- Test 3: Missing and Malformed JSON Handling ---" << endl;
    LevelManager manager;

    // Missing file must not crash
    LevelData* missing = manager.loadLevel("levels/does_not_exist.json");
    check(missing == nullptr, "Missing JSON file returns nullptr without crashing");

    // Malformed JSON file (unclosed brace / truncated) must not crash
    string badPath = "levels/temp_malformed_test.json";
    ofstream badFile(badPath.c_str());
    badFile << "{ \"id\": \"bad\", \"vertices\": [ { \"id\": 0, \"label\": \"Broken\" " << endl;
    badFile.close();

    LevelData* malformed = manager.loadLevel(badPath);
    check(malformed == nullptr, "Malformed JSON file returns nullptr without crashing");

    // Clean up temporary malformed test file
    remove(badPath.c_str());
}

static void testLevel11GameplayFlow()
{
    cout << "--- Test 4: Level1_1 Logic, Heat, Mistakes, and Star Rules ---" << endl;
    LevelManager manager;
    LevelData* data = manager.loadLevel("levels/level_1_1.json");
    if (data == nullptr)
    {
        check(false, "Could not load level_1_1.json for gameplay test");
        return;
    }

    // Perfect run -> 3 stars
    ScoreManager scoreManager;
    Level1_1 game(data, &scoreManager);
    game.start();
    check(game.getStatus() == STATUS_PLAYING && game.getHeat() == 0, "start() initializes STATUS_PLAYING and heat 0");

    // Q0: degree of 3 -> 4
    game.setNumber(4);
    check(game.submit() == ANSWER_CORRECT, "Q1 degree=4 accepted");
    game.nextQuestion();

    // Q1: degree of 6 -> 1
    game.setNumber(1);
    check(game.submit() == ANSWER_CORRECT, "Q2 degree=1 accepted");
    game.nextQuestion();

    // Q2: neighbours of 0 -> {1, 2} (test toggle on/off/on)
    game.toggleVertex(2);
    game.toggleVertex(5);
    game.toggleVertex(5); // unselect 5
    game.toggleVertex(1);
    check(game.submit() == ANSWER_CORRECT, "Q3 neighbours={2,1} accepted order-independently");
    game.nextQuestion();

    // Q3: neighbours of 2 -> {0, 3, 4}
    game.toggleVertex(0);
    game.toggleVertex(3);
    game.toggleVertex(4);
    check(game.submit() == ANSWER_CORRECT, "Q4 neighbours={0,3,4} accepted");
    game.nextQuestion();

    // Q4: matrix[0][6] -> 0
    game.setNumber(0);
    check(game.submit() == ANSWER_CORRECT, "Q5 matrix[0][6]=0 accepted");
    game.nextQuestion();

    // Q5: matrix[1][5] -> 1
    game.setNumber(1);
    check(game.submit() == ANSWER_CORRECT, "Q6 matrix[1][5]=1 accepted");
    game.nextQuestion();

    // Q6: choice -> option 1
    game.setOption(1);
    check(game.submit() == ANSWER_CORRECT, "Q7 choice=1 accepted");
    game.nextQuestion();

    check(game.getStatus() == STATUS_WON && game.getStars() == 3, "0 mistakes -> STATUS_WON with 3 stars");

    // Helper loop: complete level with 1 mistake -> 2 stars
    game.start();
    game.setNumber(99);
    check(game.submit() == ANSWER_WRONG && game.getHeat() == 1 && game.getMistakes() == 1, "1st wrong answer increments heat and mistakes");
    game.setNumber(4); game.submit(); game.nextQuestion();
    game.setNumber(1); game.submit(); game.nextQuestion();
    game.toggleVertex(1); game.toggleVertex(2); game.submit(); game.nextQuestion();
    game.toggleVertex(0); game.toggleVertex(3); game.toggleVertex(4); game.submit(); game.nextQuestion();
    game.setNumber(0); game.submit(); game.nextQuestion();
    game.setNumber(1); game.submit(); game.nextQuestion();
    game.setOption(1); game.submit(); game.nextQuestion();
    check(game.getStatus() == STATUS_WON && game.getMistakes() == 1 && game.getStars() == 2, "1 mistake -> STATUS_WON with 2 stars");

    // Complete level with 2 mistakes -> 1 star
    game.start();
    game.setNumber(99); game.submit();
    game.setNumber(99); game.submit();
    check(game.getHeat() == 2 && game.getStatus() == STATUS_PLAYING, "2nd wrong answer keeps STATUS_PLAYING");
    game.setNumber(4); game.submit(); game.nextQuestion();
    game.setNumber(1); game.submit(); game.nextQuestion();
    game.toggleVertex(1); game.toggleVertex(2); game.submit(); game.nextQuestion();
    game.toggleVertex(0); game.toggleVertex(3); game.toggleVertex(4); game.submit(); game.nextQuestion();
    game.setNumber(0); game.submit(); game.nextQuestion();
    game.setNumber(1); game.submit(); game.nextQuestion();
    game.setOption(1); game.submit(); game.nextQuestion();
    check(game.getStatus() == STATUS_WON && game.getMistakes() == 2 && game.getStars() == 1, "2 mistakes -> STATUS_WON with 1 star");

    // 3 mistakes -> heat reaches maxHeat -> STATUS_LOST with 0 stars
    game.start();
    game.setNumber(99); game.submit();
    game.setNumber(99); game.submit();
    game.setNumber(99); game.submit();
    check(game.getHeat() == 3 && game.getStatus() == STATUS_LOST && game.getStars() == 0, "3rd wrong answer reaches maxHeat -> STATUS_LOST with 0 stars");

    // Verify Validator catches a deliberately wrong expected answer in LevelData
    LevelData badCopy(*data);
    Question tampered = badCopy.getQuestion(0);
    tampered.expectedNumber = 99;
    badCopy.setQuestion(0, tampered);
    Validator validator;
    string errReason = "";
    check(!validator.validateLevel(&badCopy, errReason), "validateLevel rejects tampered expected answer");
}

int main()
{
    cout << "========================================" << endl;
    cout << "  VAULT HEIST II - LEVEL 1.1 TEST SUITE " << endl;
    cout << "========================================" << endl << endl;

    testLoadAndValidateLevel11();
    testDegreeZeroAndOneGraph();
    testMissingAndMalformedJson();
    testLevel11GameplayFlow();

    cout << endl << "========================================" << endl;
    cout << "Passed: " << gPassed << " | Failed: " << gFailed << endl;
    cout << "========================================" << endl;

    return (gFailed == 0) ? 0 : 1;
}
