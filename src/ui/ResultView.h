#pragma once

#include <SFML/Graphics.hpp>
#include <string>
#include "engine/LevelManager.h"
#include "levels/Level1_1.h"
#include "levels/Level1_2.h"
#include "levels/Level2_1.h"
#include "levels/Level2_2.h"
#include "levels/Level3_1.h"
#include "levels/Level3_2.h"
#include "levels/Level4_1.h"
#include "levels/Level4_2.h"
#include "levels/Level5_1.h"
#include "levels/Level5_2.h"
using namespace std;

const int RESULT_NONE = 0;
const int RESULT_RETRY = 1;
const int RESULT_BACK = 2;
const int RESULT_NEXT = 3;

class ResultView
{
private:
    const sf::Font* font;

    float windowW;
    float windowH;

    bool won;
    int stars;
    int mistakes;
    int heat;
    int maxHeat;
    string levelTitle;

    string* questionLines;
    string* refLines;
    string* expLines;
    int lineCount;

    sf::RectangleShape* buttons;
    sf::Text* buttonTexts;
    string* buttonLabels;
    bool* buttonEnabled;
    int buttonCount;
    int hoveredButton;

    void initializeEmpty();
    void clearMemory();
    void allocateButtons();
    void layoutButtons();
    void copyFrom(const ResultView& other);
    void centerText(sf::Text& text, float x, float y) const;
    void drawSummaryLine(sf::RenderWindow& window, string text, float x, float y, float maxW, unsigned int baseSize, sf::Color color) const;
    void drawStarShape(sf::RenderWindow& window, float cx, float cy, float outerR, bool filled) const;

public:
    ResultView()
    {
        initializeEmpty();
        allocateButtons();
    }

    ResultView(const ResultView& other)
    {
        initializeEmpty();
        copyFrom(other);
    }

    ResultView& operator=(const ResultView& other);
    ~ResultView();

    void setFont(const sf::Font* newFont);
    void setWindowSize(float newW, float newH);
    void setNextLevelAvailable(bool available);
    void populate(const Level1_1* logic);
    void populate(const Level1_2* logic12);
    void populate(const Level2_1* logic21);
    void populate(const Level2_2* logic22);
    void populate(const Level5_1* logic51);
    void populate(const Level5_2* logic52);
    void populate(const KruskalGame* logic31);
    void populate(const PrimGame* logic32);
    void populate(const TopoGame* logic41);
    void populate(const BipartiteGame* logic42);

    int handleEvent(const sf::Event& event, const sf::RenderWindow& window);
    void draw(sf::RenderWindow& window) const;
};
