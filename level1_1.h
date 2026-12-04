#pragma once

#include "LevelManager.h"
#include "Validator.h"
#include "ScoreManager.h"
using namespace std;

// Level status codes (plain const int, no enums)
const int STATUS_PLAYING = 0;
const int STATUS_WON = 1;
const int STATUS_LOST = 2;

// Submit result codes
const int ANSWER_WRONG = 0;
const int ANSWER_CORRECT = 1;

class Level1_1
{
private:
    LevelData* data;
    ScoreManager* scoreManager;
    int currentQuestion;
    int* playerSelection;
    int selectionCount;
    int playerNumber;
    int playerOption;
    bool* questionSolved;
    int status;

    int selectionCapacity;
    int questionCapacity;

    void initEmpty();
    void clearArrays();
    void copyFrom(const Level1_1& other);

public:
    Level1_1()
    {
        initEmpty();
    }

    Level1_1(LevelData* newData, ScoreManager* newScoreManager)
    {
        initEmpty();
        data = newData;
        scoreManager = newScoreManager;
    }

    Level1_1(const Level1_1& other)
    {
        initEmpty();
        copyFrom(other);
    }

    Level1_1& operator=(const Level1_1& other);
    ~Level1_1();

    void setLevelData(LevelData* newData);
    void setScoreManager(ScoreManager* newScoreManager);
    void start();
    void toggleVertex(int v);
    void setNumber(int n);
    void setOption(int i);
    int submit();
    void nextQuestion();
    int getStars() const;

    LevelData* getData() const;
    int getCurrentQuestionIndex() const;
    const Question& getCurrentQuestion() const;
    int getQuestionCount() const;
    int getMistakes() const;
    int getHeat() const;
    int getMaxHeat() const;
    int getStatus() const;
    int getPlayerNumber() const;
    int getPlayerOption() const;
    int getSelectionCount() const;
    int getSelectedVertex(int index) const;
    bool isVertexSelected(int v) const;
    bool isCurrentQuestionSolved() const;
    bool isQuestionSolved(int index) const;
    bool hasAnswerReady() const;
};
