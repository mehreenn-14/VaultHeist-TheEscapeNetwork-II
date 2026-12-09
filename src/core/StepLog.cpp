#include "core/StepLog.h"

StepLog::StepLog()
{
    capacity = 16;
    count = 0;
    steps = new Step[capacity];
}

StepLog::~StepLog()
{
    delete[] steps;
}

void StepLog::grow()
{
    int newCapacity = capacity * 2;
    Step* bigger = new Step[newCapacity];
    for (int i = 0; i < count; i++)
    {
        bigger[i] = steps[i];
    }
    delete[] steps;
    steps = bigger;
    capacity = newCapacity;
}

void StepLog::add(int type, int a, int b, int value, const std::string& message)
{
    if (count == capacity)
    {
        grow();
    }
    steps[count].type = type;
    steps[count].a = a;
    steps[count].b = b;
    steps[count].value = value;
    steps[count].message = message;
    count = count + 1;
}

int StepLog::getCount() const { return count; }
const Step& StepLog::get(int index) const { return steps[index]; }
void StepLog::clear() { count = 0; }
