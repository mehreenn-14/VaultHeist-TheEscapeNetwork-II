#pragma once

#include <SFML/Graphics.hpp>
#include <string>
#include "ScoreManager.h"
using namespace std;

// Campaign stop status codes (plain const int, no enums)
const int STOP_LOCKED = 0;
const int STOP_AVAILABLE = 1;
const int STOP_COMPLETED = 2;

// CampaignScreen action codes
const int CAMPAIGN_ACTION_NONE = 0;
const int CAMPAIGN_ACTION_BACK = 1;
const int CAMPAIGN_ACTION_PLAY_LEVEL = 2;

// Number of implemented campaign levels (1.1, 1.2, 2.1, 2.2)
const int IMPLEMENTED_LEVELS = 4;

class CampaignScreen
{
private:
    float windowW;
    float windowH;

    // Map geometry & vertical scroll state (map image is 1920 x 3600)
    float mapWidth;
    float mapHeight;
    float mapScale;
    float scrollY;
    float maxScrollY;

    sf::Font font;
    sf::Texture* bgTexture;
    sf::Sprite bgSprite;
    bool bgLoaded;

    // Borrowed pointer to session ScoreManager
    ScoreManager* scoreManager;

    // Route polyline points (13 map-pixel points, allocated dynamically with new[])
    int routePointCount;
    sf::Vector2f* routePoints;

    // 10 campaign stops metadata allocated dynamically with new[]
    int stopCount;
    int* stopActs;
    string* stopCodes;
    string* stopTitles;
    sf::Vector2f* stopMapPos;
    int* stopSegment;
    bool* stopLabelLeft;

    // Fixed UI top and bottom bars
    float topBarH;
    float botBarH;
    sf::RectangleShape backButton;
    sf::Text backButtonText;
    bool backHovered;

    int hoveredStop;
    int selectedLevelIndex;
    int action;

    void initEmpty();
    void clearMemory();
    void allocateMapData();
    void copyFrom(const CampaignScreen& other);
    void setupFixedUI();
    void clampScroll();
    sf::Vector2f mapToScreen(sf::Vector2f mapPt) const;
    sf::FloatRect getStopPlateRect(int index) const;
    int hitTestStop(sf::Vector2f mouse) const;
    void centerText(sf::Text& text, float x, float y) const;
    void drawThickLine(sf::RenderWindow& window, sf::Vector2f p1, sf::Vector2f p2, float thickness, sf::Color color) const;
    void drawCheckMark(sf::RenderWindow& window, sf::Vector2f center, float size, sf::Color color) const;
    void drawPadlock(sf::RenderWindow& window, sf::Vector2f center, float size, sf::Color color) const;
    void drawMiniStar(sf::RenderWindow& window, float cx, float cy, float outerR, bool filled) const;
    void drawTerminal(sf::RenderWindow& window, sf::Vector2f mapPt, string labelText, sf::Color ringCol) const;
    int getStopStatus(int index) const;
    int getStopStars(int index) const;

public:
    CampaignScreen(float width, float height)
    {
        initEmpty();
        windowW = width;
        windowH = height;
        allocateMapData();
    }

    CampaignScreen(const CampaignScreen& other)
    {
        initEmpty();
        copyFrom(other);
    }

    CampaignScreen& operator=(const CampaignScreen& other);
    ~CampaignScreen();

    void setScoreManager(ScoreManager* newScoreManager);
    bool load();
    void focusActiveStop();
    void handleEvent(const sf::Event& event, const sf::RenderWindow& window);
    void update();
    void draw(sf::RenderWindow& window) const;

    int getAction() const;
    int getSelectedLevelIndex() const;
    void resetAction();
};
