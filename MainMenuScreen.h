#ifndef MAINMENUSCREEN_H
#define MAINMENUSCREEN_H

#include <SFML/Graphics.hpp>
#include <string>
using namespace std;

// Results returned by the menu (plain int constants, no enums)
const int MENU_NONE = 0;
const int MENU_START_CAMPAIGN = 1;
const int MENU_EXIT = 2;

const int MENU_BUTTON_COUNT = 3;
const int INSTRUCTION_LINES = 11;
const int ROAD_DASH_COUNT = 7;
const int SKYLINE_BUILDINGS = 15;
const int SKYLINE_WINDOWS = 22;
const int HEADER_NET_NODES = 4;
const int HEADER_NET_EDGES = 3;

class MainMenuScreen
{
private:
    sf::Texture bgTexture;
    sf::Sprite bgSprite;
    sf::Font font;

    sf::Text titleText;
    sf::Text subtitleText;

    sf::RectangleShape buttons[MENU_BUTTON_COUNT];
    sf::Text buttonTexts[MENU_BUTTON_COUNT];
    string buttonLabels[MENU_BUTTON_COUNT];

    // classy city/streets architectural box & accents
    sf::RectangleShape dimPanel;
    sf::ConvexShape panelShadow;
    sf::ConvexShape panelOuterGlow;
    sf::ConvexShape panelBody;
    sf::ConvexShape panelInnerFrame;
    sf::RectangleShape panelLeftRail;
    sf::CircleShape railNodes[2];
    sf::RectangleShape topAccentBeam;
    sf::RectangleShape cornerBrackets[8];
    sf::RectangleShape bevelHighlights[2];
    sf::RectangleShape screenBrackets[4];

    // escape-network mini-constellation in box header
    sf::CircleShape headerNodes[HEADER_NET_NODES];
    sf::RectangleShape headerEdges[HEADER_NET_EDGES];

    // street dashed road-stripe divider
    sf::RectangleShape curbTop;
    sf::RectangleShape curbBottom;
    sf::RectangleShape roadDashes[ROAD_DASH_COUNT];

    // sleek chamfered street-plate buttons & route markers
    sf::ConvexShape buttonPlates[MENU_BUTTON_COUNT];
    sf::RectangleShape buttonAccents[MENU_BUTTON_COUNT];
    sf::CircleShape buttonNodes[MENU_BUTTON_COUNT];
    sf::CircleShape buttonNodeHalos[MENU_BUTTON_COUNT];
    sf::RectangleShape buttonChevronTop[MENU_BUTTON_COUNT];
    sf::RectangleShape buttonChevronBot[MENU_BUTTON_COUNT];
    sf::RectangleShape routeRail;
    float buttonBaseX[MENU_BUTTON_COUNT];
    float buttonBaseY[MENU_BUTTON_COUNT];
    float hoverAnim[MENU_BUTTON_COUNT];

    // built-in architectural city skyline at bottom of the box
    sf::RectangleShape skylineBuildings[SKYLINE_BUILDINGS];
    sf::RectangleShape skylineWindows[SKYLINE_WINDOWS];
    float windowPhase[SKYLINE_WINDOWS];
    sf::RectangleShape skylineStreetLine;
    sf::CircleShape skylineRouteDots[3];

    float panelX;
    float panelY;
    float panelW;
    float panelH;
    float topRailLeft;
    float topRailWidth;

    sf::RectangleShape helpBackdrop;
    sf::RectangleShape helpPanel;
    sf::Text helpTitle;
    sf::Text helpLines[INSTRUCTION_LINES];
    sf::Text helpHint;

    sf::Clock clock;
    int selected;
    int result;
    bool showHelp;

    float windowW;
    float windowH;

    void centerText(sf::Text& text, float x, float y);
    void alignTextLeft(sf::Text& text, float x, float y);
    void fitTextWidth(sf::Text& text, float maxWidth);
    void buildChamferBox(sf::ConvexShape& shape, float x, float y, float w, float h, float cutTL, float cutTR, float cutBR, float cutBL);
    void setupLineSegment(sf::RectangleShape& line, sf::Vector2f a, sf::Vector2f b, float thickness, sf::Color color);
    void fitBackground();
    void setupBoxDesign();
    void setupSkyline(float leftX, float rightX, float baselineY);
    void setupHelp();
    void activate(int index);

public:
    MainMenuScreen(float width, float height)
    {
        windowW = width;
        windowH = height;
        selected = 0;
        result = MENU_NONE;
        showHelp = false;
        panelX = 0.0f;
        panelY = 0.0f;
        panelW = 0.0f;
        panelH = 0.0f;
        topRailLeft = 0.0f;
        topRailWidth = 0.0f;
        buttonLabels[0] = "START CAMPAIGN";
        buttonLabels[1] = "INSTRUCTIONS";
        buttonLabels[2] = "EXIT";
        for (int i = 0; i < MENU_BUTTON_COUNT; i++)
        {
            buttonBaseX[i] = 0.0f;
            buttonBaseY[i] = 0.0f;
            hoverAnim[i] = (i == 0) ? 1.0f : 0.0f;
        }
        for (int i = 0; i < SKYLINE_WINDOWS; i++)
        {
            windowPhase[i] = 0.0f;
        }
    }

    bool load();
    void handleEvent(const sf::Event& event, const sf::RenderWindow& window);
    void update();
    void draw(sf::RenderWindow& window);

    int getResult() { return result; }
    void resetResult() { result = MENU_NONE; }
};

#endif
