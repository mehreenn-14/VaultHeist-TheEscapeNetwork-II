#pragma once

#include <SFML/Graphics.hpp>
#include <string>
#include "LevelManager.h"
#include "level1_1.h"
using namespace std;

// Feedback state codes (plain const int, no enums)
const int FEEDBACK_NONE = 0;
const int FEEDBACK_CORRECT = 1;
const int FEEDBACK_WRONG = 2;

// Event return codes for LevelScreen
const int QBOX_NONE = 0;
const int QBOX_ANSWER_CHANGED = 1;
const int QBOX_SUBMITTED_CORRECT = 2;
const int QBOX_SUBMITTED_WRONG = 3;
const int QBOX_NEXT_PRESSED = 4;

class QuestionBox
{
private:
    const sf::Font* font;

    float panelX;
    float panelY;
    float panelW;
    float panelH;

    int questionType;
    int questionIndex;
    int totalQuestions;
    string questionText;

    // Answer buttons dynamically allocated with new[] per question and deleted on change
    sf::RectangleShape* answerButtons;
    sf::Text* answerTexts;
    string* answerLabels;
    int* answerValues;
    int answerCount;
    int hoveredAnswer;

    sf::RectangleShape actionButton;
    sf::Text actionButtonText;
    bool actionHovered;

    int feedbackState;
    string feedbackMessage;

    void initEmpty();
    void clearAnswerButtons();
    void copyFrom(const QuestionBox& other);
    void layoutButtons();
    void centerText(sf::Text& text, float x, float y) const;
    void drawWrappedText(sf::RenderWindow& window, string text, float x, float y, float maxW, unsigned int charSize, sf::Color color, float& outBottomY) const;

public:
    QuestionBox()
    {
        initEmpty();
    }

    QuestionBox(const QuestionBox& other)
    {
        initEmpty();
        copyFrom(other);
    }

    QuestionBox& operator=(const QuestionBox& other);
    ~QuestionBox();

    void setFont(const sf::Font* newFont);
    void setArea(float newX, float newY, float newW, float newH);
    void loadQuestion(int index, int total, const Question& q, Graph* graph);
    void clearFeedback();
    void setFeedback(int newState, string newMessage);
    int getFeedbackState() const;

    int handleEvent(const sf::Event& event, const sf::RenderWindow& window, Level1_1* logic);
    void draw(sf::RenderWindow& window, const Level1_1* logic) const;
};
