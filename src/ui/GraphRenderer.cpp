#include "ui/GraphRenderer.h"
#include <cmath>
using namespace std;

void GraphRenderer::initializeEmpty()
{
    graph = nullptr;
    font = nullptr;
    canvasX = 0.0f;
    canvasY = 0.0f;
    canvasW = 600.0f;
    canvasH = 500.0f;
    nodeRadius = 24.0f;
    nodePositions = nullptr;
    vertexStates = nullptr;
    vertexBadges = nullptr;
    vertexDistLabels = nullptr;
    vertexCapacity = 0;
    edgeStates = nullptr;
    edgeBadges = nullptr;
    edgeFlowLabels = nullptr;
    edgeCapacity = 0;
    hoveredVertex = -1;
    hoveredEdge = -1;
    focusVertexA = -1;
    focusVertexB = -1;
    showWeights = true;
    showDistances = false;
    showFlowLabels = false;
}

void GraphRenderer::clearArrays()
{
    delete[] nodePositions;
    nodePositions = nullptr;

    delete[] vertexStates;
    vertexStates = nullptr;

    delete[] vertexBadges;
    vertexBadges = nullptr;

    delete[] vertexDistLabels;
    vertexDistLabels = nullptr;

    vertexCapacity = 0;

    delete[] edgeStates;
    edgeStates = nullptr;

    delete[] edgeBadges;
    edgeBadges = nullptr;

    delete[] edgeFlowLabels;
    edgeFlowLabels = nullptr;

    edgeCapacity = 0;
}

void GraphRenderer::allocateForGraph()
{
    clearArrays();
    if (graph == nullptr || graph->getVertexCount() <= 0)
    {
        return;
    }

    vertexCapacity = graph->getVertexCount();
    nodePositions = new sf::Vector2f[vertexCapacity];
    vertexStates = new int[vertexCapacity];
    vertexBadges = new string[vertexCapacity];
    vertexDistLabels = new string[vertexCapacity];

    for (int i = 0; i < vertexCapacity; i++)
    {
        nodePositions[i] = sf::Vector2f(0.0f, 0.0f);
        vertexStates[i] = VSTATE_NEUTRAL;
        vertexBadges[i] = "";
        vertexDistLabels[i] = "";
    }

    edgeCapacity = graph->getEdgeCount();
    if (edgeCapacity > 0)
    {
        edgeStates = new int[edgeCapacity];
        edgeBadges = new string[edgeCapacity];
        edgeFlowLabels = new string[edgeCapacity];
        for (int i = 0; i < edgeCapacity; i++)
        {
            edgeStates[i] = ESTATE_NEUTRAL;
            edgeBadges[i] = "";
            edgeFlowLabels[i] = "";
        }
    }

    recomputePositions();
}

// map 0..1 node positions to pixels in graph panel
void GraphRenderer::recomputePositions()
{
    if (graph == nullptr || nodePositions == nullptr)
    {
        return;
    }

    float minDim = (canvasW < canvasH) ? canvasW : canvasH;
    nodeRadius = minDim * 0.046f;
    if (nodeRadius < 18.0f)
    {
        nodeRadius = 18.0f;
    }
    if (nodeRadius > 30.0f)
    {
        nodeRadius = 30.0f;
    }

    float padX = canvasW * 0.09f;
    float padTop = canvasH * 0.14f;
    float padBot = canvasH * 0.14f;
    float usableW = canvasW - 2.0f * padX;
    float usableH = canvasH - padTop - padBot;

    for (int i = 0; i < vertexCapacity; i++)
    {
        Vertex v = graph->getVertex(i);
        float px = canvasX + padX + v.x * usableW;
        float py = canvasY + padTop + v.y * usableH;
        nodePositions[i] = sf::Vector2f(px, py);
    }
}

void GraphRenderer::copyFrom(const GraphRenderer& other)
{
    graph = other.graph;
    font = other.font;
    canvasX = other.canvasX;
    canvasY = other.canvasY;
    canvasW = other.canvasW;
    canvasH = other.canvasH;
    nodeRadius = other.nodeRadius;
    hoveredVertex = other.hoveredVertex;
    hoveredEdge = other.hoveredEdge;
    focusVertexA = other.focusVertexA;
    focusVertexB = other.focusVertexB;
    showWeights = other.showWeights;
    showDistances = other.showDistances;
    showFlowLabels = other.showFlowLabels;

    if (other.vertexCapacity > 0 && other.nodePositions != nullptr)
    {
        vertexCapacity = other.vertexCapacity;
        nodePositions = new sf::Vector2f[vertexCapacity];
        vertexStates = new int[vertexCapacity];
        vertexBadges = new string[vertexCapacity];
        vertexDistLabels = new string[vertexCapacity];
        for (int i = 0; i < vertexCapacity; i++)
        {
            nodePositions[i] = other.nodePositions[i];
            vertexStates[i] = other.vertexStates[i];
            vertexBadges[i] = other.vertexBadges[i];
            vertexDistLabels[i] = (other.vertexDistLabels != nullptr) ? other.vertexDistLabels[i] : "";
        }
    }

    if (other.edgeCapacity > 0 && other.edgeStates != nullptr && other.edgeBadges != nullptr)
    {
        edgeCapacity = other.edgeCapacity;
        edgeStates = new int[edgeCapacity];
        edgeBadges = new string[edgeCapacity];
        edgeFlowLabels = new string[edgeCapacity];
        for (int i = 0; i < edgeCapacity; i++)
        {
            edgeStates[i] = other.edgeStates[i];
            edgeBadges[i] = other.edgeBadges[i];
            edgeFlowLabels[i] = (other.edgeFlowLabels != nullptr) ? other.edgeFlowLabels[i] : "";
        }
    }
}

GraphRenderer& GraphRenderer::operator=(const GraphRenderer& other)
{
    if (this == &other)
    {
        return *this;
    }
    clearArrays();
    copyFrom(other);
    return *this;
}

GraphRenderer::~GraphRenderer()
{
    clearArrays();
}

void GraphRenderer::centerText(sf::Text& text, float x, float y) const
{
    sf::FloatRect bounds = text.getLocalBounds();
    text.setOrigin(bounds.left + bounds.width / 2.0f, bounds.top + bounds.height / 2.0f);
    text.setPosition(x, y);
}

// draw street line connecting two nodes
void GraphRenderer::drawEdgeLine(sf::RenderWindow& window, sf::Vector2f a, sf::Vector2f b, float thickness, sf::Color color) const
{
    float dx = b.x - a.x;
    float dy = b.y - a.y;
    float len = sqrt(dx * dx + dy * dy);
    float angle = atan2(dy, dx) * 180.0f / 3.14159265f;

    sf::RectangleShape line(sf::Vector2f(len, thickness));
    line.setOrigin(0.0f, thickness / 2.0f);
    line.setPosition(a);
    line.setRotation(angle);
    line.setFillColor(color);
    window.draw(line);
}

// draw arrowhead on directed streets
void GraphRenderer::drawArrowhead(sf::RenderWindow& window, sf::Vector2f from, sf::Vector2f to, float radius, sf::Color color) const
{
    float dx = to.x - from.x;
    float dy = to.y - from.y;
    float len = sqrt(dx * dx + dy * dy);
    if (len < radius + 12.0f)
    {
        return;
    }

    float ux = dx / len;
    float uy = dy / len;
    float px = -uy;
    float py = ux;

    // Place arrowhead tip just outside the target vertex circle
    float tipBack = radius + 4.0f;
    float arrowLen = 14.0f;
    float arrowHalfW = 7.5f;

    sf::Vector2f tip(to.x - ux * tipBack, to.y - uy * tipBack);
    sf::Vector2f baseCenter(tip.x - ux * arrowLen, tip.y - uy * arrowLen);
    sf::Vector2f leftPt(baseCenter.x + px * arrowHalfW, baseCenter.y + py * arrowHalfW);
    sf::Vector2f rightPt(baseCenter.x - px * arrowHalfW, baseCenter.y - py * arrowHalfW);

    sf::ConvexShape arrow(3);
    arrow.setPoint(0, tip);
    arrow.setPoint(1, leftPt);
    arrow.setPoint(2, rightPt);
    arrow.setFillColor(color);
    arrow.setOutlineThickness(1.0f);
    arrow.setOutlineColor(sf::Color(14, 10, 12, 220));
    window.draw(arrow);
}

void GraphRenderer::setFont(const sf::Font* newFont)
{
    font = newFont;
}

void GraphRenderer::setArea(float newX, float newY, float newW, float newH)
{
    canvasX = newX;
    canvasY = newY;
    canvasW = newW;
    canvasH = newH;
    recomputePositions();
}

void GraphRenderer::setGraph(Graph* newGraph)
{
    graph = newGraph;
    hoveredVertex = -1;
    hoveredEdge = -1;
    focusVertexA = -1;
    focusVertexB = -1;
    allocateForGraph();
}

void GraphRenderer::clearStates()
{
    if (vertexStates == nullptr || vertexBadges == nullptr)
    {
        return;
    }
    for (int i = 0; i < vertexCapacity; i++)
    {
        vertexStates[i] = VSTATE_NEUTRAL;
        vertexBadges[i] = "";
    }
}

void GraphRenderer::setVertexState(int v, int state, string badge)
{
    if (v < 0 || v >= vertexCapacity || vertexStates == nullptr || vertexBadges == nullptr)
    {
        return;
    }
    vertexStates[v] = state;
    vertexBadges[v] = badge;
}

void GraphRenderer::clearEdgeStates()
{
    if (edgeStates == nullptr || edgeBadges == nullptr)
    {
        return;
    }
    for (int i = 0; i < edgeCapacity; i++)
    {
        edgeStates[i] = ESTATE_NEUTRAL;
        edgeBadges[i] = "";
    }
}

void GraphRenderer::setEdgeState(int edgeIndex, int state, string badge)
{
    if (edgeIndex < 0 || edgeIndex >= edgeCapacity || edgeStates == nullptr || edgeBadges == nullptr)
    {
        return;
    }
    edgeStates[edgeIndex] = state;
    edgeBadges[edgeIndex] = badge;
}

void GraphRenderer::setShowWeights(bool newShowWeights)
{
    showWeights = newShowWeights;
}

void GraphRenderer::setShowDistances(bool newShowDistances)
{
    showDistances = newShowDistances;
}

void GraphRenderer::setShowFlowLabels(bool newShowFlow)
{
    showFlowLabels = newShowFlow;
}

void GraphRenderer::clearFlowLabels()
{
    if (edgeFlowLabels == nullptr)
    {
        return;
    }
    for (int i = 0; i < edgeCapacity; i++)
    {
        edgeFlowLabels[i] = "";
    }
}

void GraphRenderer::setEdgeFlowLabel(int edgeIndex, string label)
{
    if (edgeIndex < 0 || edgeIndex >= edgeCapacity || edgeFlowLabels == nullptr)
    {
        return;
    }
    edgeFlowLabels[edgeIndex] = label;
}

void GraphRenderer::clearDistanceLabels()
{
    if (vertexDistLabels == nullptr)
    {
        return;
    }
    for (int i = 0; i < vertexCapacity; i++)
    {
        vertexDistLabels[i] = "";
    }
}

void GraphRenderer::setVertexDistanceLabel(int v, string label)
{
    if (v < 0 || v >= vertexCapacity || vertexDistLabels == nullptr)
    {
        return;
    }
    vertexDistLabels[v] = label;
}

void GraphRenderer::setFocusVertices(int vA, int vB)
{
    focusVertexA = vA;
    focusVertexB = vB;
}

void GraphRenderer::setHoveredVertex(int v)
{
    hoveredVertex = v;
}

void GraphRenderer::setHoveredEdge(int edgeIndex)
{
    hoveredEdge = edgeIndex;
}

int GraphRenderer::getHoveredVertex() const
{
    return hoveredVertex;
}

int GraphRenderer::getHoveredEdge() const
{
    return hoveredEdge;
}

// check which node the mouse is pointing at
int GraphRenderer::hitTest(sf::Vector2f point) const
{
    if (nodePositions == nullptr)
    {
        return -1;
    }
    float hitRadius = nodeRadius * 1.25f;
    float hitRadiusSq = hitRadius * hitRadius;

    for (int i = 0; i < vertexCapacity; i++)
    {
        float dx = point.x - nodePositions[i].x;
        float dy = point.y - nodePositions[i].y;
        if (dx * dx + dy * dy <= hitRadiusSq)
        {
            return i;
        }
    }
    return -1;
}

// check which street the mouse is pointing at
int GraphRenderer::hitTestEdge(sf::Vector2f point) const
{
    if (graph == nullptr || nodePositions == nullptr)
    {
        return -1;
    }

    float tolerance = 14.0f;
    float bestDist = tolerance;
    int bestEdge = -1;

    int E = graph->getEdgeCount();
    for (int i = 0; i < E; i++)
    {
        Edge e = graph->getEdge(i);
        if (e.from < 0 || e.from >= vertexCapacity || e.to < 0 || e.to >= vertexCapacity)
        {
            continue;
        }

        sf::Vector2f a = nodePositions[e.from];
        sf::Vector2f b = nodePositions[e.to];
        float abx = b.x - a.x;
        float aby = b.y - a.y;
        float lenSq = abx * abx + aby * aby;
        if (lenSq < 1.0f)
        {
            continue;
        }

        float apx = point.x - a.x;
        float apy = point.y - a.y;
        float t = (apx * abx + apy * aby) / lenSq;
        if (t < 0.0f) t = 0.0f;
        if (t > 1.0f) t = 1.0f;

        float projX = a.x + t * abx;
        float projY = a.y + t * aby;
        float dx = point.x - projX;
        float dy = point.y - projY;
        float dist = sqrt(dx * dx + dy * dy);

        if (dist <= bestDist)
        {
            bestDist = dist;
            bestEdge = i;
        }
    }

    return bestEdge;
}

// draw graph box, all edges, and all vertex nodes
void GraphRenderer::draw(sf::RenderWindow& window) const
{
    // Translucent dark city-map canvas panel so act background reads through
    sf::RectangleShape panel(sf::Vector2f(canvasW, canvasH));
    panel.setPosition(canvasX, canvasY);
    panel.setFillColor(sf::Color(10, 6, 8, 138));
    panel.setOutlineThickness(1.8f);
    panel.setOutlineColor(sf::Color(200, 26, 24, 195));
    window.draw(panel);

    // Subtle tactical grid lines inside canvas
    int cols = 6;
    int rows = 4;
    for (int c = 1; c < cols; c++)
    {
        float gx = canvasX + (canvasW * (float)c) / (float)cols;
        sf::RectangleShape vline(sf::Vector2f(1.0f, canvasH - 4.0f));
        vline.setPosition(gx, canvasY + 2.0f);
        vline.setFillColor(sf::Color(160, 26, 26, 22));
        window.draw(vline);
    }
    for (int r = 1; r < rows; r++)
    {
        float gy = canvasY + (canvasH * (float)r) / (float)rows;
        sf::RectangleShape hline(sf::Vector2f(canvasW - 4.0f, 1.0f));
        hline.setPosition(canvasX + 2.0f, gy);
        hline.setFillColor(sf::Color(160, 26, 26, 22));
        window.draw(hline);
    }

    // Small header strip inside canvas (counts derived dynamically from Graph)
    if (font != nullptr)
    {
        string hdrText = "CITY ESCAPE NETWORK";
        if (graph != nullptr)
        {
            hdrText += "  |  " + to_string(graph->getVertexCount()) + " DISTRICTS  |  " +
                to_string(graph->getEdgeCount()) + " STREETS";
        }
        sf::Text header;
        header.setFont(*font);
        header.setString(hdrText);
        unsigned int hSize = (unsigned int)(canvasH * 0.036f);
        if (hSize < 14) hSize = 14;
        if (hSize > 22) hSize = 22;
        header.setCharacterSize(hSize);
        header.setLetterSpacing(2.5f);
        header.setFillColor(sf::Color(215, 195, 190, 225));
        header.setPosition(canvasX + 14.0f, canvasY + 8.0f);
        window.draw(header);
    }

    if (graph == nullptr || nodePositions == nullptr)
    {
        return;
    }

    // Draw edges first so vertices sit cleanly on top
    int E = graph->getEdgeCount();
    for (int i = 0; i < E; i++)
    {
        Edge e = graph->getEdge(i);
        if (e.from < 0 || e.from >= vertexCapacity || e.to < 0 || e.to >= vertexCapacity)
        {
            continue;
        }

        sf::Vector2f posA = nodePositions[e.from];
        sf::Vector2f posB = nodePositions[e.to];

        int eState = (edgeStates != nullptr && i < edgeCapacity) ? edgeStates[i] : ESTATE_NEUTRAL;
        string eBadge = (edgeBadges != nullptr && i < edgeCapacity) ? edgeBadges[i] : "";

        bool isPairFocus = (focusVertexA >= 0 && focusVertexB >= 0) &&
            ((e.from == focusVertexA && e.to == focusVertexB) || (e.from == focusVertexB && e.to == focusVertexA));
        bool isIncidentHover = (hoveredVertex >= 0) && (e.from == hoveredVertex || e.to == hoveredVertex);
        bool isIncidentFocus = (focusVertexA >= 0 && focusVertexB < 0) && (e.from == focusVertexA || e.to == focusVertexA);

        sf::Color edgeColor(135, 140, 150, 215);
        float edgeThick = 3.2f;

        if (eState == ESTATE_ACCEPTED)
        {
            edgeColor = sf::Color(92, 235, 132, 248);
            edgeThick = 5.5f;
            if (eBadge == "")
            {
                eBadge = "OK";
            }
        }
        else if (eState == ESTATE_REJECTED)
        {
            edgeColor = sf::Color(255, 86, 86, 248);
            edgeThick = 5.5f;
            if (eBadge == "")
            {
                eBadge = "X";
            }
        }
        else if (eState == ESTATE_CURRENT)
        {
            edgeColor = sf::Color(255, 212, 72, 250);
            edgeThick = 5.8f;
            if (eBadge == "")
            {
                eBadge = "NOW";
            }
        }
        else if (eState == EDGE_STATE_CANDIDATE)
        {
            edgeColor = sf::Color(105, 180, 255, 245);
            edgeThick = 4.6f;
            if (eBadge == "")
            {
                eBadge = "CAND";
            }
        }
        else if (eState == ESTATE_SKIPPED)
        {
            edgeColor = sf::Color(150, 154, 162, 220);
            edgeThick = 3.6f;
            if (eBadge == "")
            {
                eBadge = "SKIP";
            }
        }
        else if (eState == ESTATE_TRAIL)
        {
            edgeColor = sf::Color(92, 235, 132, 250);
            edgeThick = 5.8f;
        }
        else if (i == hoveredEdge)
        {
            edgeColor = sf::Color(250, 205, 65, 245);
            edgeThick = 5.2f;
        }
        else if (isPairFocus)
        {
            edgeColor = sf::Color(250, 205, 65, 245);
            edgeThick = 5.5f;
        }
        else if (isIncidentHover)
        {
            edgeColor = sf::Color(105, 180, 255, 240);
            edgeThick = 4.5f;
        }
        else if (isIncidentFocus)
        {
            edgeColor = sf::Color(235, 185, 65, 215);
            edgeThick = 4.2f;
        }

        drawEdgeLine(window, posA, posB, edgeThick, edgeColor);

        // Direction cue: draw arrowhead on one-way streets
        if (e.directed)
        {
            drawArrowhead(window, posA, posB, nodeRadius, edgeColor);
        }

        sf::Vector2f mid((posA.x + posB.x) / 2.0f, (posA.y + posB.y) / 2.0f);

        // Weight label pill at the midpoint (only when showWeights is true)
        if (showWeights)
        {
            bool isNegative = (e.weight < 0);
            float pillW = isNegative ? (nodeRadius * 1.45f) : (nodeRadius * 1.15f);
            float pillH = nodeRadius * 0.85f;
            sf::RectangleShape pill(sf::Vector2f(pillW, pillH));
            pill.setOrigin(pillW / 2.0f, pillH / 2.0f);
            pill.setPosition(mid);
            pill.setFillColor(isNegative ? sf::Color(68, 16, 22, 240) : sf::Color(16, 10, 12, 235));
            pill.setOutlineThickness(isNegative ? 1.8f : 1.2f);
            pill.setOutlineColor(isNegative ? sf::Color(255, 150, 75) : edgeColor);
            window.draw(pill);

            if (font != nullptr)
            {
                sf::Text wText;
                wText.setFont(*font);
                wText.setString(to_string(e.weight));
                unsigned int wSize = (unsigned int)(nodeRadius * 0.72f);
                if (wSize < 13) wSize = 13;
                wText.setCharacterSize(wSize);
                wText.setFillColor(isNegative ? sf::Color(255, 220, 125) : sf::Color(242, 236, 228));
                centerText(wText, mid.x, mid.y);
                window.draw(wText);

                // Second cue for negative costs: small "-" badge beside the cost pill
                if (isNegative)
                {
                    float negR = 8.0f;
                    float nx = mid.x + pillW / 2.0f + 5.0f;
                    float ny = mid.y - pillH / 2.0f;
                    sf::CircleShape negBadge(negR);
                    negBadge.setOrigin(negR, negR);
                    negBadge.setPosition(nx, ny);
                    negBadge.setFillColor(sf::Color(255, 150, 65));
                    negBadge.setOutlineThickness(1.0f);
                    negBadge.setOutlineColor(sf::Color(20, 10, 12));
                    window.draw(negBadge);

                    sf::Text negTxt;
                    negTxt.setFont(*font);
                    negTxt.setString("-");
                    negTxt.setCharacterSize(14);
                    negTxt.setFillColor(sf::Color(14, 8, 10));
                    centerText(negTxt, nx, ny - 1.0f);
                    window.draw(negTxt);
                }
            }
        }

        // Flow/capacity label pill at midpoint (e.g. "6/9") when enabled by max-flow levels
        bool drewMidPill = showWeights;
        if (showFlowLabels && edgeFlowLabels != nullptr && i < edgeCapacity && edgeFlowLabels[i] != "")
        {
            drewMidPill = true;
            if (font != nullptr)
            {
                sf::Text fText;
                fText.setFont(*font);
                fText.setString(edgeFlowLabels[i]);
                unsigned int fSize = (unsigned int)(nodeRadius * 0.70f);
                if (fSize < 13) fSize = 13;
                fText.setCharacterSize(fSize);
                fText.setLetterSpacing(1.2f);
                fText.setFillColor(sf::Color(248, 242, 232));

                sf::FloatRect fb = fText.getLocalBounds();
                float pillW = fb.width + 14.0f;
                float pillH = fb.height + 10.0f;

                sf::RectangleShape pill(sf::Vector2f(pillW, pillH));
                pill.setOrigin(pillW / 2.0f, pillH / 2.0f);
                pill.setPosition(mid);
                pill.setFillColor(sf::Color(16, 10, 12, 238));
                pill.setOutlineThickness(1.4f);
                pill.setOutlineColor(edgeColor);
                window.draw(pill);

                centerText(fText, mid.x, mid.y);
                window.draw(fText);
            }
        }

        // Second-cue edge badge ("OK" / "X" / "CUT" / "BRIDGE") near midpoint
        if (eBadge != "" && font != nullptr)
        {
            sf::Vector2f badgePos = mid;
            if (drewMidPill)
            {
                badgePos.y -= nodeRadius * 0.95f;
            }

            sf::Text bText;
            bText.setFont(*font);
            bText.setString(eBadge);
            unsigned int bSize = (unsigned int)(nodeRadius * 0.66f);
            if (bSize < 13) bSize = 13;
            bText.setCharacterSize(bSize);
            bText.setLetterSpacing(1.5f);
            bText.setFillColor(sf::Color(12, 8, 10));

            sf::FloatRect bb = bText.getLocalBounds();
            float bw = bb.width + 14.0f;
            float bh = bb.height + 10.0f;

            sf::RectangleShape bPill(sf::Vector2f(bw, bh));
            bPill.setOrigin(bw / 2.0f, bh / 2.0f);
            bPill.setPosition(badgePos);
            bPill.setFillColor(edgeColor);
            bPill.setOutlineThickness(1.2f);
            bPill.setOutlineColor(sf::Color(245, 240, 234));
            window.draw(bPill);

            centerText(bText, badgePos.x, badgePos.y);
            window.draw(bText);
        }
    }

    // Draw vertices with colour + second visual cues (outline, outer ring, badge)
    for (int i = 0; i < vertexCapacity; i++)
    {
        sf::Vector2f pos = nodePositions[i];
        int state = vertexStates[i];
        string badge = vertexBadges[i];

        if (i == hoveredVertex && state == VSTATE_NEUTRAL)
        {
            state = VSTATE_CANDIDATE;
            if (badge == "")
            {
                badge = "HOVER";
            }
        }

        sf::Color fillCol(62, 66, 74);
        sf::Color outCol(165, 170, 178);
        float outThick = 2.2f;
        bool drawOuterRing = false;

        if (state == VSTATE_CURRENT)
        {
            fillCol = sf::Color(175, 130, 22);
            outCol = sf::Color(255, 215, 80);
            outThick = 3.5f;
            drawOuterRing = true;
            if (badge == "")
            {
                badge = "CUR";
            }
        }
        else if (state == VSTATE_CANDIDATE)
        {
            fillCol = sf::Color(35, 95, 168);
            outCol = sf::Color(120, 195, 255);
            outThick = 3.2f;
            drawOuterRing = true;
            if (badge == "")
            {
                badge = "Q";
            }
        }
        else if (state == VSTATE_PROCESSED)
        {
            fillCol = sf::Color(34, 104, 112);
            outCol = sf::Color(110, 200, 205);
            outThick = 2.8f;
            if (badge == "")
            {
                badge = "V";
            }
        }
        else if (state == VSTATE_CORRECT)
        {
            fillCol = sf::Color(32, 132, 68);
            outCol = sf::Color(96, 238, 138);
            outThick = 3.5f;
            drawOuterRing = true;
            if (badge == "")
            {
                badge = "OK";
            }
        }
        else if (state == VSTATE_WRONG)
        {
            fillCol = sf::Color(175, 28, 32);
            outCol = sf::Color(255, 96, 96);
            outThick = 3.5f;
            drawOuterRing = true;
            if (badge == "")
            {
                badge = "X";
            }
        }

        if (drawOuterRing)
        {
            float ringR = nodeRadius + 6.0f;
            sf::CircleShape ring(ringR);
            ring.setOrigin(ringR, ringR);
            ring.setPosition(pos);
            ring.setFillColor(sf::Color::Transparent);
            ring.setOutlineThickness(1.8f);
            ring.setOutlineColor(outCol);
            window.draw(ring);
        }

        sf::CircleShape circle(nodeRadius);
        circle.setOrigin(nodeRadius, nodeRadius);
        circle.setPosition(pos);
        circle.setFillColor(fillCol);
        circle.setOutlineThickness(outThick);
        circle.setOutlineColor(outCol);
        window.draw(circle);

        if (font != nullptr)
        {
            // Vertex integer ID inside circle
            sf::Text idText;
            idText.setFont(*font);
            idText.setString(to_string(i));
            unsigned int idSize = (unsigned int)(nodeRadius * 1.0f);
            if (idSize < 16) idSize = 16;
            idText.setCharacterSize(idSize);
            idText.setFillColor(sf::Color(248, 244, 238));
            centerText(idText, pos.x, pos.y);
            window.draw(idText);

            // District name pill below circle
            Vertex v = graph->getVertex(i);
            sf::Text labelText;
            labelText.setFont(*font);
            labelText.setString(v.label);
            unsigned int lblSize = (unsigned int)(nodeRadius * 0.72f);
            if (lblSize < 13) lblSize = 13;
            if (lblSize > 20) lblSize = 20;
            labelText.setCharacterSize(lblSize);
            labelText.setLetterSpacing(1.5f);
            labelText.setFillColor(sf::Color(240, 234, 228));

            sf::FloatRect lBounds = labelText.getLocalBounds();
            float lPadX = 8.0f;
            float lPadY = 4.0f;
            float lBoxW = lBounds.width + 2.0f * lPadX;
            float lBoxH = lBounds.height + 2.0f * lPadY + 4.0f;
            float lY = pos.y + nodeRadius + 16.0f;

            sf::RectangleShape labelBg(sf::Vector2f(lBoxW, lBoxH));
            labelBg.setOrigin(lBoxW / 2.0f, lBoxH / 2.0f);
            labelBg.setPosition(pos.x, lY);
            labelBg.setFillColor(sf::Color(10, 6, 8, 225));
            labelBg.setOutlineThickness(1.0f);
            labelBg.setOutlineColor(outCol);
            window.draw(labelBg);

            centerText(labelText, pos.x, lY);
            window.draw(labelText);

            // Second-cue state badge above the circle (e.g., TARGET, SEL, OK, X, HOVER)
            if (badge != "")
            {
                sf::Text badgeText;
                badgeText.setFont(*font);
                badgeText.setString(badge);
                unsigned int bSize = (unsigned int)(nodeRadius * 0.62f);
                if (bSize < 12) bSize = 12;
                badgeText.setCharacterSize(bSize);
                badgeText.setLetterSpacing(1.5f);
                badgeText.setFillColor(sf::Color(12, 8, 10));

                sf::FloatRect bBounds = badgeText.getLocalBounds();
                float bW = bBounds.width + 12.0f;
                float bH = bBounds.height + 8.0f;
                float bY = pos.y - nodeRadius - 15.0f;

                sf::RectangleShape badgePill(sf::Vector2f(bW, bH));
                badgePill.setOrigin(bW / 2.0f, bH / 2.0f);
                badgePill.setPosition(pos.x, bY);
                badgePill.setFillColor(outCol);
                window.draw(badgePill);

                centerText(badgeText, pos.x, bY);
                window.draw(badgeText);
            }

            // Small distance label pill next to vertex when enabled ("INF" when unreached)
            if (showDistances && vertexDistLabels != nullptr && vertexDistLabels[i] != "")
            {
                sf::Text dText;
                dText.setFont(*font);
                dText.setString(vertexDistLabels[i]);
                unsigned int dSize = (unsigned int)(nodeRadius * 0.64f);
                if (dSize < 12) dSize = 12;
                dText.setCharacterSize(dSize);
                dText.setLetterSpacing(1.2f);
                bool isInf = (vertexDistLabels[i] == "INF");
                dText.setFillColor(isInf ? sf::Color(175, 172, 178) : sf::Color(255, 226, 115));

                sf::FloatRect dBounds = dText.getLocalBounds();
                float dW = dBounds.width + 12.0f;
                float dH = dBounds.height + 8.0f;
                float dX = pos.x + nodeRadius + dW / 2.0f + 5.0f;
                float dY = pos.y - nodeRadius * 0.35f;

                sf::RectangleShape dPill(sf::Vector2f(dW, dH));
                dPill.setOrigin(dW / 2.0f, dH / 2.0f);
                dPill.setPosition(dX, dY);
                dPill.setFillColor(sf::Color(14, 10, 14, 235));
                dPill.setOutlineThickness(1.3f);
                dPill.setOutlineColor(isInf ? sf::Color(120, 120, 128) : sf::Color(255, 212, 72));
                window.draw(dPill);

                centerText(dText, dX, dY);
                window.draw(dText);
            }
        }
    }
}
