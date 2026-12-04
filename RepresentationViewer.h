#pragma once

#include <SFML/Graphics.hpp>
#include <string>
#include "Graph.h"
using namespace std;

// Representation tab codes (plain const int, no enums)
const int TAB_LIST = 0;
const int TAB_MATRIX = 1;
const int TAB_EDGES = 2;

class RepresentationViewer
{
private:
    Graph* graph;
    const sf::Font* font;

    float panelX;
    float panelY;
    float panelW;
    float panelH;

    int activeTab;
    int hoveredTab;
    int highlightVertex;
    int highlightRow;
    int highlightCol;
    bool listOnlyMode;

    sf::RectangleShape* tabButtons;
    sf::Text* tabTexts;
    string* tabLabels;
    int tabCount;

    void initEmpty();
    void clearTabs();
    void allocateTabs();
    void layoutTabs();
    void copyFrom(const RepresentationViewer& other);
    void centerText(sf::Text& text, float x, float y) const;
    string makeShortLabel(string fullLabel) const;

    void drawAdjacencyList(sf::RenderWindow& window, float contentX, float contentY, float contentW, float contentH) const;
    void drawAdjacencyMatrix(sf::RenderWindow& window, float contentX, float contentY, float contentW, float contentH) const;
    void drawEdgeList(sf::RenderWindow& window, float contentX, float contentY, float contentW, float contentH) const;

public:
    RepresentationViewer()
    {
        initEmpty();
        allocateTabs();
    }

    RepresentationViewer(const RepresentationViewer& other)
    {
        initEmpty();
        copyFrom(other);
    }

    RepresentationViewer& operator=(const RepresentationViewer& other);
    ~RepresentationViewer();

    void setFont(const sf::Font* newFont);
    void setArea(float newX, float newY, float newW, float newH);
    void setGraph(Graph* newGraph);
    void setHighlight(int vertexId, int rowId, int colId);
    void setActiveTab(int newTab);
    void setListOnlyMode(bool enabled);
    int getActiveTab() const;

    void handleEvent(const sf::Event& event, const sf::RenderWindow& window);
    void draw(sf::RenderWindow& window) const;
};
