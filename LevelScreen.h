#pragma once

#include <SFML/Graphics.hpp>
#include <string>
#include "LevelManager.h"
#include "level1_1.h"
#include "GraphRenderer.h"
#include "RepresentationViewer.h"
#include "QuestionBox.h"
#include "ResultView.h"
using namespace std;

// LevelScreen action codes (plain const int, no enums)
const int LEVEL_ACTION_NONE = 0;
const int LEVEL_ACTION_BACK = 1;

// Bottom control button indices
const int CTRL_RUN = 0;
const int CTRL_STEP = 1;
const int CTRL_RESTART = 2;
const int CTRL_BACK = 3;

class LevelScreen
{
private:
    float windowW;
    float windowH;

    sf::Font font;
    sf::Texture* bgTextures;
    int bgTextureCount;
    sf::Sprite bgSprite;
    bool bgLoaded;

    // Bottom control buttons allocated dynamically (new[] / delete[])
    sf::RectangleShape* controlButtons;
    sf::Text* controlTexts;
    string* controlLabels;
    bool* controlEnabled;
    int controlCount;
    int hoveredControl;

    // Sub-views
    GraphRenderer graphRenderer;
    RepresentationViewer repViewer;
    QuestionBox questionBox;
    ResultView resultView;

    // Borrowed pointers (owned by caller / LevelManager)
    LevelData* levelData;
    Level1_1* logic;

    // Layout boxes
    float topBarX, topBarY, topBarW, topBarH;
    float botBarX, botBarY, botBarW, botBarH;

    int action;
    bool hasError;
    string errorMessage;
    bool resultPopulated;
    bool completedThisSession;
    int bestStarsEarned;

    void initEmpty();
    void clearDynamicMemory();
    void allocateDynamicMemory();
    void copyFrom(const LevelScreen& other);
    void fitBackground();
    void setupLayout();
    void centerText(sf::Text& text, float x, float y) const;
    void syncVisuals();
    void drawTopBar(sf::RenderWindow& window) const;
    void drawBottomBar(sf::RenderWindow& window) const;
    void drawErrorOverlay(sf::RenderWindow& window) const;

public:
    LevelScreen(float width, float height)
    {
        initEmpty();
        windowW = width;
        windowH = height;
        allocateDynamicMemory();
    }

    LevelScreen(const LevelScreen& other)
    {
        initEmpty();
        copyFrom(other);
    }

    LevelScreen& operator=(const LevelScreen& other);
    ~LevelScreen();

    bool load();
    void startLevel(LevelData* newData, Level1_1* newLogic);
    void showError(string newErrorMessage);

    void handleEvent(const sf::Event& event, const sf::RenderWindow& window);
    void update();
    void draw(sf::RenderWindow& window) const;

    int getAction() const;
    void resetAction();
    bool isLevelCompleted() const;
    int getEarnedStars() const;
};
