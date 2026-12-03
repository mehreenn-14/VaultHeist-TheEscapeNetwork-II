#ifndef STARTUPSCREEN_H
#define STARTUPSCREEN_H

#include <SFML/Graphics.hpp>
#include <string>
using namespace std;

// Loading stages (plain int constants, no enums)
const int STAGE_LOADING = 0;
const int STAGE_READY = 1;

const int BORDER_BEAM_STEPS = 72;
const int BORDER_MAX_VERTS = 180;
const int BORDER_GLOW_LAYERS = 4;
const int BORDER_HEAD_RINGS = 6;

class StartupScreen
{
private:
    sf::Texture bgTexture;
    sf::Sprite bgSprite;
    sf::Font font;

    sf::Text titleText;
    sf::Text subtitleText;
    sf::Text loadingText;
    sf::Text buttonText;

    sf::RectangleShape barBack;
    sf::RectangleShape barFill;
    sf::RectangleShape button;
    sf::RectangleShape dimPanel;

    // glowing red boundary line around the screen borders
    sf::RectangleShape borderTrack;
    sf::Vertex borderStrips[BORDER_GLOW_LAYERS][BORDER_MAX_VERTS];
    int borderVertCounts[BORDER_GLOW_LAYERS];
    sf::CircleShape borderHeadGlow[BORDER_HEAD_RINGS];
    float borderPad;

    sf::Clock clock;
    float loadTime;
    float progress;
    int stage;
    bool startPressed;
    bool hovering;

    float windowW;
    float windowH;

    void centerText(sf::Text& text, float x, float y);
    void fitBackground();
    void setupBorderGlow();
    void updateBorderGlow(float t);
    void getBorderPoint(float dist, float halfThick, sf::Vector2f& outerPt, sf::Vector2f& innerPt);
    void getCornerPoint(int cornerIndex, float halfThick, sf::Vector2f& outerPt, sf::Vector2f& innerPt);
    int getBorderEdge(float dist);

public:
    StartupScreen(float width, float height)
    {
        windowW = width;
        windowH = height;
        loadTime = 3.0f;
        progress = 0.0f;
        stage = STAGE_LOADING;
        startPressed = false;
        hovering = false;
        borderPad = 10.0f;
        for (int i = 0; i < BORDER_GLOW_LAYERS; i++)
        {
            borderVertCounts[i] = 0;
        }
    }

    bool load();
    void handleEvent(const sf::Event& event, const sf::RenderWindow& window);
    void update();
    void draw(sf::RenderWindow& window);

    bool isStartPressed() { return startPressed; }
    int getStage() { return stage; }
};

#endif
