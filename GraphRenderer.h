#pragma once

#include <SFML/Graphics.hpp>
#include <string>
#include "Graph.h"
using namespace std;

// Vertex visual state codes (Manual Section 6.3, plain const int)
const int VSTATE_NEUTRAL = 0;
const int VSTATE_CURRENT = 1;
const int VSTATE_CANDIDATE = 2;
const int VSTATE_PROCESSED = 3;
const int VSTATE_CORRECT = 4;
const int VSTATE_WRONG = 5;

// Edge visual state codes (Manual Section 6.3, plain const int)
const int ESTATE_NEUTRAL = 0;
const int ESTATE_ACCEPTED = 1;
const int ESTATE_REJECTED = 2;
const int ESTATE_CURRENT = 3;
const int ESTATE_SKIPPED = 4;
const int ESTATE_TRAIL = 5;

class GraphRenderer
{
private:
    Graph* graph;
    const sf::Font* font;

    float canvasX;
    float canvasY;
    float canvasW;
    float canvasH;
    float nodeRadius;

    sf::Vector2f* nodePositions;
    int* vertexStates;
    string* vertexBadges;
    string* vertexDistLabels;
    int vertexCapacity;

    int* edgeStates;
    string* edgeBadges;
    string* edgeFlowLabels;
    int edgeCapacity;

    int hoveredVertex;
    int hoveredEdge;
    int focusVertexA;
    int focusVertexB;
    bool showWeights;
    bool showDistances;
    bool showFlowLabels;

    void initializeEmpty();
    void clearArrays();
    void allocateForGraph();
    void recomputePositions();
    void copyFrom(const GraphRenderer& other);
    void centerText(sf::Text& text, float x, float y) const;
    void drawEdgeLine(sf::RenderWindow& window, sf::Vector2f a, sf::Vector2f b, float thickness, sf::Color color) const;
    void drawArrowhead(sf::RenderWindow& window, sf::Vector2f from, sf::Vector2f to, float radius, sf::Color color) const;

public:
    GraphRenderer()
    {
        initializeEmpty();
    }

    GraphRenderer(const GraphRenderer& other)
    {
        initializeEmpty();
        copyFrom(other);
    }

    GraphRenderer& operator=(const GraphRenderer& other);
    ~GraphRenderer();

    void setFont(const sf::Font* newFont);
    void setArea(float newX, float newY, float newW, float newH);
    void setGraph(Graph* newGraph);

    void clearStates();
    void setVertexState(int v, int state, string badge);
    void clearEdgeStates();
    void setEdgeState(int edgeIndex, int state, string badge);
    void setShowWeights(bool newShowWeights);
    void setShowDistances(bool newShowDistances);
    void setShowFlowLabels(bool newShowFlow);
    void clearFlowLabels();
    void setEdgeFlowLabel(int edgeIndex, string label);
    void clearDistanceLabels();
    void setVertexDistanceLabel(int v, string label);
    void setFocusVertices(int vA, int vB);
    void setHoveredVertex(int v);
    void setHoveredEdge(int edgeIndex);

    int getHoveredVertex() const;
    int getHoveredEdge() const;
    int hitTest(sf::Vector2f point) const;
    int hitTestEdge(sf::Vector2f point) const;
    void draw(sf::RenderWindow& window) const;
};
