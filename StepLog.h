#pragma once
#include <string>

struct Step
{
    static const int ACCEPT_EDGE = 1;
    static const int REJECT_EDGE = 2;
    static const int ADD_VERTEX = 3;
    static const int INDEGREE = 4;
    static const int ENQUEUE = 5;
    static const int DEQUEUE = 6;
    static const int COLOR_VERTEX = 7;
    static const int CONFLICT = 8;
    static const int CYCLE_FOUND = 9;
    static const int DONE = 10;

    int type;
    int a;
    int b;
    int value;
    std::string message;
};

class StepLog
{
public:
    StepLog();
    ~StepLog();
    StepLog(const StepLog&) = delete;
    StepLog& operator=(const StepLog&) = delete;

    void add(int type, int a, int b, int value, const std::string& message);
    int getCount() const;
    const Step& get(int index) const;
    void clear();

private:
    Step* steps;
    int count;
    int capacity;
    void grow();
};
