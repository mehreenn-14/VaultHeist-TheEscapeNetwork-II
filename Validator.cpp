#include "Validator.h"
#include <iostream>
using namespace std;

bool Validator::containsValue(const int* arr, int count, int value) const
{
    if (arr == nullptr)
    {
        return false;
    }
    for (int i = 0; i < count; i++)
    {
        if (arr[i] == value)
        {
            return true;
        }
    }
    return false;
}

bool Validator::hasDuplicates(const int* arr, int count) const
{
    if (arr == nullptr)
    {
        return false;
    }
    for (int i = 0; i < count; i++)
    {
        for (int j = i + 1; j < count; j++)
        {
            if (arr[i] == arr[j])
            {
                return true;
            }
        }
    }
    return false;
}

bool Validator::setsEqual(const int* setA, int countA, const int* setB, int countB) const
{
    if (countA != countB)
    {
        return false;
    }
    if (countA == 0)
    {
        return true;
    }
    if (setA == nullptr || setB == nullptr)
    {
        return false;
    }
    if (hasDuplicates(setA, countA) || hasDuplicates(setB, countB))
    {
        return false;
    }
    for (int i = 0; i < countA; i++)
    {
        if (!containsValue(setB, countB, setA[i]))
        {
            return false;
        }
    }
    return true;
}

int Validator::matrixEntryFromAdjList(Graph* graph, int row, int col) const
{
    if (graph == nullptr || !graph->hasVertex(row) || !graph->hasVertex(col))
    {
        return 0;
    }
    int deg = graph->getNeighbourCount(row);
    for (int i = 0; i < deg; i++)
    {
        if (graph->getNeighbour(row, i) == col)
        {
            return 1;
        }
    }
    return 0;
}

bool Validator::representationsAgree(Graph* graph) const
{
    if (graph == nullptr || graph->getVertexCount() <= 0)
    {
        return false;
    }

    int V = graph->getVertexCount();
    int E = graph->getEdgeCount();

    for (int a = 0; a < V; a++)
    {
        for (int b = 0; b < V; b++)
        {
            int cell = graph->getMatrixCell(a, b);
            if (cell != 0 && cell != 1)
            {
                return false;
            }
            bool inMatrix = (cell == 1);

            // Check adjacency list of a
            bool inAdjList = false;
            int deg = graph->getNeighbourCount(a);
            for (int k = 0; k < deg; k++)
            {
                if (graph->getNeighbour(a, k) == b)
                {
                    inAdjList = true;
                    break;
                }
            }

            // Check edge list
            bool inEdgeList = false;
            for (int e = 0; e < E; e++)
            {
                Edge edge = graph->getEdge(e);
                if (edge.from == a && edge.to == b)
                {
                    inEdgeList = true;
                    break;
                }
                if (!edge.directed && edge.from == b && edge.to == a)
                {
                    inEdgeList = true;
                    break;
                }
            }

            if (inMatrix != inAdjList || inAdjList != inEdgeList)
            {
                return false;
            }
        }
    }

    return true;
}

int Validator::degreeOf(Graph* graph, int v) const
{
    if (graph == nullptr || !graph->hasVertex(v))
    {
        return -1;
    }

    int count = 0;
    int listSize = graph->getNeighbourCount(v);
    for (int i = 0; i < listSize; i++)
    {
        int nb = graph->getNeighbour(v, i);
        if (graph->hasVertex(nb))
        {
            count++;
        }
    }
    return count;
}

int* Validator::neighboursOf(Graph* graph, int v, int& outCount) const
{
    outCount = 0;
    if (graph == nullptr || !graph->hasVertex(v))
    {
        return nullptr;
    }

    int deg = degreeOf(graph, v);
    if (deg <= 0)
    {
        return nullptr;
    }

    int* result = new int[deg];
    int listSize = graph->getNeighbourCount(v);
    int idx = 0;
    for (int i = 0; i < listSize; i++)
    {
        int nb = graph->getNeighbour(v, i);
        if (graph->hasVertex(nb))
        {
            result[idx] = nb;
            idx++;
        }
    }
    outCount = idx;
    return result;
}

bool Validator::checkAnswer(const Question& question, Graph* graph,
    int answerNumber, const int* answerSet, int answerSetCount, int answerOption) const
{
    if (graph == nullptr)
    {
        return false;
    }

    if (question.type == Q_DEGREE)
    {
        int actual = degreeOf(graph, question.vertexA);
        if (actual < 0)
        {
            return false;
        }
        return answerNumber == actual;
    }
    else if (question.type == Q_NEIGHBOURS)
    {
        if (!graph->hasVertex(question.vertexA))
        {
            return false;
        }
        int trueCount = 0;
        int* trueNeighbours = neighboursOf(graph, question.vertexA, trueCount);
        bool ok = setsEqual(answerSet, answerSetCount, trueNeighbours, trueCount);
        delete[] trueNeighbours;
        trueNeighbours = nullptr;
        return ok;
    }
    else if (question.type == Q_MATRIX)
    {
        if (!graph->hasVertex(question.row) || !graph->hasVertex(question.col))
        {
            return false;
        }
        int actual = matrixEntryFromAdjList(graph, question.row, question.col);
        return answerNumber == actual;
    }
    else if (question.type == Q_CHOICE)
    {
        if (question.optionCount <= 0)
        {
            return false;
        }
        if (answerOption < 0 || answerOption >= question.optionCount)
        {
            return false;
        }
        return answerOption == question.expectedOption;
    }

    return false;
}

bool Validator::matchesExpected(const Question& question, Graph* graph) const
{
    if (graph == nullptr)
    {
        return false;
    }

    if (question.type == Q_DEGREE)
    {
        return checkAnswer(question, graph, question.expectedNumber, nullptr, 0, -1);
    }
    else if (question.type == Q_NEIGHBOURS)
    {
        return checkAnswer(question, graph, -1, question.expectedSet, question.expectedSetCount, -1);
    }
    else if (question.type == Q_MATRIX)
    {
        return checkAnswer(question, graph, question.expectedNumber, nullptr, 0, -1);
    }
    else if (question.type == Q_CHOICE)
    {
        return checkAnswer(question, graph, -1, nullptr, 0, question.expectedOption);
    }

    return false;
}

bool Validator::validateLevel(LevelData* levelData) const
{
    string reason = "";
    return validateLevel(levelData, reason);
}

bool Validator::validateLevel(LevelData* levelData, string& errorReason) const
{
    errorReason = "";

    if (levelData == nullptr)
    {
        errorReason = "Level data is null.";
        cout << "Validation failed: " << errorReason << endl;
        return false;
    }

    Graph* graph = levelData->getGraph();
    if (graph == nullptr || graph->getVertexCount() <= 0)
    {
        errorReason = "Graph is missing or has no vertices.";
        cout << "Validation failed: " << errorReason << endl;
        return false;
    }

    if (!representationsAgree(graph))
    {
        errorReason = "Adjacency matrix, adjacency list, and edge list do not agree.";
        cout << "Validation failed: " << errorReason << endl;
        return false;
    }

    int qCount = levelData->getQuestionCount();
    if (qCount <= 0)
    {
        errorReason = "Level contains no questions.";
        cout << "Validation failed: " << errorReason << endl;
        return false;
    }

    for (int i = 0; i < qCount; i++)
    {
        const Question& q = levelData->getQuestion(i);
        if (!matchesExpected(q, graph))
        {
            errorReason = "Question " + to_string(i + 1) + " expected answer does not match the graph.";
            cout << "Validation failed: " << errorReason << endl;
            return false;
        }
    }

    return true;
}

string Validator::getReferenceAnswer(const Question& question, Graph* graph) const
{
    if (graph == nullptr)
    {
        return "";
    }

    if (question.type == Q_DEGREE)
    {
        return to_string(degreeOf(graph, question.vertexA));
    }
    else if (question.type == Q_NEIGHBOURS)
    {
        int count = 0;
        int* nbs = neighboursOf(graph, question.vertexA, count);
        if (count == 0 || nbs == nullptr)
        {
            delete[] nbs;
            return "None";
        }
        string out = "";
        for (int i = 0; i < count; i++)
        {
            if (i > 0)
            {
                out += ", ";
            }
            Vertex v = graph->getVertex(nbs[i]);
            out += to_string(v.id) + " (" + v.label + ")";
        }
        delete[] nbs;
        nbs = nullptr;
        return out;
    }
    else if (question.type == Q_MATRIX)
    {
        return to_string(matrixEntryFromAdjList(graph, question.row, question.col));
    }
    else if (question.type == Q_CHOICE)
    {
        if (question.options != nullptr && question.expectedOption >= 0 && question.expectedOption < question.optionCount)
        {
            return question.options[question.expectedOption];
        }
    }
    return "";
}

string Validator::getExplanation(const Question& question, Graph* graph) const
{
    if (graph == nullptr)
    {
        return "";
    }

    if (question.type == Q_DEGREE)
    {
        Vertex v = graph->getVertex(question.vertexA);
        int deg = degreeOf(graph, question.vertexA);
        return v.label + " has " + to_string(deg) + " incident street(s) in its adjacency list.";
    }
    else if (question.type == Q_NEIGHBOURS)
    {
        Vertex v = graph->getVertex(question.vertexA);
        int deg = degreeOf(graph, question.vertexA);
        return v.label + " connects directly to " + to_string(deg) + " district(s): " + getReferenceAnswer(question, graph) + ".";
    }
    else if (question.type == Q_MATRIX)
    {
        Vertex r = graph->getVertex(question.row);
        Vertex c = graph->getVertex(question.col);
        int val = matrixEntryFromAdjList(graph, question.row, question.col);
        if (val == 1)
        {
            return "matrix[" + to_string(r.id) + "][" + to_string(c.id) + "] = 1 because a direct street links " + r.label + " and " + c.label + ".";
        }
        return "matrix[" + to_string(r.id) + "][" + to_string(c.id) + "] = 0 because there is no direct street between " + r.label + " and " + c.label + ".";
    }
    else if (question.type == Q_CHOICE)
    {
        return "An adjacency matrix checks matrix[u][v] directly in O(1) time.";
    }
    return "";
}
