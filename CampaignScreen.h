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

class CampaignScreen
{
private:
    float windowW;
    float windowH;

    sf::Font font;
    sf::Texture* bgTexture;
    sf::Sprite bgSprite;
    bool bgLoaded;

    // Borrowed pointer to session ScoreManager
    ScoreManager* scoreManager;

    // 10 campaign stops metadata allocated dynamically with new[]
    int stopCount;
    int* stopActs;
    string* stopCodes;
    string* stopTitles;
    sf::Vector2f* stopPositions;
    sf::RectangleShape* stopCards;

    sf::RectangleShape backButton;
    sf::Text backButtonText;
    bool backHovered;

    int hoveredStop;
    int selectedLevelIndex;
    int action;

    void initEmpty();
    void clearMemory();
    void allocateStops();
    void copyFrom(const CampaignScreen& other);
    void fitBackground();
    void setupLayout();
    void centerText(sf::Text& text, float x, float y) const;
    void drawStreetSegment(sf::RenderWindow& window, sf::Vector2f a, sf::Vector2f b, bool unlocked) const;
    void drawMiniStar(sf::RenderWindow& window, float cx, float cy, float outerR, bool filled) const;
    int getStopStatus(int index) const;
    int getStopStars(int index) const;

public:
    CampaignScreen(float width, float height)
    {
        initEmpty();
        windowW = width;
        windowH = height;
        allocateStops();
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
    void handleEvent(const sf::Event& event, const sf::RenderWindow& window);
    void update();
    void draw(sf::RenderWindow& window) const;

    int getAction() const;
    int getSelectedLevelIndex() const;
    void resetAction();
};
