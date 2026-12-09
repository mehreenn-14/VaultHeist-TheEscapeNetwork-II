#pragma once

#include <string>
using namespace std;

class JsonReader
{
private:
    string content;
    bool loaded;

    int skipWhitespace(int pos, int endPos) const;
    bool isDigitChar(char ch) const;
    bool isSpaceChar(char ch) const;
    bool checkBalanced() const;
    bool parseIntAt(int& pos, int endPos, int& outValue) const;
    bool parseStringAt(int& pos, int endPos, string& outValue) const;

public:
    JsonReader()
    {
        content = "";
        loaded = false;
    }

    bool load(string path);
    bool isLoaded() const;
    int getLength() const;

    int findKey(string key, int startPos) const;
    int findKey(string key, int startPos, int endPos) const;

    bool readInt(string key, int startPos, int endPos, int& outValue) const;
    bool readFloat(string key, int startPos, int endPos, float& outValue) const;
    bool readBool(string key, int startPos, int endPos, bool& outValue) const;
    bool readString(string key, int startPos, int endPos, string& outValue) const;

    // Returns a new int[] (caller deletes with delete[]). Sets outCount = -1 on error.
    int* readIntArray(string key, int startPos, int endPos, int& outCount) const;

    // Returns a new string[] (caller deletes with delete[]). Sets outCount = -1 on error.
    string* readStringArray(string key, int startPos, int endPos, int& outCount) const;

    bool getArrayRange(string key, int startPos, int endPos, int& begin, int& end) const;
    int countObjects(int begin, int end) const;
    bool nextObject(int& pos, int end, int& objBegin, int& objEnd) const;
};
