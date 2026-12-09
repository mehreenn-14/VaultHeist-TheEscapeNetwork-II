#include "levels/Level1_1.h"
using namespace std;

void Level1_1::initializeEmpty()
{
    data = nullptr;
    scoreManager = nullptr;
    currentQuestion = 0;
    playerSelection = nullptr;
    selectionCount = 0;
    playerNumber = -1;
    playerOption = -1;
    questionSolved = nullptr;
    status = STATUS_PLAYING;
    selectionCapacity = 0;
    questionCapacity = 0;
}

void Level1_1::clearArrays()
{
    delete[] playerSelection;
    playerSelection = nullptr;
    selectionCount = 0;
    selectionCapacity = 0;

    delete[] questionSolved;
    questionSolved = nullptr;
    questionCapacity = 0;
}

void Level1_1::copyFrom(const Level1_1& other)
{
    data = other.data; // borrowed pointer
    scoreManager = other.scoreManager; // borrowed pointer
    currentQuestion = other.currentQuestion;
    selectionCount = other.selectionCount;
    playerNumber = other.playerNumber;
    playerOption = other.playerOption;
    status = other.status;
    selectionCapacity = other.selectionCapacity;
    questionCapacity = other.questionCapacity;

    if (other.playerSelection != nullptr && selectionCapacity > 0)
    {
        playerSelection = new int[selectionCapacity];
        for (int i = 0; i < selectionCapacity; i++)
        {
            playerSelection[i] = other.playerSelection[i];
        }
    }
    else
    {
        playerSelection = nullptr;
    }

    if (other.questionSolved != nullptr && questionCapacity > 0)
    {
        questionSolved = new bool[questionCapacity];
        for (int i = 0; i < questionCapacity; i++)
        {
            questionSolved[i] = other.questionSolved[i];
        }
    }
    else
    {
        questionSolved = nullptr;
    }
}

Level1_1& Level1_1::operator=(const Level1_1& other)
{
    if (this == &other)
    {
        return *this;
    }
    clearArrays();
    copyFrom(other);
    return *this;
}

Level1_1::~Level1_1()
{
    clearArrays();
}

void Level1_1::setLevelData(LevelData* newData)
{
    data = newData;
}

void Level1_1::setScoreManager(ScoreManager* newScoreManager)
{
    scoreManager = newScoreManager;
}

void Level1_1::start()
{
    clearArrays();

    currentQuestion = 0;
    playerNumber = -1;
    playerOption = -1;
    status = STATUS_PLAYING;

    int levelMaxHeat = (data != nullptr) ? data->getMaxHeat() : 3;
    if (scoreManager != nullptr)
    {
        scoreManager->startAttempt(levelMaxHeat);
    }

    if (data == nullptr)
    {
        return;
    }

    Graph* graph = data->getGraph();
    if (graph != nullptr && graph->getVertexCount() > 0)
    {
        selectionCapacity = graph->getVertexCount();
        playerSelection = new int[selectionCapacity];
        for (int i = 0; i < selectionCapacity; i++)
        {
            playerSelection[i] = -1;
        }
    }

    int qCount = data->getQuestionCount();
    if (qCount > 0)
    {
        questionCapacity = qCount;
        questionSolved = new bool[questionCapacity];
        for (int i = 0; i < questionCapacity; i++)
        {
            questionSolved[i] = false;
        }
    }
}

void Level1_1::toggleVertex(int v)
{
    if (status != STATUS_PLAYING || data == nullptr || playerSelection == nullptr)
    {
        return;
    }
    if (currentQuestion < 0 || currentQuestion >= questionCapacity)
    {
        return;
    }
    if (questionSolved != nullptr && questionSolved[currentQuestion])
    {
        return;
    }

    const Question& q = data->getQuestion(currentQuestion);
    if (q.type != Q_NEIGHBOURS)
    {
        return;
    }

    Graph* graph = data->getGraph();
    if (graph == nullptr || !graph->hasVertex(v))
    {
        return;
    }

    // If already selected, remove it by shifting remaining entries left
    for (int i = 0; i < selectionCount; i++)
    {
        if (playerSelection[i] == v)
        {
            for (int j = i; j < selectionCount - 1; j++)
            {
                playerSelection[j] = playerSelection[j + 1];
            }
            selectionCount--;
            return;
        }
    }

    // Otherwise add it
    if (selectionCount < selectionCapacity)
    {
        playerSelection[selectionCount] = v;
        selectionCount++;
    }
}

void Level1_1::setNumber(int n)
{
    if (status != STATUS_PLAYING)
    {
        return;
    }
    if (questionSolved != nullptr && currentQuestion >= 0 && currentQuestion < questionCapacity && questionSolved[currentQuestion])
    {
        return;
    }
    playerNumber = n;
}

void Level1_1::setOption(int i)
{
    if (status != STATUS_PLAYING)
    {
        return;
    }
    if (questionSolved != nullptr && currentQuestion >= 0 && currentQuestion < questionCapacity && questionSolved[currentQuestion])
    {
        return;
    }
    playerOption = i;
}

int Level1_1::submit()
{
    if (status != STATUS_PLAYING || data == nullptr || data->getGraph() == nullptr)
    {
        return ANSWER_WRONG;
    }
    if (currentQuestion < 0 || currentQuestion >= questionCapacity)
    {
        return ANSWER_WRONG;
    }

    const Question& q = data->getQuestion(currentQuestion);
    Validator validator;
    bool correct = validator.checkAnswer(q, data->getGraph(),
        playerNumber, playerSelection, selectionCount, playerOption);

    if (correct)
    {
        questionSolved[currentQuestion] = true;
        return ANSWER_CORRECT;
    }

    if (scoreManager != nullptr)
    {
        scoreManager->addMistake();
        if (scoreManager->isBudgetExhausted())
        {
            status = STATUS_LOST;
        }
    }
    return ANSWER_WRONG;
}

void Level1_1::nextQuestion()
{
    if (status != STATUS_PLAYING || data == nullptr || questionSolved == nullptr)
    {
        return;
    }

    // Clear player selection for the next question
    selectionCount = 0;
    playerNumber = -1;
    playerOption = -1;

    // Check whether every question has been solved
    bool allSolved = true;
    for (int i = 0; i < questionCapacity; i++)
    {
        if (!questionSolved[i])
        {
            allSolved = false;
            break;
        }
    }

    if (allSolved)
    {
        status = STATUS_WON;
        return;
    }

    if (currentQuestion + 1 < questionCapacity)
    {
        currentQuestion++;
    }
}

int Level1_1::getStars() const
{
    if (scoreManager == nullptr)
    {
        return 0;
    }
    return scoreManager->calculateStars(status == STATUS_WON);
}

LevelData* Level1_1::getData() const
{
    return data;
}

int Level1_1::getCurrentQuestionIndex() const
{
    return currentQuestion;
}

const Question& Level1_1::getCurrentQuestion() const
{
    return data->getQuestion(currentQuestion);
}

int Level1_1::getQuestionCount() const
{
    return questionCapacity;
}

int Level1_1::getMistakes() const
{
    if (scoreManager == nullptr)
    {
        return 0;
    }
    return scoreManager->getMistakes();
}

int Level1_1::getHeat() const
{
    if (scoreManager == nullptr)
    {
        return 0;
    }
    return scoreManager->getHeat();
}

int Level1_1::getMaxHeat() const
{
    if (scoreManager == nullptr)
    {
        return (data != nullptr) ? data->getMaxHeat() : 3;
    }
    return scoreManager->getMaxHeat();
}

int Level1_1::getStatus() const
{
    return status;
}

int Level1_1::getPlayerNumber() const
{
    return playerNumber;
}

int Level1_1::getPlayerOption() const
{
    return playerOption;
}

int Level1_1::getSelectionCount() const
{
    return selectionCount;
}

int Level1_1::getSelectedVertex(int index) const
{
    if (playerSelection == nullptr || index < 0 || index >= selectionCount)
    {
        return -1;
    }
    return playerSelection[index];
}

bool Level1_1::isVertexSelected(int v) const
{
    if (playerSelection == nullptr)
    {
        return false;
    }
    for (int i = 0; i < selectionCount; i++)
    {
        if (playerSelection[i] == v)
        {
            return true;
        }
    }
    return false;
}

bool Level1_1::isCurrentQuestionSolved() const
{
    if (questionSolved == nullptr || currentQuestion < 0 || currentQuestion >= questionCapacity)
    {
        return false;
    }
    return questionSolved[currentQuestion];
}

bool Level1_1::isQuestionSolved(int index) const
{
    if (questionSolved == nullptr || index < 0 || index >= questionCapacity)
    {
        return false;
    }
    return questionSolved[index];
}

bool Level1_1::hasAnswerReady() const
{
    if (data == nullptr || currentQuestion < 0 || currentQuestion >= questionCapacity)
    {
        return false;
    }
    const Question& q = data->getQuestion(currentQuestion);
    if (q.type == Q_DEGREE || q.type == Q_MATRIX)
    {
        return playerNumber >= 0;
    }
    if (q.type == Q_CHOICE)
    {
        return playerOption >= 0;
    }
    if (q.type == Q_NEIGHBOURS)
    {
        return true;
    }
    return false;
}
