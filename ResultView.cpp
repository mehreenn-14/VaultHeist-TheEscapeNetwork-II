#include "ResultView.h"
#include "Validator.h"
#include "GraphAlgorithms.h"
#include "StepLog.h"
#include "kruskalandunionfind.h"
#include "prim.h"
#include "kahns_algorithm.h"
#include "Bipartite_check.h"
#include <cmath>
using namespace std;

void ResultView::initializeEmpty()
{
    font = nullptr;
    windowW = 1280.0f;
    windowH = 720.0f;
    won = false;
    stars = 0;
    mistakes = 0;
    heat = 0;
    maxHeat = 3;
    levelTitle = "";
    questionLines = nullptr;
    refLines = nullptr;
    expLines = nullptr;
    lineCount = 0;
    buttons = nullptr;
    buttonTexts = nullptr;
    buttonLabels = nullptr;
    buttonEnabled = nullptr;
    buttonCount = 0;
    hoveredButton = -1;
}

void ResultView::clearMemory()
{
    delete[] questionLines;
    questionLines = nullptr;

    delete[] refLines;
    refLines = nullptr;

    delete[] expLines;
    expLines = nullptr;
    lineCount = 0;

    delete[] buttons;
    buttons = nullptr;

    delete[] buttonTexts;
    buttonTexts = nullptr;

    delete[] buttonLabels;
    buttonLabels = nullptr;

    delete[] buttonEnabled;
    buttonEnabled = nullptr;
    buttonCount = 0;
}

void ResultView::allocateButtons()
{
    delete[] buttons;
    delete[] buttonTexts;
    delete[] buttonLabels;
    delete[] buttonEnabled;

    buttonCount = 3;
    buttons = new sf::RectangleShape[buttonCount];
    buttonTexts = new sf::Text[buttonCount];
    buttonLabels = new string[buttonCount];
    buttonEnabled = new bool[buttonCount];

    buttonLabels[0] = "RETRY";
    buttonLabels[1] = "BACK TO MAP";
    buttonLabels[2] = "NEXT LEVEL (LOCKED)";

    buttonEnabled[0] = true;
    buttonEnabled[1] = true;
    buttonEnabled[2] = false;
}

void ResultView::copyFrom(const ResultView& other)
{
    font = other.font;
    windowW = other.windowW;
    windowH = other.windowH;
    won = other.won;
    stars = other.stars;
    mistakes = other.mistakes;
    heat = other.heat;
    maxHeat = other.maxHeat;
    levelTitle = other.levelTitle;
    hoveredButton = other.hoveredButton;

    if (other.lineCount > 0 && other.questionLines != nullptr && other.refLines != nullptr && other.expLines != nullptr)
    {
        lineCount = other.lineCount;
        questionLines = new string[lineCount];
        refLines = new string[lineCount];
        expLines = new string[lineCount];
        for (int i = 0; i < lineCount; i++)
        {
            questionLines[i] = other.questionLines[i];
            refLines[i] = other.refLines[i];
            expLines[i] = other.expLines[i];
        }
    }

    allocateButtons();
    layoutButtons();
}

ResultView& ResultView::operator=(const ResultView& other)
{
    if (this == &other)
    {
        return *this;
    }
    clearMemory();
    copyFrom(other);
    return *this;
}

ResultView::~ResultView()
{
    clearMemory();
}

void ResultView::centerText(sf::Text& text, float x, float y) const
{
    sf::FloatRect bounds = text.getLocalBounds();
    text.setOrigin(bounds.left + bounds.width / 2.0f, bounds.top + bounds.height / 2.0f);
    text.setPosition(x, y);
}

void ResultView::drawSummaryLine(sf::RenderWindow& window, string text, float x, float y, float maxW, unsigned int baseSize, sf::Color color) const
{
    if (font == nullptr || text == "")
    {
        return;
    }
    sf::Text lTxt;
    lTxt.setFont(*font);
    lTxt.setString(text);
    lTxt.setCharacterSize(baseSize);
    lTxt.setLetterSpacing(1.0f);
    lTxt.setFillColor(color);

    sf::FloatRect lb = lTxt.getLocalBounds();
    if (lb.width > maxW && lb.width > 1.0f)
    {
        unsigned int shrunk = (unsigned int)((float)baseSize * (maxW / lb.width));
        if (shrunk < 10) shrunk = 10;
        lTxt.setCharacterSize(shrunk);
        lb = lTxt.getLocalBounds();
    }
    lTxt.setOrigin(lb.left, lb.top + lb.height / 2.0f);
    lTxt.setPosition(x, y);
    window.draw(lTxt);
}

// draw big gold or empty star on result card
void ResultView::drawStarShape(sf::RenderWindow& window, float cx, float cy, float outerR, bool filled) const
{
    sf::ConvexShape star(10);
    float innerR = outerR * 0.44f;
    float pi = 3.14159265f;

    for (int i = 0; i < 10; i++)
    {
        float r = (i % 2 == 0) ? outerR : innerR;
        float angle = -pi / 2.0f + (float)i * (pi / 5.0f);
        star.setPoint(i, sf::Vector2f(cx + r * cos(angle), cy + r * sin(angle)));
    }

    if (filled)
    {
        star.setFillColor(sf::Color(250, 205, 60));
        star.setOutlineThickness(2.0f);
        star.setOutlineColor(sf::Color(255, 240, 175));
    }
    else
    {
        star.setFillColor(sf::Color(36, 30, 34));
        star.setOutlineThickness(1.6f);
        star.setOutlineColor(sf::Color(115, 108, 108));
    }
    window.draw(star);
}

// position retry, back to map, and next level buttons
void ResultView::layoutButtons()
{
    if (buttons == nullptr || buttonTexts == nullptr || buttonCount <= 0)
    {
        return;
    }

    float cardW = windowW * 0.82f;
    float cardH = windowH * 0.90f;
    float cardX = (windowW - cardW) / 2.0f;
    float cardY = (windowH - cardH) / 2.0f;

    float btnGap = cardW * 0.03f;
    float btnW = (cardW * 0.84f - 2.0f * btnGap) / 3.0f;
    float btnH = cardH * 0.072f;
    if (btnH < 36.0f) btnH = 36.0f;
    if (btnH > 48.0f) btnH = 48.0f;

    float startX = cardX + cardW * 0.08f;
    float btnY = cardY + cardH - btnH - cardH * 0.025f;

    for (int i = 0; i < buttonCount; i++)
    {
        float bx = startX + (float)i * (btnW + btnGap);
        buttons[i].setSize(sf::Vector2f(btnW, btnH));
        buttons[i].setPosition(bx, btnY);

        if (font != nullptr)
        {
            buttonTexts[i].setFont(*font);
            buttonTexts[i].setString(buttonLabels[i]);
            unsigned int tSize = (unsigned int)(btnH * 0.50f);
            if (tSize < 15) tSize = 15;
            if (tSize > 24) tSize = 24;
            buttonTexts[i].setCharacterSize(tSize);
            buttonTexts[i].setLetterSpacing(2.5f);
            centerText(buttonTexts[i], bx + btnW / 2.0f, btnY + btnH / 2.0f);
        }
    }
}

void ResultView::setFont(const sf::Font* newFont)
{
    font = newFont;
    layoutButtons();
}

void ResultView::setWindowSize(float newW, float newH)
{
    windowW = newW;
    windowH = newH;
    layoutButtons();
}

void ResultView::setNextLevelAvailable(bool available)
{
    if (buttonLabels == nullptr || buttonEnabled == nullptr || buttonCount < 3)
    {
        return;
    }
    buttonEnabled[2] = available;
    buttonLabels[2] = available ? "NEXT LEVEL" : "NEXT LEVEL (LOCKED)";
    layoutButtons();
}

// build stats and answer review lines for level 1.1 result card
void ResultView::populate(const Level1_1* logic)
{
    delete[] questionLines;
    questionLines = nullptr;
    delete[] refLines;
    refLines = nullptr;
    delete[] expLines;
    expLines = nullptr;
    lineCount = 0;
    hoveredButton = -1;

    if (logic == nullptr || logic->getData() == nullptr)
    {
        return;
    }

    LevelData* data = logic->getData();
    Graph* graph = data->getGraph();

    won = (logic->getStatus() == STATUS_WON);
    stars = logic->getStars();
    mistakes = logic->getMistakes();
    heat = logic->getHeat();
    maxHeat = logic->getMaxHeat();
    levelTitle = "LEVEL " + data->getId() + " - " + data->getTitle();

    int qCount = data->getQuestionCount();
    if (qCount > 0 && graph != nullptr)
    {
        lineCount = qCount;
        questionLines = new string[lineCount];
        refLines = new string[lineCount];
        expLines = new string[lineCount];

        Validator validator;
        for (int i = 0; i < lineCount; i++)
        {
            const Question& q = data->getQuestion(i);
            string ans = validator.getReferenceAnswer(q, graph);
            string exp = validator.getExplanation(q, graph);
            questionLines[i] = "Question " + to_string(i + 1) + ": " + q.text;
            refLines[i] = "Correct answer: " + ans;
            expLines[i] = "Why: " + exp;
        }
    }

    layoutButtons();
}

// build stats and answer review lines for level 1.2 result card
void ResultView::populate(const Level1_2* logic12)
{
    delete[] questionLines;
    questionLines = nullptr;
    delete[] refLines;
    refLines = nullptr;
    delete[] expLines;
    expLines = nullptr;
    lineCount = 0;
    hoveredButton = -1;

    if (logic12 == nullptr || logic12->getData() == nullptr || logic12->getData()->getGraph() == nullptr)
    {
        return;
    }

    LevelData* data = logic12->getData();
    Graph* graph = data->getGraph();
    int V = graph->getVertexCount();
    int E = graph->getEdgeCount();
    int startV = logic12->getStartVertex();

    won = (logic12->getStatus() == STATUS_WON);
    stars = logic12->getStars();
    mistakes = logic12->getMistakes();
    heat = logic12->getHeat();
    maxHeat = logic12->getMaxHeat();
    levelTitle = "LEVEL " + data->getId() + " - " + data->getTitle();

    // Recompute reference results independently to compare and verify
    GraphAlgorithms algos;
    Validator validator;

    int* refBfsOrder = nullptr;
    int refBfsCount = 0;
    int* refBfsParent = nullptr;
    algos.bfs(graph, startV, refBfsOrder, refBfsCount, refBfsParent);

    int* refDfsOrder = nullptr;
    int refDfsCount = 0;
    int* refDfsParent = nullptr;
    algos.startDfs(graph, startV, refDfsOrder, refDfsCount, refDfsParent);

    int* refCompId = nullptr;
    int refCompCount = algos.findConnectedComponents(graph, refCompId);

    bool actualHasCycle = algos.hasCycle(graph);

    // Validate player-produced BFS and DFS traversals against invariants and reference results
    bool bfsValid = false;
    if (logic12->isBfsCompleted())
    {
        const int* pOrder = logic12->getCompletedBfsOrder();
        int pCount = logic12->getCompletedBfsOrderCount();
        const int* pParent = logic12->getCompletedBfsParent();
        bool invOk = validator.validateTraversal(graph, startV, pOrder, pCount, pParent);
        bool eqOk = (pCount == refBfsCount);
        for (int i = 0; eqOk && i < pCount; i++)
        {
            if (pOrder[i] != refBfsOrder[i]) eqOk = false;
        }
        for (int i = 0; eqOk && i < V; i++)
        {
            if (pParent[i] != refBfsParent[i]) eqOk = false;
        }
        bfsValid = invOk && eqOk;
    }

    bool dfsValid = false;
    if (logic12->isDfsCompleted())
    {
        const int* pOrder = logic12->getCompletedDfsOrder();
        int pCount = logic12->getCompletedDfsOrderCount();
        const int* pParent = logic12->getCompletedDfsParent();
        bool invOk = validator.validateTraversal(graph, startV, pOrder, pCount, pParent);
        bool eqOk = (pCount == refDfsCount);
        for (int i = 0; eqOk && i < pCount; i++)
        {
            if (pOrder[i] != refDfsOrder[i]) eqOk = false;
        }
        for (int i = 0; eqOk && i < V; i++)
        {
            if (pParent[i] != refDfsParent[i]) eqOk = false;
        }
        dfsValid = invOk && eqOk;
    }

    bool compValid = validator.validateComponents(graph, refCompId) &&
        (logic12->getFoundComponentCount() == logic12->getTotalComponentCount());

    bool cycleValid = false;
    if (logic12->isCycleAnswered() && logic12->getCycleAnswerYes() == actualHasCycle)
    {
        if (!actualHasCycle)
        {
            cycleValid = true;
        }
        else if (logic12->getAcceptedCycleEdge() >= 0 &&
            validator.isEdgeOnCycle(graph, logic12->getAcceptedCycleEdge()))
        {
            cycleValid = true;
        }
    }

    // Build readable text for BFS order & parents (show player result if completed, else reference)
    const int* showBfsOrder = logic12->isBfsCompleted() ? logic12->getCompletedBfsOrder() : refBfsOrder;
    int showBfsCount = logic12->isBfsCompleted() ? logic12->getCompletedBfsOrderCount() : refBfsCount;
    const int* showBfsParent = logic12->isBfsCompleted() ? logic12->getCompletedBfsParent() : refBfsParent;

    string bfsOrderStr = "";
    string bfsParentStr = "";
    for (int i = 0; i < showBfsCount; i++)
    {
        int v = showBfsOrder[i];
        if (i > 0)
        {
            bfsOrderStr += " -> ";
            bfsParentStr += ", ";
        }
        bfsOrderStr += graph->getVertex(v).label + " (" + to_string(v) + ")";
        int p = showBfsParent[v];
        if (p < 0)
        {
            bfsParentStr += graph->getVertex(v).label + ": start";
        }
        else
        {
            bfsParentStr += graph->getVertex(v).label + " <- " + graph->getVertex(p).label;
        }
    }

    const int* showDfsOrder = logic12->isDfsCompleted() ? logic12->getCompletedDfsOrder() : refDfsOrder;
    int showDfsCount = logic12->isDfsCompleted() ? logic12->getCompletedDfsOrderCount() : refDfsCount;
    const int* showDfsParent = logic12->isDfsCompleted() ? logic12->getCompletedDfsParent() : refDfsParent;

    string dfsOrderStr = "";
    string dfsParentStr = "";
    for (int i = 0; i < showDfsCount; i++)
    {
        int v = showDfsOrder[i];
        if (i > 0)
        {
            dfsOrderStr += " -> ";
            dfsParentStr += ", ";
        }
        dfsOrderStr += graph->getVertex(v).label + " (" + to_string(v) + ")";
        int p = showDfsParent[v];
        if (p < 0)
        {
            dfsParentStr += graph->getVertex(v).label + ": start";
        }
        else
        {
            dfsParentStr += graph->getVertex(v).label + " <- " + graph->getVertex(p).label;
        }
    }

    // Build readable text for connected components
    string compStr = "";
    for (int c = 0; c < refCompCount; c++)
    {
        if (c > 0) compStr += "   |   ";
        compStr += "Group " + to_string(c + 1) + ": ";
        bool firstInComp = true;
        for (int v = 0; v < V; v++)
        {
            if (refCompId[v] == c)
            {
                if (!firstInComp) compStr += ", ";
                compStr += graph->getVertex(v).label + " (" + to_string(v) + ")";
                firstInComp = false;
            }
        }
    }

    string cycleEdgeStr = "None selected";
    int accEdge = logic12->getAcceptedCycleEdge();
    if (accEdge >= 0 && accEdge < E)
    {
        Edge ce = graph->getEdge(accEdge);
        cycleEdgeStr = graph->getVertex(ce.from).label + " (" + to_string(ce.from) + ") - " +
            graph->getVertex(ce.to).label + " (" + to_string(ce.to) + ")";
    }

    lineCount = 6;
    questionLines = new string[lineCount];
    refLines = new string[lineCount];
    expLines = new string[lineCount];

    questionLines[0] = "Start vertex: " + graph->getVertex(startV).label + " (" + to_string(startV) + ")";
    refLines[0] = "Network: " + to_string(V) + " districts, " + to_string(E) + " undirected streets";
    expLines[0] = logic12->wasHelpUsed()
        ? "Note: RUN was used, so the best rating for this attempt is capped at 1 star."
        : "Completed without RUN (full star rating available based on mistakes).";

    questionLines[1] = "BFS Traversal (level by level from " + graph->getVertex(startV).label + "):";
    refLines[1] = "Order: " + bfsOrderStr;
    expLines[1] = "Parents: " + bfsParentStr;

    questionLines[2] = "DFS Traversal (depth-first from " + graph->getVertex(startV).label + "):";
    refLines[2] = "Order: " + dfsOrderStr;
    expLines[2] = "Parents: " + dfsParentStr;

    questionLines[3] = "Connected Components (" + to_string(refCompCount) + " separate groups):";
    refLines[3] = compStr;
    expLines[3] = "Groups found: " + to_string(logic12->getFoundComponentCount()) + " of " + to_string(logic12->getTotalComponentCount()) + ".";

    questionLines[4] = "Undirected Cycle Detection:";
    refLines[4] = "Graph has a cycle: " + string(actualHasCycle ? "YES" : "NO") + "   |   Cycle street found: " + cycleEdgeStr;
    expLines[4] = "Why: Removing a street on a cycle still leaves an alternate path between its two districts.";

    questionLines[5] = "Execution Evidence Validation:";
    refLines[5] = "Validation: BFS " + string(bfsValid ? "valid" : "not completed") +
        " / DFS " + string(dfsValid ? "valid" : "not completed") +
        " / Components " + string(compValid ? "valid" : "not completed") +
        " / Cycle " + string(cycleValid ? "valid" : "not completed");
    expLines[5] = won
        ? "All traversal, component, and cycle checks were verified independently from the graph."
        : "Retry the mission to complete every phase and pass all validation checks.";

    delete[] refBfsOrder;
    delete[] refBfsParent;
    delete[] refDfsOrder;
    delete[] refDfsParent;
    delete[] refCompId;

    layoutButtons();
}

// build stats and answer review lines for level 2.1 result card
void ResultView::populate(const Level2_1* logic21)
{
    delete[] questionLines;
    questionLines = nullptr;
    delete[] refLines;
    refLines = nullptr;
    delete[] expLines;
    expLines = nullptr;
    lineCount = 0;
    hoveredButton = -1;

    if (logic21 == nullptr || logic21->getData() == nullptr || logic21->getData()->getGraph() == nullptr)
    {
        return;
    }

    LevelData* data = logic21->getData();
    Graph* graph = data->getGraph();
    int V = graph->getVertexCount();
    int src = logic21->getSource();
    int tgt = logic21->getTarget();

    won = (logic21->getStatus() == STATUS_WON);
    stars = logic21->getStars();
    mistakes = logic21->getMistakes();
    heat = logic21->getHeat();
    maxHeat = logic21->getMaxHeat();
    levelTitle = "LEVEL " + data->getId() + " - " + data->getTitle();

    Validator validator;
    GraphAlgorithms algos;

    int* refDist = new int[V];
    int* refPrev = new int[V];
    bool ranRef = algos.dijkstra(graph, src, refDist, refPrev);

    bool distValid = false;
    if (logic21->getPhase() == PHASE_ROUTE || won)
    {
        distValid = validator.validateDijkstraResult(graph, src, logic21->getDistArray(), logic21->getPreviousArray());
    }
    else if (ranRef)
    {
        distValid = validator.validateDijkstraResult(graph, src, refDist, refPrev);
    }

    bool routeValid = false;
    if (logic21->getRouteLength() > 0 && ranRef)
    {
        routeValid = validator.validateRoute(graph, src, logic21->getPlayerRoute(),
            logic21->getRouteLength(), logic21->getRouteCost(), tgt, refDist);
    }

    // Build readable route strings
    string playerRouteStr = "";
    const int* pRoute = logic21->getPlayerRoute();
    int pLen = logic21->getRouteLength();
    for (int i = 0; i < pLen; i++)
    {
        if (i > 0) playerRouteStr += " -> ";
        playerRouteStr += graph->getVertex(pRoute[i]).label + " (" + to_string(pRoute[i]) + ")";
    }

    string optRouteStr = "";
    const int* optPath = data->getExpectedOptimalPath();
    int optLen = data->getExpectedOptimalPathCount();
    for (int i = 0; i < optLen; i++)
    {
        if (i > 0) optRouteStr += " -> ";
        optRouteStr += graph->getVertex(optPath[i]).label + " (" + to_string(optPath[i]) + ")";
    }

    // Build final Dijkstra distance table split cleanly into two lines
    const int* showDist = (logic21->getPhase() == PHASE_ROUTE || won) ? logic21->getDistArray() : refDist;
    const int* showPrev = (logic21->getPhase() == PHASE_ROUTE || won) ? logic21->getPreviousArray() : refPrev;
    int half = (V + 1) / 2;
    string tablePart1 = "";
    string tablePart2 = "";

    for (int v = 0; v < V; v++)
    {
        string entry = to_string(v) + " " + graph->getVertex(v).label + ": ";
        if (showDist[v] == INF)
        {
            entry += "INF (-)";
        }
        else
        {
            entry += to_string(showDist[v]) + " (from " + (showPrev[v] < 0 ? "-" : to_string(showPrev[v])) + ")";
        }

        if (v < half)
        {
            if (tablePart1 != "") tablePart1 += "  |  ";
            tablePart1 += entry;
        }
        else
        {
            if (tablePart2 != "") tablePart2 += "  |  ";
            tablePart2 += entry;
        }
    }

    int optCost = logic21->getOptimalCost();
    int rCost = logic21->getRouteCost();

    lineCount = 4;
    questionLines = new string[lineCount];
    refLines = new string[lineCount];
    expLines = new string[lineCount];

    questionLines[0] = "Escape Route Cost vs Optimal Shortest Path:";
    refLines[0] = "Your route cost: " + to_string(rCost) + "   |   Optimal cost: " + to_string(optCost) +
        "   |   Heat used: " + to_string(heat) + " / " + to_string(maxHeat);
    expLines[0] = logic21->wasHelpUsed()
        ? "RUN was used during Dijkstra, so the best rating for this attempt is capped at 1 star."
        : "3 stars: cost " + to_string(optCost) + " & 0 mistakes   |   2 stars: cost <= " + to_string((optCost * 5) / 4) + " & <= 1 mistake.";

    questionLines[1] = "Escape Route Taken (" + graph->getVertex(src).label + " to " + graph->getVertex(tgt).label + "):";
    refLines[1] = "Your route: " + playerRouteStr;
    expLines[1] = "Optimal route: " + optRouteStr;

    questionLines[2] = "Final Dijkstra Distance Table (dist and From vertex):";
    refLines[2] = tablePart1;
    expLines[2] = tablePart2;

    questionLines[3] = "Execution Evidence Validation:";
    refLines[3] = "Validation: distances " + string(distValid ? "valid" : "INVALID") +
        " / route " + string(routeValid ? "valid" : "INVALID");
    expLines[3] = won
        ? "Dijkstra distances and the driven route both passed independent validation checks."
        : "Heat budget was exhausted before escaping to Airfield. Press RETRY to try again.";

    delete[] refDist;
    delete[] refPrev;

    layoutButtons();
}

// build stats and answer review lines for level 2.2 result card
void ResultView::populate(const Level2_2* logic22)
{
    delete[] questionLines;
    questionLines = nullptr;
    delete[] refLines;
    refLines = nullptr;
    delete[] expLines;
    expLines = nullptr;
    lineCount = 0;
    hoveredButton = -1;

    if (logic22 == nullptr || logic22->getRoundAData() == nullptr || logic22->getRoundAData()->getGraph() == nullptr)
    {
        return;
    }

    LevelData* dataA = logic22->getRoundAData();
    LevelData* dataB = logic22->getRoundBData();
    Graph* graphA = dataA->getGraph();
    int vA = graphA->getVertexCount();

    won = (logic22->getStatus() == STATUS_WON);
    stars = logic22->getStars();
    mistakes = logic22->getMistakes();
    heat = logic22->getHeat();
    maxHeat = logic22->getMaxHeat();
    levelTitle = "LEVEL " + dataA->getId() + " - " + dataA->getTitle();

    GraphAlgorithms algos;
    Validator validator;

    int* refDistA = new int[vA];
    int* refPrevA = new int[vA];
    bool refNegA = algos.bellmanFord(graphA, dataA->getSource(), refDistA, refPrevA);
    bool roundAValid = false;
    if (logic22->isRoundACompleted() && logic22->getRoundAFinalDist() != nullptr)
    {
        roundAValid = validator.validateBellmanFordResult(graphA, dataA->getSource(), logic22->getRoundAFinalDist(), refNegA);
    }
    else
    {
        roundAValid = validator.validateBellmanFordResult(graphA, dataA->getSource(), refDistA, refNegA);
    }

    bool roundBValid = false;
    bool refNegB = true;
    if (dataB != nullptr && dataB->getGraph() != nullptr)
    {
        Graph* graphB = dataB->getGraph();
        int vB = graphB->getVertexCount();
        int* refDistB = new int[vB];
        int* refPrevB = new int[vB];
        refNegB = algos.bellmanFord(graphB, dataB->getSource(), refDistB, refPrevB);
        roundBValid = validator.validateBellmanFordResult(graphB, dataB->getSource(), refDistB, refNegB);
        delete[] refDistB;
        delete[] refPrevB;
    }

    // Build final distance table string for Round A
    const int* showDistA = (logic22->isRoundACompleted() && logic22->getRoundAFinalDist() != nullptr)
        ? logic22->getRoundAFinalDist() : refDistA;
    const int* showPrevA = (logic22->isRoundACompleted() && logic22->getRoundAFinalPrev() != nullptr)
        ? logic22->getRoundAFinalPrev() : refPrevA;

    string distAStr = "";
    for (int v = 0; v < vA; v++)
    {
        if (v > 0) distAStr += "   |   ";
        distAStr += to_string(v) + " " + graphA->getVertex(v).label + ": ";
        if (showDistA[v] == INF)
        {
            distAStr += "INF (-)";
        }
        else
        {
            distAStr += to_string(showDistA[v]) + " (from " + (showPrevA[v] < 0 ? "-" : to_string(showPrevA[v])) + ")";
        }
    }

    lineCount = 4;
    questionLines = new string[lineCount];
    refLines = new string[lineCount];
    expLines = new string[lineCount];

    questionLines[0] = "Bellman-Ford Mission Summary (Two Rounds):";
    refLines[0] = "Mistakes: " + to_string(mistakes) + "   |   Heat: " + to_string(heat) + " / " + to_string(maxHeat) +
        "   |   Stars: " + to_string(stars) + " / 3";
    expLines[0] = logic22->wasHelpUsed()
        ? "RUN was used, so the best rating for this attempt is capped at 1 star."
        : "Heat is charged only from mistakes (fixed penalty per wrong RELAX/SKIP or YES/NO).";

    questionLines[1] = "Round A Final Distance Table (Negative Rebate, No Cycle):";
    refLines[1] = distAStr;
    expLines[1] = "Harbour -> Market (-2 rebate) improves Market from 5 to 2; pass 2 then relaxes Market -> Rail Yard to 5.";

    questionLines[2] = "Round Verdicts:";
    refLines[2] = "Round A: " + string(refNegA ? "negative cycle found" : "no negative cycle") +
        "   |   Round B: " + string(refNegB ? "negative cycle found" : "no negative cycle");
    expLines[2] = "In Round B, Harbour -> Market -> Rail Yard -> Harbour totals 2 - 4 + 1 = -1, so pass 4 still relaxes.";

    questionLines[3] = "Execution Evidence Validation:";
    refLines[3] = "Validation: Round A " + string(roundAValid ? "valid" : "INVALID") +
        " / Round B " + string(roundBValid ? "valid" : "INVALID");
    expLines[3] = won
        ? "Both rounds were verified independently from the graphs using Bellman-Ford optimality checks."
        : "Heat budget was exhausted before completing both rounds. Press RETRY to try again.";

    delete[] refDistA;
    delete[] refPrevA;

    layoutButtons();
}

// build stats and answer review lines for level 5.1 result card
void ResultView::populate(const Level5_1* logic51)
{
    delete[] questionLines;
    questionLines = nullptr;
    delete[] refLines;
    refLines = nullptr;
    delete[] expLines;
    expLines = nullptr;
    lineCount = 0;
    hoveredButton = -1;

    if (logic51 == nullptr || logic51->getData() == nullptr || logic51->getData()->getGraph() == nullptr)
    {
        return;
    }

    LevelData* data = logic51->getData();
    Graph* graph = data->getGraph();
    int V = graph->getVertexCount();
    int E = graph->getEdgeCount();

    won = (logic51->getStatus() == STATUS_WON);
    stars = logic51->getStars();
    mistakes = logic51->getMistakes();
    heat = logic51->getHeat();
    maxHeat = logic51->getMaxHeat();
    levelTitle = "LEVEL " + data->getId() + " - " + data->getTitle();

    GraphAlgorithms algos;
    Validator validator;
    CutResult refCut(V, E);
    algos.findCutPoints(graph, refCut);
    bool cutValid = validator.checkCutPoints(graph, refCut);

    // Collect bridges and build Validator removal-evidence sentences
    string bridgeNames = "";
    string bridgeEv1 = "";
    string bridgeEv2 = "";
    int bridgeTotal = 0;
    for (int e = 0; e < E; e++)
    {
        if (refCut.getIsBridge(e))
        {
            bridgeTotal++;
        }
    }

    int bridgeSeen = 0;
    int bridgeHalf = (bridgeTotal + 1) / 2;
    for (int e = 0; e < E; e++)
    {
        if (refCut.getIsBridge(e))
        {
            Edge ed = graph->getEdge(e);
            string pairName = graph->getVertex(ed.from).label + " - " + graph->getVertex(ed.to).label;
            int groups = validator.countWithoutEdge(graph, e);
            string sent = "Removing " + pairName + " splits the city into " + to_string(groups) + " groups.";

            if (bridgeNames != "")
            {
                bridgeNames += ", ";
            }
            bridgeNames += pairName;

            if (bridgeSeen < bridgeHalf)
            {
                if (bridgeEv1 != "") bridgeEv1 += "  |  ";
                bridgeEv1 += sent;
            }
            else
            {
                if (bridgeEv2 != "") bridgeEv2 += "  |  ";
                bridgeEv2 += sent;
            }
            bridgeSeen++;
        }
    }
    if (bridgeNames == "")
    {
        bridgeNames = "None";
        bridgeEv1 = "No single street splits the city when closed.";
    }

    // Collect cut vertices (weak points) and build Validator removal-evidence sentences
    string cutNames = "";
    string cutEv1 = "";
    string cutEv2 = "";
    int cutTotal = 0;
    for (int v = 0; v < V; v++)
    {
        if (refCut.getIsCutVertex(v))
        {
            cutTotal++;
        }
    }

    int cutSeen = 0;
    int cutHalf = (cutTotal + 1) / 2;
    for (int v = 0; v < V; v++)
    {
        if (refCut.getIsCutVertex(v))
        {
            string name = graph->getVertex(v).label;
            int groups = validator.countWithoutVertex(graph, v);
            string sent = "Removing " + name + " splits the city into " + to_string(groups) + " groups.";

            if (cutNames != "")
            {
                cutNames += ", ";
            }
            cutNames += name;

            if (cutSeen < cutHalf)
            {
                if (cutEv1 != "") cutEv1 += "  |  ";
                cutEv1 += sent;
            }
            else
            {
                if (cutEv2 != "") cutEv2 += "  |  ";
                cutEv2 += sent;
            }
            cutSeen++;
        }
    }
    if (cutNames == "")
    {
        cutNames = "None";
        cutEv1 = "No single district splits the city when closed.";
    }

    // Build disc/low summary string
    string discLowStr = "";
    for (int v = 0; v < V; v++)
    {
        if (v > 0) discLowStr += "  |  ";
        discLowStr += to_string(v) + ":" + to_string(refCut.getDisc(v)) + "/" + to_string(refCut.getLow(v));
    }

    lineCount = 4;
    questionLines = new string[lineCount];
    refLines = new string[lineCount];
    expLines = new string[lineCount];

    questionLines[0] = "Bridges Found (" + to_string(bridgeTotal) + "): " + bridgeNames;
    refLines[0] = bridgeEv1;
    expLines[0] = (bridgeEv2 != "") ? bridgeEv2 : "Bridge rule: street (u, v) is a bridge when low[v] > disc[u].";

    questionLines[1] = "Weak Points Found (" + to_string(cutTotal) + "): " + cutNames;
    refLines[1] = cutEv1;
    expLines[1] = (cutEv2 != "") ? cutEv2 : "Weak-point rule: district u is a weak point when a child v has low[v] >= disc[u].";

    questionLines[2] = "DFS Discovery and Low-Link Values (id: disc/low):";
    refLines[2] = discLowStr;
    expLines[2] = "Starting district " + graph->getVertex(data->getStart()).label + " has only 1 DFS child, so it is not a weak point.";

    questionLines[3] = "Execution Evidence Validation:";
    refLines[3] = "Validation: removal check " + string(cutValid ? "valid" : "INVALID") +
        "   |   Mistakes: " + to_string(mistakes) + "   |   Stars: " + to_string(stars) + " / 3";
    expLines[3] = won
        ? "Every bridge and weak point was verified independently by counting components after removal."
        : "Heat budget was exhausted. Press RETRY to try again.";

    layoutButtons();
}

// build stats and answer review lines for level 5.2 result card
void ResultView::populate(const Level5_2* logic52)
{
    delete[] questionLines;
    questionLines = nullptr;
    delete[] refLines;
    refLines = nullptr;
    delete[] expLines;
    expLines = nullptr;
    lineCount = 0;
    hoveredButton = -1;

    if (logic52 == nullptr || logic52->getData() == nullptr || logic52->getData()->getGraph() == nullptr)
    {
        return;
    }

    LevelData* data = logic52->getData();
    Graph* graph = data->getGraph();
    int V = graph->getVertexCount();
    int E = graph->getEdgeCount();
    int src = logic52->getSource();
    int snk = logic52->getSink();

    won = (logic52->getStatus() == STATUS_WON);
    stars = logic52->getStars();
    mistakes = logic52->getMistakes();
    heat = logic52->getHeat();
    maxHeat = logic52->getMaxHeat();
    levelTitle = "LEVEL " + data->getId() + " - " + data->getTitle();

    Validator validator;
    GraphAlgorithms algos;
    FlowResult checkRes(V);
    if (won)
    {
        logic52->fillFlowResult(checkRes);
    }
    else
    {
        algos.edmondsKarp(graph, src, snk, checkRes);
    }

    bool flowValid = validator.checkMaxFlow(graph, src, snk, checkRes);
    int cutCap = validator.cutValue(graph, checkRes.cutSet);

    // Format augmentation list across two lines so all steps remain readable
    int augCount = logic52->getAugCount();
    int augHalf = (augCount + 1) / 2;
    string augLine1 = "";
    string augLine2 = "";
    for (int i = 0; i < augCount; i++)
    {
        string item = "#" + to_string(i + 1) + ": " + logic52->getAugLog(i);
        if (i < augHalf)
        {
            if (augLine1 != "") augLine1 += "   |   ";
            augLine1 += item;
        }
        else
        {
            if (augLine2 != "") augLine2 += "   |   ";
            augLine2 += item;
        }
    }
    if (augLine1 == "")
    {
        augLine1 = "No augmentations pushed yet.";
    }

    // Format source-side cut vertices and crossing streets
    string sideStr = "";
    for (int v = 0; v < V; v++)
    {
        if (checkRes.isInCut(v))
        {
            if (sideStr != "") sideStr += ", ";
            sideStr += graph->getVertex(v).label + " (" + to_string(v) + ")";
        }
    }

    string crossStr = "";
    for (int e = 0; e < E; e++)
    {
        Edge ed = graph->getEdge(e);
        if (checkRes.isInCut(ed.from) && !checkRes.isInCut(ed.to))
        {
            if (crossStr != "") crossStr += ", ";
            crossStr += graph->getVertex(ed.from).label + " -> " + graph->getVertex(ed.to).label +
                " (" + to_string(ed.capacity) + ")";
        }
    }

    lineCount = 4;
    questionLines = new string[lineCount];
    refLines = new string[lineCount];
    expLines = new string[lineCount];

    questionLines[0] = "Maximum flow = " + to_string(checkRes.getMaxFlow()) +
        "   |   Minimum cut capacity = " + to_string(cutCap);
    refLines[0] = "Your pushed flow = " + to_string(logic52->getFlowValue()) +
        "   |   Mistakes: " + to_string(mistakes) + "   |   Stars: " + to_string(stars) + " / 3";
    expLines[0] = logic52->wasHelpUsed()
        ? "RUN was used during augmentation, so the best rating for this attempt is capped at 1 star."
        : "3 stars: 0 mistakes   |   2 stars: 1 mistake   |   1 star: 2+ mistakes or RUN used.";

    questionLines[1] = "Augmentations Pushed (" + to_string(augCount) + "):";
    refLines[1] = augLine1;
    expLines[1] = (augLine2 != "") ? augLine2 : "Edmonds-Karp picks a shortest augmenting path (fewest streets) at each step.";

    questionLines[2] = "Minimum Cut (Vault District Side): " + sideStr;
    refLines[2] = "Streets leaving cut: " + crossStr;
    expLines[2] = "Sum of capacities leaving the Vault District side = " + to_string(cutCap) + ".";

    questionLines[3] = "Execution Evidence Validation:";
    refLines[3] = flowValid
        ? "Capacity constraints valid / Flow conservation valid / Max-flow = min-cut"
        : "Flow validation check failed.";
    expLines[3] = won
        ? "All capacity, conservation, and max-flow = min-cut checks passed independently."
        : "Heat budget was exhausted. Press RETRY to try again.";

    layoutButtons();
}

// build stats and answer review lines for level 3.1 result card
void ResultView::populate(const KruskalGame* logic31)
{
    delete[] questionLines; questionLines = nullptr;
    delete[] refLines; refLines = nullptr;
    delete[] expLines; expLines = nullptr;
    lineCount = 0;
    hoveredButton = -1;

    if (logic31 == nullptr || logic31->getData() == nullptr || logic31->getGraph() == nullptr) return;

    LevelData* data = logic31->getData();
    const Graph* graph = logic31->getGraph();
    int V = graph->getVertexCount();
    int E = graph->getEdgeCount();

    won = (logic31->getStatus() == STATUS_WON);
    stars = logic31->getStars();
    mistakes = logic31->getMistakes();
    heat = logic31->getHeat();
    maxHeat = logic31->getMaxHeat();
    levelTitle = "LEVEL " + data->getId() + " - " + data->getTitle();

    MSTResult kRes, pRes;
    StepLog kLog, pLog;
    runKruskal(*graph, kRes, kLog);
    runPrim(*graph, 0, pRes, pLog);

    int* chosenIds = new int[E > 0 ? E : 1];
    int chosenCnt = 0;
    string chosenStr = "";
    for (int i = 0; i < E; i++)
    {
        if (logic31->isEdgeAccepted(i))
        {
            chosenIds[chosenCnt++] = i;
            Edge e = graph->getEdge(i);
            if (chosenStr != "") chosenStr += ", ";
            chosenStr += graph->getVertex(e.from).label + "-" + graph->getVertex(e.to).label + " (w=" + to_string(e.weight) + ")";
        }
    }
    if (chosenStr == "") chosenStr = "(none)";

    string refStr = "";
    for (int i = 0; i < kRes.edgeCount; i++)
    {
        Edge e = graph->getEdge(kRes.edgeIds[i]);
        if (i > 0) refStr += ", ";
        refStr += graph->getVertex(e.from).label + "-" + graph->getVertex(e.to).label + " (w=" + to_string(e.weight) + ")";
    }

    Validator validator;
    string reason = "";
    bool playerValid = validator.validateSpanningTree(const_cast<Graph*>(graph), chosenIds, chosenCnt, logic31->getTotalWeight(), reason);
    bool agrees = validator.validateMSTAgreement(kRes, pRes);
    delete[] chosenIds;

    lineCount = 4;
    questionLines = new string[lineCount];
    refLines = new string[lineCount];
    expLines = new string[lineCount];

    questionLines[0] = "Kruskal + Union-Find Mission Summary:";
    refLines[0] = "Mistakes: " + to_string(mistakes) + "   |   Heat: " + to_string(heat) + " / " + to_string(maxHeat) + "   |   Stars: " + to_string(stars) + " / 3";
    expLines[0] = logic31->wasHelpUsed()
        ? "RUN was used, so the best rating for this attempt is capped at 1 star."
        : "Edges are sorted O(E log E) by merge sort; Union-Find accepts edges joining different sets.";

    questionLines[1] = "Accepted MST Edges (" + to_string(chosenCnt) + " of " + to_string(V > 0 ? V - 1 : 0) + " edges):";
    refLines[1] = "Your tree (weight " + to_string(logic31->getTotalWeight()) + "): " + chosenStr;
    expLines[1] = "Reference MST (weight " + to_string(kRes.totalWeight) + "): " + refStr;

    questionLines[2] = "Kruskal vs Prim Agreement Check:";
    refLines[2] = "Kruskal weight: " + to_string(kRes.totalWeight) + "   |   Prim weight: " + to_string(pRes.totalWeight) + "   |   Match: " + string(agrees ? "YES" : "NO");
    expLines[2] = "Union-Find rejects any edge whose endpoints already share the same root, preventing cycles.";

    questionLines[3] = "Execution Evidence Validation:";
    refLines[3] = "Validation: " + string(playerValid ? "Valid spanning tree (V-1 edges, connected & acyclic)" : "Incomplete / Invalid (" + reason + ")");
    expLines[3] = won ? "All MST invariants and reference weight checks passed independently." : "Retry the mission to complete the MST within the heat budget.";

    layoutButtons();
}

// build stats and answer review lines for level 3.2 result card
void ResultView::populate(const PrimGame* logic32)
{
    delete[] questionLines; questionLines = nullptr;
    delete[] refLines; refLines = nullptr;
    delete[] expLines; expLines = nullptr;
    lineCount = 0;
    hoveredButton = -1;

    if (logic32 == nullptr || logic32->getData() == nullptr || logic32->getGraph() == nullptr) return;

    LevelData* data = logic32->getData();
    const Graph* graph = logic32->getGraph();
    int V = graph->getVertexCount();
    int startV = logic32->getStartVertex();

    won = (logic32->getStatus() == STATUS_WON);
    stars = logic32->getStars();
    mistakes = logic32->getMistakes();
    heat = logic32->getHeat();
    maxHeat = logic32->getMaxHeat();
    levelTitle = "LEVEL " + data->getId() + " - " + data->getTitle();

    MSTResult pRes, kRes;
    StepLog pLog, kLog;
    runPrim(*graph, startV, pRes, pLog);
    runKruskal(*graph, kRes, kLog);

    int chosenCnt = logic32->getAcceptedCount();
    int* chosenIds = new int[chosenCnt > 0 ? chosenCnt : 1];
    string chosenStr = "";
    for (int i = 0; i < chosenCnt; i++)
    {
        int eid = logic32->getChosenEdge(i);
        chosenIds[i] = eid;
        Edge e = graph->getEdge(eid);
        if (i > 0) chosenStr += ", ";
        chosenStr += graph->getVertex(e.from).label + "-" + graph->getVertex(e.to).label + " (w=" + to_string(e.weight) + ")";
    }
    if (chosenStr == "") chosenStr = "(none)";

    string refStr = "";
    for (int i = 0; i < pRes.edgeCount; i++)
    {
        Edge e = graph->getEdge(pRes.edgeIds[i]);
        if (i > 0) refStr += ", ";
        refStr += graph->getVertex(e.from).label + "-" + graph->getVertex(e.to).label + " (w=" + to_string(e.weight) + ")";
    }

    Validator validator;
    string reason = "";
    bool playerValid = validator.validateSpanningTree(const_cast<Graph*>(graph), chosenIds, chosenCnt, logic32->getTotalWeight(), reason);
    bool agrees = validator.validateMSTAgreement(pRes, kRes);
    delete[] chosenIds;

    lineCount = 4;
    questionLines = new string[lineCount];
    refLines = new string[lineCount];
    expLines = new string[lineCount];

    questionLines[0] = "Prim (Binary Min-Heap) Mission Summary:";
    refLines[0] = "Start: " + graph->getVertex(startV).label + "   |   Mistakes: " + to_string(mistakes) +
        "   |   Heat: " + to_string(heat) + " / " + to_string(maxHeat) + "   |   Stars: " + to_string(stars) + " / 3";
    expLines[0] = logic32->wasHelpUsed()
        ? "RUN was used, so the best rating for this attempt is capped at 1 star."
        : "Prim grows one tree in O(E log V) by popping the cheapest crossing edge from the binary min-heap.";

    questionLines[1] = "Chosen Crossing Edges (" + to_string(chosenCnt) + " of " + to_string(V > 0 ? V - 1 : 0) + " edges):";
    refLines[1] = "Your tree (weight " + to_string(logic32->getTotalWeight()) + "): " + chosenStr;
    expLines[1] = "Reference Prim MST (weight " + to_string(pRes.totalWeight) + "): " + refStr;

    questionLines[2] = "Prim vs Kruskal Agreement Check:";
    refLines[2] = "Prim weight: " + to_string(pRes.totalWeight) + "   |   Kruskal weight: " + to_string(kRes.totalWeight) + "   |   Match: " + string(agrees ? "YES" : "NO");
    expLines[2] = "Both algorithms independently produce the same minimum spanning tree weight.";

    questionLines[3] = "Execution Evidence Validation:";
    refLines[3] = "Validation: " + string(playerValid ? "Valid spanning tree (V-1 edges, connected & acyclic)" : "Incomplete / Invalid (" + reason + ")");
    expLines[3] = won ? "All MST invariants and crossing-edge choices were verified independently." : "Retry the mission to complete the MST within the heat budget.";

    layoutButtons();
}

// build stats and answer review lines for level 4.1 result card
void ResultView::populate(const TopoGame* logic41)
{
    delete[] questionLines; questionLines = nullptr;
    delete[] refLines; refLines = nullptr;
    delete[] expLines; expLines = nullptr;
    lineCount = 0;
    hoveredButton = -1;

    if (logic41 == nullptr || logic41->getRoundAData() == nullptr || logic41->getRoundAData()->getGraph() == nullptr) return;

    LevelData* dataA = logic41->getRoundAData();
    LevelData* dataB = logic41->getRoundBData();
    Graph* graphA = dataA->getGraph();

    won = (logic41->getStatus() == STATUS_WON);
    stars = logic41->getStars();
    mistakes = logic41->getMistakes();
    heat = logic41->getHeat();
    maxHeat = logic41->getMaxHeat();
    levelTitle = "LEVEL " + dataA->getId() + " - " + dataA->getTitle();

    TopoResult refA;
    StepLog logA;
    bool okA = runKahn(*graphA, refA, logA);
    Validator validator;
    string reasonA = "";
    const int* showOrder = logic41->isRoundACompleted() ? logic41->getRoundAOrder() : refA.order;
    int showCount = logic41->isRoundACompleted() ? logic41->getRoundAOrderCount() : refA.count;
    bool roundAValid = logic41->isRoundACompleted()
        ? validator.validateTopologicalOrder(graphA, showOrder, showCount, reasonA)
        : okA;

    string orderStr = "";
    for (int i = 0; i < showCount; i++)
    {
        if (i > 0) orderStr += " -> ";
        orderStr += graphA->getVertex(showOrder[i]).label + " (" + to_string(showOrder[i]) + ")";
    }

    bool roundBValid = false;
    bool refBCycle = true;
    if (dataB != nullptr && dataB->getGraph() != nullptr)
    {
        TopoResult refB;
        StepLog logB;
        runKahn(*dataB->getGraph(), refB, logB);
        refBCycle = refB.hasCycle && validator.hasDirectedCycleDFS(dataB->getGraph());
        roundBValid = logic41->isRoundBCompleted() && refBCycle;
    }

    lineCount = 4;
    questionLines = new string[lineCount];
    refLines = new string[lineCount];
    expLines = new string[lineCount];

    questionLines[0] = "Kahn's Topological Sort Mission Summary (Two Rounds):";
    refLines[0] = "Mistakes: " + to_string(mistakes) + "   |   Heat: " + to_string(heat) + " / " + to_string(maxHeat) + "   |   Stars: " + to_string(stars) + " / 3";
    expLines[0] = logic41->wasHelpUsed()
        ? "RUN was used, so the best rating for this attempt is capped at 1 star."
        : "Kahn's algorithm runs in O(V + E), always scheduling vertices whose remaining indegree is 0.";

    questionLines[1] = "Round A Valid DAG Schedule:";
    refLines[1] = "Order: " + orderStr;
    expLines[1] = "For every directed prerequisite (u -> v), u appears strictly before v in the schedule.";

    questionLines[2] = "Round B Cycle Detection Trap:";
    refLines[2] = "Directed cycle present: " + string(refBCycle ? "YES (IMPOSSIBLE)" : "NO");
    expLines[2] = "In Round B, tasks 1 -> 2 -> 3 -> 1 form a cycle, leaving no vertex with indegree 0.";

    questionLines[3] = "Execution Evidence Validation:";
    refLines[3] = "Validation: Round A " + string(roundAValid ? "valid" : "INVALID") +
        "   |   Round B " + string(roundBValid ? "valid" : "not completed");
    expLines[3] = won ? "Both topological order invariants and DFS cycle cross-checks passed." : "Retry the mission to complete both rounds within the heat budget.";

    layoutButtons();
}

// build stats and answer review lines for level 4.2 result card
void ResultView::populate(const BipartiteGame* logic42)
{
    delete[] questionLines; questionLines = nullptr;
    delete[] refLines; refLines = nullptr;
    delete[] expLines; expLines = nullptr;
    lineCount = 0;
    hoveredButton = -1;

    if (logic42 == nullptr || logic42->getRoundAData() == nullptr || logic42->getRoundAData()->getGraph() == nullptr) return;

    LevelData* dataA = logic42->getRoundAData();
    LevelData* dataB = logic42->getRoundBData();
    Graph* graphA = dataA->getGraph();
    int vA = graphA->getVertexCount();

    won = (logic42->getStatus() == STATUS_WON);
    stars = logic42->getStars();
    mistakes = logic42->getMistakes();
    heat = logic42->getHeat();
    maxHeat = logic42->getMaxHeat();
    levelTitle = "LEVEL " + dataA->getId() + " - " + dataA->getTitle();

    BipartiteResult refA;
    StepLog logA;
    runBipartiteCheck(*graphA, refA, logA);
    Validator validator;
    string reasonA = "";
    const int* showColors = logic42->isRoundACompleted() ? logic42->getRoundAColors() : refA.color;
    bool roundAValid = logic42->isRoundACompleted()
        ? validator.validateBipartiteColoring(graphA, showColors, reasonA)
        : refA.isBipartite;

    string redTeam = "";
    string blueTeam = "";
    for (int v = 0; v < vA; v++)
    {
        if (showColors != nullptr && showColors[v] == 0)
        {
            if (redTeam != "") redTeam += ", ";
            redTeam += graphA->getVertex(v).label;
        }
        else if (showColors != nullptr && showColors[v] == 1)
        {
            if (blueTeam != "") blueTeam += ", ";
            blueTeam += graphA->getVertex(v).label;
        }
    }

    bool roundBValid = false;
    string conflictStr = "None";
    if (dataB != nullptr && dataB->getGraph() != nullptr)
    {
        BipartiteResult refB;
        StepLog logB;
        bool isBipB = runBipartiteCheck(*dataB->getGraph(), refB, logB);
        int bruteB = validator.bruteForceBipartite(dataB->getGraph());
        roundBValid = logic42->isRoundBCompleted() && !isBipB && (bruteB != 1);
        if (refB.conflictEdgeId >= 0)
        {
            Edge ce = dataB->getGraph()->getEdge(refB.conflictEdgeId);
            conflictStr = dataB->getGraph()->getVertex(ce.from).label + " - " + dataB->getGraph()->getVertex(ce.to).label;
        }
    }

    lineCount = 4;
    questionLines = new string[lineCount];
    refLines = new string[lineCount];
    expLines = new string[lineCount];

    questionLines[0] = "Bipartite Check (2-Colouring BFS) Summary (Two Rounds):";
    refLines[0] = "Mistakes: " + to_string(mistakes) + "   |   Heat: " + to_string(heat) + " / " + to_string(maxHeat) + "   |   Stars: " + to_string(stars) + " / 3";
    expLines[0] = logic42->wasHelpUsed()
        ? "RUN was used, so the best rating for this attempt is capped at 1 star."
        : "BFS two-colouring runs in O(V + E): adjacent nodes receive opposite colours unless an odd cycle forces a conflict.";

    questionLines[1] = "Round A Valid Two-Team Assignment (4-Cycle):";
    refLines[1] = "Team Red: " + redTeam + "   |   Team Blue: " + blueTeam;
    expLines[1] = "No conflict edge connects two crew members on the same team.";

    questionLines[2] = "Round B Non-Bipartite Odd-Cycle Trap:";
    refLines[2] = "Bipartite: NO   |   Conflict edge: " + conflictStr;
    expLines[2] = "An odd cycle (triangle) cannot be two-coloured without placing two adjacent crew members on the same team.";

    questionLines[3] = "Execution Evidence Validation:";
    refLines[3] = "Validation: Round A " + string(roundAValid ? "valid" : "INVALID") +
        "   |   Round B " + string(roundBValid ? "valid" : "not completed");
    expLines[3] = won ? "Both rounds passed independent colouring and brute-force checks." : "Retry the mission to complete both rounds within the heat budget.";

    layoutButtons();
}

int ResultView::handleEvent(const sf::Event& event, const sf::RenderWindow& window)
{
    if (buttons == nullptr)
    {
        return RESULT_NONE;
    }

    if (event.type == sf::Event::MouseMoved)
    {
        sf::Vector2f mouse = window.mapPixelToCoords(sf::Vector2i(event.mouseMove.x, event.mouseMove.y));
        hoveredButton = -1;
        for (int i = 0; i < buttonCount; i++)
        {
            if (buttonEnabled[i] && buttons[i].getGlobalBounds().contains(mouse))
            {
                hoveredButton = i;
                break;
            }
        }
    }
    else if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left)
    {
        sf::Vector2f mouse = window.mapPixelToCoords(sf::Vector2i(event.mouseButton.x, event.mouseButton.y));
        for (int i = 0; i < buttonCount; i++)
        {
            if (buttonEnabled[i] && buttons[i].getGlobalBounds().contains(mouse))
            {
                if (i == 0)
                {
                    return RESULT_RETRY;
                }
                if (i == 1)
                {
                    return RESULT_BACK;
                }
                if (i == 2)
                {
                    return RESULT_NEXT;
                }
            }
        }
    }

    return RESULT_NONE;
}

// draw dimmed backdrop, result card, stars, review list, and buttons
void ResultView::draw(sf::RenderWindow& window) const
{
    sf::RectangleShape backdrop(sf::Vector2f(windowW, windowH));
    backdrop.setPosition(0.0f, 0.0f);
    backdrop.setFillColor(sf::Color(0, 0, 0, 185));
    window.draw(backdrop);

    float cardW = windowW * 0.82f;
    float cardH = windowH * 0.90f;
    float cardX = (windowW - cardW) / 2.0f;
    float cardY = (windowH - cardH) / 2.0f;
    float cx = windowW / 2.0f;

    sf::RectangleShape card(sf::Vector2f(cardW, cardH));
    card.setPosition(cardX, cardY);
    card.setFillColor(sf::Color(10, 6, 8, 242));
    card.setOutlineThickness(2.2f);
    card.setOutlineColor(won ? sf::Color(86, 225, 128) : sf::Color(226, 30, 24));
    window.draw(card);

    if (font == nullptr)
    {
        return;
    }

    // Status header with second cue ("OK" or "X")
    sf::Text title;
    title.setFont(*font);
    title.setString(won ? "OK  |  MISSION COMPLETE" : "X  |  MISSION FAILED - HEAT EXHAUSTED");
    unsigned int titleSize = (unsigned int)(cardH * 0.052f);
    if (titleSize < 22) titleSize = 22;
    if (titleSize > 38) titleSize = 38;
    title.setCharacterSize(titleSize);
    title.setLetterSpacing(3.5f);
    title.setFillColor(won ? sf::Color(96, 238, 138) : sf::Color(245, 72, 68));
    centerText(title, cx, cardY + cardH * 0.055f);
    window.draw(title);

    sf::Text sub;
    sub.setFont(*font);
    sub.setString(levelTitle);
    unsigned int subSize = (unsigned int)(cardH * 0.028f);
    if (subSize < 14) subSize = 14;
    sub.setCharacterSize(subSize);
    sub.setLetterSpacing(2.5f);
    sub.setFillColor(sf::Color(220, 212, 206));
    centerText(sub, cx, cardY + cardH * 0.102f);
    window.draw(sub);

    // Stars row
    float starY = cardY + cardH * 0.158f;
    float starR = cardH * 0.026f;
    if (starR < 12.0f) starR = 12.0f;
    if (starR > 22.0f) starR = 22.0f;
    float starGap = starR * 3.0f;

    for (int s = 0; s < 3; s++)
    {
        float sx = cx + (float)(s - 1) * starGap;
        drawStarShape(window, sx, starY, starR, s < stars);
    }

    sf::Text stats;
    stats.setFont(*font);
    stats.setString("STARS: " + to_string(stars) + " / 3    |    MISTAKES: " + to_string(mistakes) +
        "    |    HEAT: " + to_string(heat) + " / " + to_string(maxHeat));
    unsigned int stSize = (unsigned int)(cardH * 0.026f);
    if (stSize < 14) stSize = 14;
    stats.setCharacterSize(stSize);
    stats.setLetterSpacing(2.2f);
    stats.setFillColor(sf::Color(245, 218, 125));
    centerText(stats, cx, cardY + cardH * 0.212f);
    window.draw(stats);

    // Reference answers + explanations list (separate lines: Question n:, Correct answer:, Why:)
    float listX = cardX + cardW * 0.04f;
    float listW = cardW * 0.92f;
    float listTop = cardY + cardH * 0.245f;
    float listBottom = cardY + cardH * 0.880f;
    float listH = listBottom - listTop;

    sf::RectangleShape listPanel(sf::Vector2f(listW, listH));
    listPanel.setPosition(listX, listTop);
    listPanel.setFillColor(sf::Color(16, 10, 12, 215));
    listPanel.setOutlineThickness(1.2f);
    listPanel.setOutlineColor(sf::Color(175, 28, 28, 150));
    window.draw(listPanel);

    if (lineCount > 0 && questionLines != nullptr && refLines != nullptr && expLines != nullptr)
    {
        float pad = 8.0f;
        float rowH = (listH - 2.0f * pad) / (float)lineCount;
        float innerRowH = rowH - 5.0f;
        unsigned int baseSize = (unsigned int)(innerRowH * 0.26f);
        if (baseSize < 11) baseSize = 11;
        if (baseSize > 17) baseSize = 17;
        float maxLineW = listW - 2.0f * pad - 20.0f;

        for (int i = 0; i < lineCount; i++)
        {
            float ry = listTop + pad + (float)i * rowH;

            sf::RectangleShape rowBg(sf::Vector2f(listW - 2.0f * pad, innerRowH));
            rowBg.setPosition(listX + pad, ry);
            rowBg.setFillColor((i % 2 == 0) ? sf::Color(24, 14, 17, 175) : sf::Color(18, 11, 14, 175));
            rowBg.setOutlineThickness(0.6f);
            rowBg.setOutlineColor(sf::Color(110, 22, 26, 95));
            window.draw(rowBg);

            // Draw the 3 lines separately inside this entry
            float lx = listX + pad + 10.0f;
            drawSummaryLine(window, questionLines[i], lx, ry + innerRowH * 0.20f, maxLineW, baseSize, sf::Color(255, 222, 130));
            drawSummaryLine(window, refLines[i],      lx, ry + innerRowH * 0.50f, maxLineW, baseSize, sf::Color(120, 240, 155));
            drawSummaryLine(window, expLines[i],      lx, ry + innerRowH * 0.80f, maxLineW, baseSize, sf::Color(235, 228, 222));
        }
    }

    // Buttons
    if (buttons != nullptr && buttonTexts != nullptr)
    {
        for (int i = 0; i < buttonCount; i++)
        {
            sf::RectangleShape btn = buttons[i];
            sf::Text txt = buttonTexts[i];

            if (!buttonEnabled[i])
            {
                btn.setFillColor(sf::Color(36, 34, 36, 195));
                btn.setOutlineThickness(1.2f);
                btn.setOutlineColor(sf::Color(95, 92, 95, 160));
                txt.setFillColor(sf::Color(130, 126, 126));
            }
            else if (i == hoveredButton)
            {
                btn.setFillColor(sf::Color(195, 18, 20, 245));
                btn.setOutlineThickness(2.2f);
                btn.setOutlineColor(sf::Color(255, 210, 80));
                txt.setFillColor(sf::Color(255, 250, 244));
            }
            else
            {
                btn.setFillColor(sf::Color(125, 10, 14, 235));
                btn.setOutlineThickness(1.8f);
                btn.setOutlineColor(sf::Color(226, 30, 24));
                txt.setFillColor(sf::Color(244, 238, 232));
            }

            window.draw(btn);
            window.draw(txt);
        }
    }
}
