#pragma once

#include <SFML/Graphics.hpp>
#include <string>
#include "LevelManager.h"
#include "level1_1.h"
#include "Level1_2.h"
#include "Level2_1.h"
#include "Level2_2.h"
#include "Level5_1.h"
#include "Level5_2.h"
using namespace std;

// Result view action codes (plain const int, no enums)
const int RESULT_NONE = 0;
const int RESULT_RETRY = 1;
const int RESULT_BACK = 2;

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

    // Dynamically allocated summary rows (three separate lines per entry)
    string* questionLines;
    string* refLines;
    string* expLines;
    int lineCount;

    // Dynamically allocated buttons: RETRY, BACK, NEXT LEVEL (disabled)
    sf::RectangleShape* buttons;
    sf::Text* buttonTexts;
    string* buttonLabels;
    bool* buttonEnabled;
    int buttonCount;
    int hoveredButton;

    void initEmpty();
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
        initEmpty();
        allocateButtons();
    }

    ResultView(const ResultView& other)
    {
        initEmpty();
        copyFrom(other);
    }

    ResultView& operator=(const ResultView& other);
    ~ResultView();

    void setFont(const sf::Font* newFont);
    void setWindowSize(float newW, float newH);
    void populate(const Level1_1* logic);
    void populate(const Level1_2* logic12);
    void populate(const Level2_1* logic21);
    void populate(const Level2_2* logic22);
    void populate(const Level5_1* logic51);
    void populate(const Level5_2* logic52);

    int handleEvent(const sf::Event& event, const sf::RenderWindow& window);
    void draw(sf::RenderWindow& window) const;
};
