#include "RepresentationViewer.h"
using namespace std;

void RepresentationViewer::initEmpty()
{
    graph = nullptr;
    font = nullptr;
    panelX = 0.0f;
    panelY = 0.0f;
    panelW = 400.0f;
    panelH = 300.0f;
    activeTab = TAB_LIST;
    hoveredTab = -1;
    highlightVertex = -1;
    highlightRow = -1;
    highlightCol = -1;
    tabButtons = nullptr;
    tabTexts = nullptr;
    tabLabels = nullptr;
    tabCount = 0;
}

void RepresentationViewer::clearTabs()
{
    delete[] tabButtons;
    tabButtons = nullptr;

    delete[] tabTexts;
    tabTexts = nullptr;

    delete[] tabLabels;
    tabLabels = nullptr;

    tabCount = 0;
}

void RepresentationViewer::allocateTabs()
{
    clearTabs();
    tabCount = 3;
    tabButtons = new sf::RectangleShape[tabCount];
    tabTexts = new sf::Text[tabCount];
    tabLabels = new string[tabCount];

    tabLabels[TAB_LIST] = "LIST";
    tabLabels[TAB_MATRIX] = "MATRIX";
    tabLabels[TAB_EDGES] = "EDGES";
}

void RepresentationViewer::copyFrom(const RepresentationViewer& other)
{
    graph = other.graph;
    font = other.font;
    panelX = other.panelX;
    panelY = other.panelY;
    panelW = other.panelW;
    panelH = other.panelH;
    activeTab = other.activeTab;
    hoveredTab = other.hoveredTab;
    highlightVertex = other.highlightVertex;
    highlightRow = other.highlightRow;
    highlightCol = other.highlightCol;

    allocateTabs();
    layoutTabs();
}

RepresentationViewer& RepresentationViewer::operator=(const RepresentationViewer& other)
{
    if (this == &other)
    {
        return *this;
    }
    clearTabs();
    copyFrom(other);
    return *this;
}

RepresentationViewer::~RepresentationViewer()
{
    clearTabs();
}

void RepresentationViewer::centerText(sf::Text& text, float x, float y) const
{
    sf::FloatRect bounds = text.getLocalBounds();
    text.setOrigin(bounds.left + bounds.width / 2.0f, bounds.top + bounds.height / 2.0f);
    text.setPosition(x, y);
}

void RepresentationViewer::layoutTabs()
{
    if (tabButtons == nullptr || tabTexts == nullptr || tabCount <= 0)
    {
        return;
    }

    float pad = 10.0f;
    float gap = 6.0f;
    float tabH = panelH * 0.13f;
    if (tabH < 28.0f) tabH = 28.0f;
    if (tabH > 38.0f) tabH = 38.0f;

    float totalW = panelW - 2.0f * pad - gap * (float)(tabCount - 1);
    float tabW = totalW / (float)tabCount;

    for (int i = 0; i < tabCount; i++)
    {
        float tx = panelX + pad + (float)i * (tabW + gap);
        float ty = panelY + pad;

        tabButtons[i].setSize(sf::Vector2f(tabW, tabH));
        tabButtons[i].setPosition(tx, ty);

        if (font != nullptr)
        {
            tabTexts[i].setFont(*font);
            tabTexts[i].setString(tabLabels[i]);
            unsigned int tSize = (unsigned int)(tabH * 0.58f);
            if (tSize < 14) tSize = 14;
            tabTexts[i].setCharacterSize(tSize);
            tabTexts[i].setLetterSpacing(2.5f);
            centerText(tabTexts[i], tx + tabW / 2.0f, ty + tabH / 2.0f);
        }
    }
}

void RepresentationViewer::setFont(const sf::Font* newFont)
{
    font = newFont;
    layoutTabs();
}

void RepresentationViewer::setArea(float newX, float newY, float newW, float newH)
{
    panelX = newX;
    panelY = newY;
    panelW = newW;
    panelH = newH;
    layoutTabs();
}

void RepresentationViewer::setGraph(Graph* newGraph)
{
    graph = newGraph;
}

void RepresentationViewer::setHighlight(int vertexId, int rowId, int colId)
{
    highlightVertex = vertexId;
    highlightRow = rowId;
    highlightCol = colId;
}

void RepresentationViewer::setActiveTab(int newTab)
{
    if (newTab >= 0 && newTab < tabCount)
    {
        activeTab = newTab;
    }
}

int RepresentationViewer::getActiveTab() const
{
    return activeTab;
}

void RepresentationViewer::handleEvent(const sf::Event& event, const sf::RenderWindow& window)
{
    if (tabButtons == nullptr)
    {
        return;
    }

    if (event.type == sf::Event::MouseMoved)
    {
        sf::Vector2f mouse = window.mapPixelToCoords(sf::Vector2i(event.mouseMove.x, event.mouseMove.y));
        hoveredTab = -1;
        for (int i = 0; i < tabCount; i++)
        {
            if (tabButtons[i].getGlobalBounds().contains(mouse))
            {
                hoveredTab = i;
                break;
            }
        }
    }
    else if (event.type == sf::Event::MouseButtonPressed && event.mouseButton.button == sf::Mouse::Left)
    {
        sf::Vector2f mouse = window.mapPixelToCoords(sf::Vector2i(event.mouseButton.x, event.mouseButton.y));
        for (int i = 0; i < tabCount; i++)
        {
            if (tabButtons[i].getGlobalBounds().contains(mouse))
            {
                activeTab = i;
                break;
            }
        }
    }
}

void RepresentationViewer::drawAdjacencyList(sf::RenderWindow& window, float contentX, float contentY, float contentW, float contentH) const
{
    int V = graph->getVertexCount();
    if (V <= 0 || font == nullptr)
    {
        return;
    }

    float rowH = contentH / (float)V;
    if (rowH > 34.0f) rowH = 34.0f;
    unsigned int textSize = (unsigned int)(rowH * 0.58f);
    if (textSize < 13) textSize = 13;
    if (textSize > 20) textSize = 20;

    for (int v = 0; v < V; v++)
    {
        float ry = contentY + (float)v * rowH;
        bool isHi = (v == highlightVertex || v == highlightRow || v == highlightCol);

        sf::RectangleShape rowBg(sf::Vector2f(contentW, rowH - 3.0f));
        rowBg.setPosition(contentX, ry);
        if (isHi)
        {
            rowBg.setFillColor(sf::Color(165, 122, 24, 95));
            rowBg.setOutlineThickness(1.4f);
            rowBg.setOutlineColor(sf::Color(250, 208, 72));
        }
        else
        {
            rowBg.setFillColor(sf::Color(22, 12, 15, 165));
            rowBg.setOutlineThickness(0.8f);
            rowBg.setOutlineColor(sf::Color(110, 20, 24, 90));
        }
        window.draw(rowBg);

        Vertex vert = graph->getVertex(v);
        string line = (isHi ? "> " : "  ") + to_string(v) + " " + vert.label + ":  ";
        int deg = graph->getNeighbourCount(v);
        if (deg == 0)
        {
            line += "(none)";
        }
        for (int k = 0; k < deg; k++)
        {
            if (k > 0)
            {
                line += ", ";
            }
            int nb = graph->getNeighbour(v, k);
            line += to_string(nb) + " (" + graph->getVertex(nb).label + ")";
        }

        sf::Text rowText;
        rowText.setFont(*font);
        rowText.setString(line);
        rowText.setCharacterSize(textSize);
        rowText.setLetterSpacing(1.0f);
        rowText.setFillColor(isHi ? sf::Color(255, 238, 175) : sf::Color(228, 220, 214));

        // Shrink slightly if a long row exceeds the panel width
        sf::FloatRect bounds = rowText.getLocalBounds();
        float maxW = contentW - 14.0f;
        if (bounds.width > maxW && bounds.width > 1.0f)
        {
            unsigned int shrunk = (unsigned int)((float)textSize * (maxW / bounds.width));
            if (shrunk < 11) shrunk = 11;
            rowText.setCharacterSize(shrunk);
            bounds = rowText.getLocalBounds();
        }
        rowText.setOrigin(bounds.left, bounds.top + bounds.height / 2.0f);
        rowText.setPosition(contentX + 7.0f, ry + (rowH - 3.0f) / 2.0f);
        window.draw(rowText);
    }
}

void RepresentationViewer::drawAdjacencyMatrix(sf::RenderWindow& window, float contentX, float contentY, float contentW, float contentH) const
{
    int V = graph->getVertexCount();
    if (V <= 0 || font == nullptr)
    {
        return;
    }

    int gridN = V + 1;
    float cellW = contentW / (float)gridN;
    float cellH = contentH / (float)gridN;
    float cellSize = (cellW < cellH) ? cellW : cellH;
    float gridW = cellSize * (float)gridN;
    float gridH = cellSize * (float)gridN;
    float startX = contentX + (contentW - gridW) / 2.0f;
    float startY = contentY + (contentH - gridH) / 2.0f;

    unsigned int txtSize = (unsigned int)(cellSize * 0.56f);
    if (txtSize < 12) txtSize = 12;
    if (txtSize > 22) txtSize = 22;

    // Column headers (top row)
    for (int c = 0; c < V; c++)
    {
        float cx = startX + (float)(c + 1) * cellSize;
        bool colHi = (c == highlightCol || c == highlightVertex);

        sf::RectangleShape hdr(sf::Vector2f(cellSize - 2.0f, cellSize - 2.0f));
        hdr.setPosition(cx, startY);
        hdr.setFillColor(colHi ? sf::Color(150, 110, 20, 140) : sf::Color(35, 12, 16, 210));
        hdr.setOutlineThickness(1.0f);
        hdr.setOutlineColor(colHi ? sf::Color(250, 208, 72) : sf::Color(160, 26, 26, 140));
        window.draw(hdr);

        sf::Text t;
        t.setFont(*font);
        t.setString(to_string(c));
        t.setCharacterSize(txtSize);
        t.setFillColor(sf::Color(248, 240, 232));
        centerText(t, cx + (cellSize - 2.0f) / 2.0f, startY + (cellSize - 2.0f) / 2.0f);
        window.draw(t);
    }

    // Row headers and 0/1 cells
    for (int r = 0; r < V; r++)
    {
        float ry = startY + (float)(r + 1) * cellSize;
        bool rowHi = (r == highlightRow || r == highlightVertex);

        sf::RectangleShape rhdr(sf::Vector2f(cellSize - 2.0f, cellSize - 2.0f));
        rhdr.setPosition(startX, ry);
        rhdr.setFillColor(rowHi ? sf::Color(150, 110, 20, 140) : sf::Color(35, 12, 16, 210));
        rhdr.setOutlineThickness(1.0f);
        rhdr.setOutlineColor(rowHi ? sf::Color(250, 208, 72) : sf::Color(160, 26, 26, 140));
        window.draw(rhdr);

        sf::Text rt;
        rt.setFont(*font);
        rt.setString(to_string(r));
        rt.setCharacterSize(txtSize);
        rt.setFillColor(sf::Color(248, 240, 232));
        centerText(rt, startX + (cellSize - 2.0f) / 2.0f, ry + (cellSize - 2.0f) / 2.0f);
        window.draw(rt);

        for (int c = 0; c < V; c++)
        {
            float cx = startX + (float)(c + 1) * cellSize;
            int val = graph->getMatrixCell(r, c);
            bool exactCell = (r == highlightRow && c == highlightCol);
            bool bandHi = (r == highlightVertex || c == highlightVertex || r == highlightRow || c == highlightCol);

            sf::RectangleShape cell(sf::Vector2f(cellSize - 2.0f, cellSize - 2.0f));
            cell.setPosition(cx, ry);

            if (exactCell)
            {
                cell.setFillColor(sf::Color(185, 138, 24, 195));
                cell.setOutlineThickness(2.2f);
                cell.setOutlineColor(sf::Color(255, 222, 95));
            }
            else if (bandHi)
            {
                cell.setFillColor(val == 1 ? sf::Color(46, 116, 128, 175) : sf::Color(55, 42, 22, 135));
                cell.setOutlineThickness(1.0f);
                cell.setOutlineColor(sf::Color(220, 178, 65, 150));
            }
            else
            {
                cell.setFillColor(val == 1 ? sf::Color(30, 74, 82, 165) : sf::Color(18, 12, 15, 180));
                cell.setOutlineThickness(0.8f);
                cell.setOutlineColor(sf::Color(90, 24, 28, 100));
            }
            window.draw(cell);

            sf::Text vt;
            vt.setFont(*font);
            vt.setString(to_string(val));
            vt.setCharacterSize(txtSize);
            vt.setFillColor(val == 1 ? sf::Color(245, 245, 240) : sf::Color(145, 140, 138));
            centerText(vt, cx + (cellSize - 2.0f) / 2.0f, ry + (cellSize - 2.0f) / 2.0f);
            window.draw(vt);
        }
    }
}

void RepresentationViewer::drawEdgeList(sf::RenderWindow& window, float contentX, float contentY, float contentW, float contentH) const
{
    int E = graph->getEdgeCount();
    if (E <= 0 || font == nullptr)
    {
        return;
    }

    float rowH = contentH / (float)E;
    if (rowH > 28.0f) rowH = 28.0f;
    unsigned int textSize = (unsigned int)(rowH * 0.62f);
    if (textSize < 12) textSize = 12;
    if (textSize > 19) textSize = 19;

    for (int i = 0; i < E; i++)
    {
        Edge e = graph->getEdge(i);
        float ry = contentY + (float)i * rowH;

        bool matchPair = (highlightRow >= 0 && highlightCol >= 0) &&
            ((e.from == highlightRow && e.to == highlightCol) || (e.from == highlightCol && e.to == highlightRow));
        bool matchVert = (highlightVertex >= 0) && (e.from == highlightVertex || e.to == highlightVertex);
        bool isHi = matchPair || matchVert;

        sf::RectangleShape rowBg(sf::Vector2f(contentW, rowH - 2.5f));
        rowBg.setPosition(contentX, ry);
        if (isHi)
        {
            rowBg.setFillColor(sf::Color(165, 122, 24, 95));
            rowBg.setOutlineThickness(1.3f);
            rowBg.setOutlineColor(sf::Color(250, 208, 72));
        }
        else
        {
            rowBg.setFillColor(sf::Color(22, 12, 15, 165));
            rowBg.setOutlineThickness(0.8f);
            rowBg.setOutlineColor(sf::Color(110, 20, 24, 90));
        }
        window.draw(rowBg);

        string arrow = e.directed ? " -> " : " -- ";
        string line = (isHi ? "> " : "  ") + string("E") + to_string(e.id) + ":  " +
            to_string(e.from) + " " + graph->getVertex(e.from).label + arrow +
            to_string(e.to) + " " + graph->getVertex(e.to).label + "   [W=" + to_string(e.weight) + "]";

        sf::Text et;
        et.setFont(*font);
        et.setString(line);
        et.setCharacterSize(textSize);
        et.setLetterSpacing(1.0f);
        et.setFillColor(isHi ? sf::Color(255, 238, 175) : sf::Color(228, 220, 214));

        sf::FloatRect bounds = et.getLocalBounds();
        float maxW = contentW - 14.0f;
        if (bounds.width > maxW && bounds.width > 1.0f)
        {
            unsigned int shrunk = (unsigned int)((float)textSize * (maxW / bounds.width));
            if (shrunk < 11) shrunk = 11;
            et.setCharacterSize(shrunk);
            bounds = et.getLocalBounds();
        }
        et.setOrigin(bounds.left, bounds.top + bounds.height / 2.0f);
        et.setPosition(contentX + 7.0f, ry + (rowH - 2.5f) / 2.0f);
        window.draw(et);
    }
}

void RepresentationViewer::draw(sf::RenderWindow& window) const
{
    sf::RectangleShape panel(sf::Vector2f(panelW, panelH));
    panel.setPosition(panelX, panelY);
    panel.setFillColor(sf::Color(10, 6, 8, 224));
    panel.setOutlineThickness(1.8f);
    panel.setOutlineColor(sf::Color(200, 26, 24, 175));
    window.draw(panel);

    if (tabButtons == nullptr || tabTexts == nullptr)
    {
        return;
    }

    float tabBottom = panelY + 46.0f;
    for (int i = 0; i < tabCount; i++)
    {
        sf::RectangleShape btn = tabButtons[i];
        sf::Text txt = tabTexts[i];

        if (i == activeTab)
        {
            btn.setFillColor(sf::Color(175, 18, 20, 235));
            btn.setOutlineThickness(2.0f);
            btn.setOutlineColor(sf::Color(255, 210, 80));
            txt.setFillColor(sf::Color(255, 248, 238));
        }
        else if (i == hoveredTab)
        {
            btn.setFillColor(sf::Color(110, 14, 18, 220));
            btn.setOutlineThickness(1.5f);
            btn.setOutlineColor(sf::Color(226, 30, 24));
            txt.setFillColor(sf::Color(242, 235, 228));
        }
        else
        {
            btn.setFillColor(sf::Color(24, 10, 12, 210));
            btn.setOutlineThickness(1.2f);
            btn.setOutlineColor(sf::Color(130, 20, 24, 160));
            txt.setFillColor(sf::Color(195, 185, 180));
        }

        window.draw(btn);
        window.draw(txt);

        // Active underline indicator (second cue beyond colour)
        if (i == activeTab)
        {
            sf::FloatRect b = btn.getGlobalBounds();
            sf::RectangleShape bar(sf::Vector2f(b.width, 3.0f));
            bar.setPosition(b.left, b.top + b.height - 3.0f);
            bar.setFillColor(sf::Color(255, 210, 80));
            window.draw(bar);
        }
        tabBottom = btn.getPosition().y + btn.getSize().y;
    }

    if (graph == nullptr)
    {
        return;
    }

    float contentX = panelX + 12.0f;
    float contentY = tabBottom + 10.0f;
    float contentW = panelW - 24.0f;
    float contentH = (panelY + panelH - 12.0f) - contentY;

    if (activeTab == TAB_LIST)
    {
        drawAdjacencyList(window, contentX, contentY, contentW, contentH);
    }
    else if (activeTab == TAB_MATRIX)
    {
        drawAdjacencyMatrix(window, contentX, contentY, contentW, contentH);
    }
    else if (activeTab == TAB_EDGES)
    {
        drawEdgeList(window, contentX, contentY, contentW, contentH);
    }
}
